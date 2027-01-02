#include "fnv_win32_particle_manager.h"
#include "fnv_native_tasklets.h"
#include "MemoryManager.h"
#include "NiRTTI.h"
#include <cstring>

extern MemoryManager g_memoryManager;

// FBBD80 / FBC820. The manager requires the exact descriptor, not IsKindOf.
const NiRTTI BSParticleSystemManager::ms_kRTTI("BSParticleSystemManager", &NiNode::ms_kRTTI);
const NiRTTI masterParticleSystemType("BSMasterParticleSystem", &NiNode::ms_kRTTI);

namespace {
// Only the accessed prefix of a BSMasterParticleSystem, not its allocation size.
struct MasterParticleFields : NiNode {
    unsigned char unknownAC[0x10];
    unsigned short addonIndex;
    unsigned char unknownBE[6];
    unsigned id;
    unsigned index;
    unsigned char unknownCC[4];
    unsigned char** systems;
    unsigned short maxSize;
    unsigned short size;
};
static_assert(offsetof(MasterParticleFields, addonIndex) == 0xbc);
static_assert(offsetof(MasterParticleFields, id) == 0xc4);
static_assert(offsetof(MasterParticleFields, index) == 0xc8);
static_assert(offsetof(MasterParticleFields, systems) == 0xd0);
static_assert(offsetof(MasterParticleFields, size) == 0xd6);
static_assert(offsetof(NiNode, m_kChildren) == 0x9c);

unsigned* NewParticleIndices(unsigned size)
{
    auto* indices = static_cast<unsigned*>(g_memoryManager.Allocate(size * sizeof(unsigned)));
    std::memset(indices, -1, size * sizeof(unsigned));
    return indices;
}

// The scene ABI spells the NiPointer output as its single object field.
void SetParticleOutput(NiAVObject** result, NiAVObject* child)
{
    if (*result == child)
        return;
    if (*result)
        (*result)->NiRefObject::DecRefCount();
    *result = child;
    if (child)
        child->NiRefObject::IncRefCount();
}
}

// C503D0 / C504E0. The separate group pointer is passed by reference.
BSParticleSystemManager::BSParticleSystemManager() : NiNode(0), capacity(10)
{
    childIndices = NewParticleIndices(capacity);
    group = static_cast<BSWin32TaskletGroupData**>(g_memoryManager.Allocate(sizeof(*group)));
    if (group)
        *group = nullptr;
    GetTaskletManager().CreateTaskletGroup(*group);
}

BSParticleSystemManager::~BSParticleSystemManager()
{
    g_memoryManager.Deallocate(childIndices);
    childIndices = nullptr;
    capacity = 0;
    GetTaskletManager().DeleteTaskletGroup(*group);
    if (group)
        g_memoryManager.Deallocate(group);
}

const NiRTTI* BSParticleSystemManager::GetRTTI() const { return &ms_kRTTI; }

// C514C0 -> C51550: copy the node, not its task group or ID map.
NiObject* BSParticleSystemManager::MakeClone(CloningProcess& process)
{
    auto* copy = new BSParticleSystemManager;
    NiNode::CopyMemberData(copy, process);
    return copy;
}

void BSParticleSystemManager::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
}

// C50EC0 uses the count at +A8, not the logical end at +A6.
unsigned BSParticleSystemManager::FindChildIndex(NiAVObject* child) const
{
    const unsigned count = m_kChildren.m_usESize;
    for (unsigned i = 0; i < count; ++i)
        if (m_kChildren.m_pBase[i].m_pObject == child)
            return i;
    return ~0u;
}

// C509F0: grow in blocks of ten, including the extra block at a boundary.
void BSParticleSystemManager::AttachChildInAvailableSlot(NiAVObject* child, bool firstAvailable)
{
    if (!child || child->GetRTTI() != &masterParticleSystemType)
        return;
    const unsigned id = static_cast<MasterParticleFields*>(child)->id;
    if (id == ~0u)
        return;
    if (id < capacity) {
        if (childIndices[id] != ~0u)
            return;
    } else {
        const unsigned size = capacity + 10 * ((id - capacity + 1) / 10 + 1);
        auto* next = NewParticleIndices(size);
        std::memcpy(next, childIndices, capacity * sizeof(unsigned));
        g_memoryManager.Deallocate(childIndices);
        childIndices = next;
        capacity = size;
    }
    NiNode::AttachChildInAvailableSlot(child, firstAvailable);
    childIndices[id] = FindChildIndex(child);
}

// C50C30: keep the detached child alive until the output takes ownership.
void BSParticleSystemManager::RemoveObject2(NiAVObject* child, NiAVObject** result)
{
    NiPointer<NiAVObject> hold;
    NiNode::RemoveObject2(child, &hold.m_pObject);
    if (hold.m_pObject)
        childIndices[static_cast<MasterParticleFields*>(hold.m_pObject)->id] = ~0u;
    SetParticleOutput(result, hold.m_pObject);
}

// C50DD0 / C50EA0 refuse indexed edits, but clear the owning output.
// Inherit NiNode's virtual forwarding wrappers for all three no-output calls.
void BSParticleSystemManager::RemoveNthObject2(unsigned, NiAVObject** result)
{
    SetParticleOutput(result, nullptr);
}

void BSParticleSystemManager::ReplaceNthObject2(unsigned, NiAVObject*, NiAVObject** result)
{
    SetParticleOutput(result, nullptr);
}

// 45A049..45A07C: the form's registry index and its master ID are distinct.
void BSParticleSystemManager::ConfigureMaster(NiNode* node, unsigned index, unsigned id, unsigned short addon)
{
    auto* master = static_cast<MasterParticleFields*>(node);
    master->index = index;
    master->id = id;
    master->addonIndex = addon;
}

// 45A160
void BSParticleSystemManager::AddMasterParticleSystem(NiAVObject* master)
{
    AttachChildInAvailableSlot(master, true);
}

// C50930 -> C5DEA0. Visit the logical ranges, including slots after holes.
void BSParticleSystemManager::ClearAllParticles()
{
    const unsigned count = m_kChildren.m_usSize;
    for (unsigned i = 0; i < count; ++i) {
        auto* master = static_cast<MasterParticleFields*>(m_kChildren.m_pBase[i].m_pObject);
        if (!master)
            continue;
        const unsigned size = master->size;
        for (unsigned j = 0; j < size; ++j)
            if (auto* system = master->systems[j])
                system[0xd8] = 1;
    }
}
