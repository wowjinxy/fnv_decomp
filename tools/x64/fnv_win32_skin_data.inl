// PC 0109E574. The old partition link moves to the instance after linking.
#include "NiSkinData.h"
#include "NiRTTI.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "fnv_equal_four.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_native_nistream.h"
#include "fnv_ni_stricmp.h"
#include "fnv_win32_message_box.h"
#include <cstdio>
#include <new>
#include <type_traits>
#include <climits>

struct SkinBoneVertData
{
    unsigned short m_usBoneIndex = 0;
    float m_fWeight;
};

struct SkinBoneData
{
    NiTransform m_kSkinToBoneTransform;
    NiSphere m_kBound;
    SkinBoneVertData* m_pkVertexWeights = nullptr;
    unsigned short m_usVertexWeightCount = 0;
};

static_assert(sizeof(NiSkinData) == 0x48 && offsetof(NiSkinData, m_spPartition) == 8);
static_assert(sizeof(SkinBoneData) == 0x4c && offsetof(SkinBoneData, m_kBound) == 0x34 &&
              offsetof(SkinBoneData, m_pkVertexWeights) == 0x44 &&
              offsetof(SkinBoneData, m_usVertexWeightCount) == 0x48);
static_assert(sizeof(SkinBoneVertData) == 8 && offsetof(SkinBoneVertData, m_fWeight) == 4);

extern MemoryManager g_memoryManager;
unsigned __fastcall TransformNotEqual(const NiTransform*, void*, const NiTransform&);

// FB5E60, A84D20
const NiRTTI NiSkinData::ms_RTTI("NiSkinData", &NiObject::ms_RTTI);
const NiRTTI* NiSkinData::GetRTTI() const { return &ms_RTTI; }

// A84D30 initializes both pointers but leaves the transform and count for LoadBinary.
NiSkinData::NiSkinData() : m_spPartition(), m_pBoneData(nullptr) {}
NiObject* __cdecl NiSkinData_CreateObject() { return new NiSkinData; }

// A84CA0 and A84EF0: release weights first, then bones, then the smart pointer.
void NiSkinData::FreeWeights()
{
    if (m_pBoneData)
        for (unsigned i = 0; i < m_uiBoneCount; ++i) {
            g_memoryManager.Deallocate(m_pBoneData[i].m_pkVertexWeights);
            m_pBoneData[i].m_pkVertexWeights = nullptr;
        }
}

NiSkinData::~NiSkinData()
{
    FreeWeights();
    g_memoryManager.Deallocate(m_pBoneData);
}

namespace {
template<class T>
T* AllocateSkinRecords(unsigned count)
{
    static_assert(std::is_trivially_destructible_v<T>);
    if (count > UINT_MAX / sizeof(T))
        throw std::bad_array_new_length();
    auto* storage = g_memoryManager.Game_DoHeapAlloc(count * sizeof(T));
    if (!storage && count)
        throw std::bad_alloc();
    return storage ? ::new (storage) T[count] : nullptr;
}

bool HasSkinPartitionLink(const NiStream& stream)
{
    return stream.m_uiNifFileVersion >= 0x04000001 && stream.m_uiNifFileVersion < 0x0a010065;
}

void CheckSkinVersion(NiStream& stream, unsigned bones)
{
    if (stream.m_uiNifFileUserDefinedVersion >= 11 || stream.m_uiLastError || !bones ||
        !NiStricmp(stream.m_acFileName, "Meshes\\Creatures\\Rat\\mange.NIF"))
        return;
    stream.m_uiLastError = 3;
    const char* author = stream.m_BSStreamHeader.pAuthor;
    char message[512];
    std::snprintf(message, sizeof(message), "%.64s%s%.260s contains old skin info and needs to be re-exported.",
                  author, *author ? ": " : "", stream.m_acFileName);
    if (g_niMessageBox)
        g_niMessageBox(message, "Old Version", 0);
}
} // namespace

