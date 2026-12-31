// PC 01069A84. The engine RTTI parent (FB59F0) really is NiObject,
// despite the shared C++ implementation in NiSkinInstance.
#include "BSDismemberSkinInstance.h"
#include "NiSkinData.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "MemoryManagerGlobals.h"
#include <climits>
#include <cstdio>
#include <cstring>
#include <new>

static_assert(sizeof(BSDismemberSkinInstance::Partition) == 4);
static_assert(offsetof(BSDismemberSkinInstance::Partition, bodyPart) == 2);
static_assert(offsetof(NiStream, m_bSaveLittleEndian) == 0x1e4);

const NiRTTI BSDismemberSkinInstance::ms_kRTTI("BSDismemberSkinInstance", &NiObject::ms_RTTI);

// A6C8A0 initializes count and pointer only. LoadBinary sets visibility.
BSDismemberSkinInstance::BSDismemberSkinInstance()
    : uiPartitionDataArraySize(0), pPartitionDataArray(nullptr) {}

NiObject* __cdecl BSDismemberSkinInstance_CreateObject() { return new BSDismemberSkinInstance; }

// 688470 / 6884C0. The decal passes an owned array of borrowed bones.
BSDismemberSkinInstance::BSDismemberSkinInstance(NiSkinData* data, NiObject* root, NiAVObject** bones,
                                                 Partition* parts, unsigned count)
    : uiPartitionDataArraySize(count), pPartitionDataArray(parts), bVisiblePartitions(1)
{
    m_pSkinData = data;
    m_pRootParent = root;
    m_ppBones = bones;
}

// 688610 uses 401030 before entering the shared destructor.
BSDismemberSkinInstance::~BSDismemberSkinInstance()
{
    if (pPartitionDataArray) {
        ::operator delete(pPartitionDataArray);
        pPartitionDataArray = nullptr;
        uiPartitionDataArraySize = 0;
    }
}

BSDismemberSkinInstance::Partition* BSDismemberSkinInstance::GetField38()
{
    return pPartitionDataArray; // 9E32D0
}

namespace {
using SkinPart = BSDismemberSkinInstance::Partition;
SkinPart* AllocateDismemberRows(unsigned count)
{
    if (count > UINT_MAX / sizeof(SkinPart))
        throw std::bad_array_new_length();
    auto* bytes = g_memoryManager.Game_DoHeapAlloc(count * sizeof(SkinPart));
    if (!bytes && count)
        throw std::bad_alloc();
    return bytes ? ::new (bytes) SkinPart[count] : nullptr;
}
}

// A6C7C0 / A6C720: unlike a plain skin, always create a new instance.
NiObject* BSDismemberSkinInstance::MakeClone(CloningProcess& process)
{
    auto* dest = new BSDismemberSkinInstance;
    CopyMemberData(dest, process);
    dest->uiPartitionDataArraySize = uiPartitionDataArraySize;
    if (uiPartitionDataArraySize) {
        dest->pPartitionDataArray = AllocateDismemberRows(uiPartitionDataArraySize);
        std::memcpy(dest->pPartitionDataArray, pPartitionDataArray, uiPartitionDataArraySize * sizeof(Partition));
    }
    dest->bVisiblePartitions = bVisiblePartitions;
    CopySkinGraph(dest, process);
    return dest;
}

// A6C900 reads two bytes and one word per record, not a uint32.
void BSDismemberSkinInstance::LoadBinary(NiStream& stream)
{
    NiSkinInstance::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, uiPartitionDataArraySize);
    pPartitionDataArray = AllocateDismemberRows(uiPartitionDataArraySize);
    unsigned widths[] = {1, 1, 2};
    auto* input = stream.m_pkIstr;
    const unsigned bytes = sizeof(Partition) * uiPartitionDataArraySize;
    const auto read = input->m_pfnRead(input, pPartitionDataArray, bytes, widths, 3);
    input->m_uiAbsoluteCurrentPos += read;
    if (read != bytes)
        throw std::runtime_error("Truncated dismember partition data");
    bVisiblePartitions = 0;
    for (unsigned i = 0; i < uiPartitionDataArraySize; ++i)
        bVisiblePartitions |= pPartitionDataArray[i].enabled;
}

void BSDismemberSkinInstance::LinkObject(NiStream& stream) { NiSkinInstance::LinkObject(stream); }
bool BSDismemberSkinInstance::RegisterStreamables(NiStream& stream)
{
    return NiSkinInstance::RegisterStreamables(stream);
}

// A6C9C0 sends one 4-byte component per row. On a swapped stream,
// reverse the body word first and then the row; restore in reverse order.
void BSDismemberSkinInstance::SaveBinary(NiStream& stream)
{
    NiSkinInstance::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, uiPartitionDataArraySize);
    const bool swap = !stream.m_bSaveLittleEndian;
    auto reorder = [&](bool restore) {
        if (!swap)
            return;
        for (unsigned i = 0; i < uiPartitionDataArraySize; ++i) {
            auto& row = pPartitionDataArray[i];
            if (!restore)
                row.bodyPart = _byteswap_ushort(row.bodyPart);
            unsigned long word;
            std::memcpy(&word, &row, 4);
            word = _byteswap_ulong(word);
            std::memcpy(&row, &word, 4);
            if (restore)
                row.bodyPart = _byteswap_ushort(row.bodyPart);
        }
    };
    reorder(false);
    try {
        FnvStartup::WriteStreamBytes(stream, pPartitionDataArray, uiPartitionDataArraySize * 4, 4);
    } catch (...) {
        reorder(true);
        throw;
    }
    reorder(true);
}

// A6C6A0 compares all four bytes of each row, not the cached visibility.
bool BSDismemberSkinInstance::IsEqual(NiObject* object) const
{
    if (!NiSkinInstance::IsEqual(object))
        return false;
    const auto* other = static_cast<BSDismemberSkinInstance*>(object);
    return uiPartitionDataArraySize == other->uiPartitionDataArraySize &&
        (!uiPartitionDataArraySize || !std::memcmp(pPartitionDataArray, other->pPartitionDataArray,
                                                   uiPartitionDataArraySize * sizeof(Partition)));
}

void BSDismemberSkinInstance::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiSkinInstance::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Num Partitions", uiPartitionDataArraySize));
    AppendViewerString(*strings, NiGetViewerString("Visible", bVisiblePartitions != 0));
    for (unsigned i = 0; i < uiPartitionDataArraySize; ++i) {
        auto& row = pPartitionDataArray[i];
        char line[64];
        std::snprintf(line, sizeof(line), "%d = BodyPart %d [%s%s]", int(i), row.bodyPart,
                      row.enabled ? "Enabled" : "Disabled", row.unk01 ? ", State Change" : "");
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(line));
    }
}
