// 01069B14: base skin instance, not BSDismemberSkinInstance (01069A84).
#include "NiSkinInstance.h"
#include "NiSkinData.h"
#include "NiSkinPartition.h"
#include "NiTPointerMap.h"
#include "NiRenderer.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_allocator.h"
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static_assert(sizeof(NiSkinInstance) == 0x34);
static_assert(offsetof(NiSkinInstance, m_pRootParent) == 0x10);
static_assert(offsetof(NiSkinInstance, unk18) == 0x18 && offsetof(NiSkinInstance, unk28) == 0x28);
static_assert(offsetof(NiSkinInstance, unk30) == 0x30 && offsetof(NiObjectNET, m_kName) == 8);

// FB5E80, 688590
const NiRTTI NiSkinInstance::ms_kRTTI("NiSkinInstance", &NiObject::ms_RTTI);
const NiRTTI* NiSkinInstance::GetRTTI() const { return &ms_kRTTI; }

// A866F0 and A86830 leave +2C alone.
NiSkinInstance::NiSkinInstance() throw()
    : m_pSkinData(), m_pkSkinMeshPartition(), m_pRootParent(nullptr), m_ppBones(nullptr),
      unk18(-1), unk1C(0), unk20(0), unk24(0), unk28(0), unk30(0) {}

NiObject* __cdecl NiSkinInstance_CreateObject() { return new NiSkinInstance; }

// A85580: only the array is owned. The renderer sees both smart pointers
// before destruction releases the partition, then the data.
NiSkinInstance::~NiSkinInstance()
{
    _NiFree_00aa10f0(m_ppBones);
    if (auto* renderer = NiRenderer::ms_pRenderer)
        renderer->PurgeSkinInstance(this);
}

// A86660: record the clone before sharing the data and partition.
void NiSkinInstance::CopyMemberData(NiSkinInstance* dest, CloningProcess& process)
{
    NiObject::CopyMemberData(dest, process);
    dest->m_pSkinData = m_pSkinData;
    dest->m_pkSkinMeshPartition = m_pkSkinMeshPartition;
}

// A86830: do not clone at all unless the root or a bone is in the map.
NiObject* NiSkinInstance::MakeClone(CloningProcess& process)
{
    if (!IsCloneable(process))
        return this;
    auto* dest = new NiSkinInstance;
    CopyMemberData(dest, process);
    CopySkinGraph(dest, process);
    return dest;
}

// A86830 and A6C7C0 share this step, after each type's member copy.
void NiSkinInstance::CopySkinGraph(NiSkinInstance* dest, CloningProcess& process)
{
    auto remap = [&](NiObject* source) {
        NiTPointerMap<NiObject*, NiObject*>* map;
        std::memcpy(&map, &process, sizeof(map));
        NiObject* mapped;
        return map->GetAt(source, mapped) ? mapped : source;
    };
    dest->m_pRootParent = remap(m_pRootParent);
    const auto count = static_cast<NiSkinData*>(m_pSkinData.m_pObject)->m_uiBoneCount;
    dest->m_ppBones = static_cast<NiAVObject**>(_NiMalloc_00aa1070(count * sizeof(NiAVObject*)));
    for (unsigned i = 0; i < count; ++i)
        dest->m_ppBones[i] = static_cast<NiAVObject*>(remap(m_ppBones[i]));
}

// A864D0 deliberately excludes the borrowed graph and the renderer cache.
bool NiSkinInstance::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiSkinInstance*>(object);
    if (!m_pSkinData->IsEqual(other->m_pSkinData.m_pObject))
        return false;
    if (m_pkSkinMeshPartition.m_pObject &&
        !m_pkSkinMeshPartition->IsEqual(other->m_pkSkinMeshPartition.m_pObject))
        return false;
    return m_pkSkinMeshPartition.m_pObject || !other->m_pkSkinMeshPartition.m_pObject;
}

int __cdecl CompareBoneNames(const char**, const char**);

// A86920: sort the rendered names (including their address suffixes).
void NiSkinInstance::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    if (m_pRootParent)
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Root Parent",
            static_cast<NiObjectNET*>(m_pRootParent)->m_kName.m_kHandle));
    if (!m_pSkinData.m_pObject)
        return;
    auto* partition = static_cast<NiSkinPartition*>(m_pkSkinMeshPartition.m_pObject);
    const unsigned partitions = partition ? partition->m_uiPartitionCount : 0;
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Hardware partitions", partitions));
    const auto count = static_cast<NiSkinData*>(m_pSkinData.m_pObject)->m_uiBoneCount;
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Bone Count", count));
    auto** names = static_cast<const char**>(_NiMalloc_00aa1070(count * sizeof(const char*)));
    for (unsigned i = 0; i < count; ++i) {
        auto* bone = m_ppBones[i];
        const auto* name = bone->m_kName.m_kHandle;
        const auto size = std::strlen(name ? name : "(null)") + 12;
        auto* line = static_cast<char*>(_NiMalloc_00aa1070(size));
        std::snprintf(line, size, "%s (%08X)", name ? name : "(null)", reinterpret_cast<unsigned>(bone));
        names[i] = line;
    }
    std::qsort(names, count, sizeof(*names), [](const void* a, const void* b) {
        auto* left = *static_cast<const char* const*>(a);
        auto* right = *static_cast<const char* const*>(b);
        return CompareBoneNames(&left, &right);
    });
    for (unsigned i = 0; i < count; ++i) {
        char label[16];
        std::snprintf(label, sizeof(label), "  %3d", i);
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0(label, names[i] ? names[i] : "<noname>"));
    }
    for (unsigned i = 0; i < count; ++i)
        _NiFree_00aa10f0(const_cast<char*>(names[i]));
    _NiFree_00aa10f0(names);
    // The PC dispatches slot 24 on the partition after listing bones.
    m_pkSkinMeshPartition->GetViewerStrings(strings);
}