// A84F50: wire records are packed (ushort, float), not the 8-byte memory records.
void NiSkinData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    m_kSkinTransform.LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_uiBoneCount);
    m_pBoneData = AllocateSkinRecords<SkinBoneData>(m_uiBoneCount);
    if (HasSkinPartitionLink(stream))
        stream.ReadLinkID();
    unsigned char hasWeights = 1;
    if (stream.m_uiNifFileVersion >= 0x0401000d)
        FnvStartup::ReadStreamValue(stream, hasWeights);
    CheckSkinVersion(stream, m_uiBoneCount);
    for (unsigned i = 0; i < m_uiBoneCount; ++i) {
        auto& bone = m_pBoneData[i];
        bone.m_kSkinToBoneTransform.LoadBinary(stream);
        bone.m_kBound.LoadBinary(stream);
        FnvStartup::ReadStreamValue(stream, bone.m_usVertexWeightCount);
        if (hasWeights) {
            bone.m_pkVertexWeights = AllocateSkinRecords<SkinBoneVertData>(bone.m_usVertexWeightCount);
            for (unsigned j = 0; j < bone.m_usVertexWeightCount; ++j) {
                auto& weight = bone.m_pkVertexWeights[j];
                FnvStartup::ReadStreamValue(stream, weight.m_usBoneIndex);
                FnvStartup::ReadStreamValue(stream, weight.m_fWeight);
            }
        }
    }
    if (stream.m_uiNifFileVersion == 0x04010009) {
        unsigned char updateBound;
        FnvStartup::ReadStreamValue(stream, updateBound);
    }
}

void NiSkinData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
    if (HasSkinPartitionLink(stream))
        m_spPartition = stream.GetLoadedObject();
}

bool NiSkinData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// A85250 requires a first bone: its pointer selects the format for the entire block.
void NiSkinData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    m_kSkinTransform.SaveBinary(&stream);
    FnvStartup::WriteStreamValue(stream, m_uiBoneCount);
    const bool hasWeights = m_pBoneData[0].m_pkVertexWeights != nullptr;
    FnvStartup::WriteStreamValue(stream, hasWeights);
    for (unsigned i = 0; i < m_uiBoneCount; ++i) {
        auto& bone = m_pBoneData[i];
        bone.m_kSkinToBoneTransform.SaveBinary(&stream);
        bone.m_kBound.SaveBinary(stream);
        FnvStartup::WriteStreamValue(stream, bone.m_usVertexWeightCount);
        if (hasWeights) {
            for (unsigned j = 0; j < bone.m_usVertexWeightCount; ++j) {
                const auto& weight = bone.m_pkVertexWeights[j];
                FnvStartup::WriteStreamValue(stream, weight.m_usBoneIndex);
                FnvStartup::WriteStreamValue(stream, weight.m_fWeight);
            }
        }
    }
}

// A84D70 compares transforms, bounds and individual weights, not the partition.
bool NiSkinData::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiSkinData*>(object);
    if (TransformNotEqual(&m_kSkinTransform, nullptr, other->m_kSkinTransform) ||
        m_uiBoneCount != other->m_uiBoneCount)
        return false;
    for (unsigned i = 0; i < m_uiBoneCount; ++i) {
        const auto& a = m_pBoneData[i];
        const auto& b = other->m_pBoneData[i];
        if (TransformNotEqual(&a.m_kSkinToBoneTransform, nullptr, b.m_kSkinToBoneTransform) ||
            !FnvScene::EqualFour(a.m_kBound, b.m_kBound) ||
            a.m_usVertexWeightCount != b.m_usVertexWeightCount)
            return false;
        for (unsigned j = 0; j < a.m_usVertexWeightCount; ++j) {
            const auto& x = a.m_pkVertexWeights[j];
            const auto& y = b.m_pkVertexWeights[j];
            if (x.m_usBoneIndex != y.m_usBoneIndex || x.m_fWeight != y.m_fWeight)
                return false;
        }
    }
    return true;
}
