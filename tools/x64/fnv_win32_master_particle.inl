#include "fnv_win32_master_particle.h"
#include "fnv_native_allocator.h"
#include "NiParticles.h"
#include "NiGeometryData.h"
#include "NiUpdateData.h"
#include "NiBinaryStream.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include <new>

void __fastcall NiNode_UpdateRigidDownwardPass(NiNode*, int, NiUpdateData&, unsigned);

using ParticleArray = NiTArray<NiParticles*, NiTMallocInterface<NiParticles*>>;
static_assert(sizeof(ParticleArray) == 0x10);
static_assert(offsetof(ParticleArray, m_pBase) == 4);
static_assert(offsetof(ParticleArray, m_usSize) == 0xa);
static_assert(offsetof(ParticleArray, m_usESize) == 0xc);

// @fnv 0x00c5ec10
template<> ParticleArray::NiTArray(unsigned capacity, unsigned step)
    : m_usMaxSize(static_cast<unsigned short>(capacity)), m_usSize(0),
      m_usESize(0), m_usGrowBy(static_cast<unsigned short>(step))
{
    m_pBase = m_usMaxSize ? static_cast<NiParticles**>(
        _NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase))) : nullptr;
}

template<> NiTPrimitiveArray<NiParticles*>::NiTPrimitiveArray(unsigned capacity, unsigned step)
    : ParticleArray(capacity, step) {}

// @fnv 0x00c5eb60
template<> ParticleArray::~NiTArray()
{
    _NiFree_00aa10f0(m_pBase);
}

// C4C920: reallocate the borrowed pointer array, not its elements.
template<> void ParticleArray::SetSize(unsigned n)
{
    if (n == m_usMaxSize)
        return;
    if (n < m_usSize) {
        for (unsigned i = n; i < m_usSize; ++i)
            if (m_pBase[i]) {
                m_pBase[i] = nullptr;
                --m_usESize;
            }
        m_usSize = static_cast<unsigned short>(n);
    }
    auto** previous = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(n);
    m_pBase = n ? static_cast<NiParticles**>(
        _NiMalloc_00aa1070(m_usMaxSize * sizeof(*m_pBase))) : nullptr;
    for (unsigned i = 0; i < m_usSize; ++i)
        m_pBase[i] = previous[i];
    for (unsigned i = m_usSize; i < m_usMaxSize; ++i)
        m_pBase[i] = nullptr;
    _NiFree_00aa10f0(previous);
}

// 96AE90: holes count toward size but not effective size.
template<> void ParticleArray::SetAt(unsigned i, NiParticles* const& item)
{
    if (i >= m_usSize) {
        m_usSize = static_cast<unsigned short>(i + 1);
        if (item)
            ++m_usESize;
    } else if (item && !m_pBase[i]) {
        ++m_usESize;
    } else if (!item && m_pBase[i]) {
        --m_usESize;
    }
    m_pBase[i] = item;
}

template<> void ParticleArray::RemoveAll()
{
    for (unsigned i = 0; i < m_usSize; ++i)
        m_pBase[i] = nullptr;
    m_usSize = m_usESize = 0;
}

// @fnv 0x00c5da70
BSMasterParticleSystem::BSMasterParticleSystem() : NiNode(0), systems(0, 1)
{
    id = index = ~0u;
    maxCount = 20;
    addonIndex = activeCount = 0;
    cursor = nullptr;
    emitters.RemoveAll();
    elapsed = 0.f;
}

// @fnv 0x00c5db90
BSMasterParticleSystem::~BSMasterParticleSystem()
{
    cursor = nullptr;
    emitters.RemoveAll();
    systems.RemoveAll();
}

// @fnv 0x00c5ec90
const NiRTTI* BSMasterParticleSystem::GetRTTI() const
{
    return &masterParticleSystemType;
}

// @fnv 0x00c5e5a0
NiObject* __cdecl BSMasterParticleSystem_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(BSMasterParticleSystem));
    return p ? ::new (p) BSMasterParticleSystem : nullptr;
}

// @fnv 0x00c5e4d0
NiObject* BSMasterParticleSystem::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<BSMasterParticleSystem*>(BSMasterParticleSystem_CreateObject());
    CopyMemberData(copy, process);
    return copy;
}

// @fnv 0x00c5e560
void BSMasterParticleSystem::CopyMemberData(BSMasterParticleSystem* copy, CloningProcess& process)
{
    NiNode::CopyMemberData(copy, process);
    copy->maxCount = maxCount;
}

// @fnv 0x00c5e620
void BSMasterParticleSystem::LoadBinary(NiStream& stream)
{
    NiNode::LoadBinary(stream);
    auto* in = stream.m_pkIstr;
    unsigned width = 2;
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &maxCount, 2, &width, 1);
    if (stream.m_BSStreamHeader.uiVersion >= 16)
        stream.ReadLinkArray();
}

// @fnv 0x00c5e660
void BSMasterParticleSystem::LinkObject(NiStream& stream)
{
    NiNode::LinkObject(stream);
    if (stream.m_BSStreamHeader.uiVersion >= 16) {
        const unsigned count = stream.GetLinkID();
        if (count) {
            systems.SetSize(count);
            for (unsigned i = 0; i < count; ++i)
                systems.SetAt(i, static_cast<NiParticles*>(stream.GetLoadedObject()));
        }
    }
}

// @fnv 0x00c5e6f0
void BSMasterParticleSystem::PostLinkObject(NiStream& stream)
{
    NiObjectNET::PostLinkObject(stream);
    if (stream.m_BSStreamHeader.uiVersion < 16)
        UpdateParticleSystemList();
}

// @fnv 0x00c5e720
bool BSMasterParticleSystem::RegisterStreamables(NiStream& stream)
{
    if (!NiNode::RegisterStreamables(stream))
        return false;
    for (unsigned i = 0; i < systems.m_usSize; ++i)
        if (auto* child = systems.m_pBase[i])
            child->RegisterStreamables(stream);
    return true;
}

// @fnv 0x00c5e7a0
void BSMasterParticleSystem::SaveBinary(NiStream& stream)
{
    NiNode::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = 2;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &maxCount, 2, &width, 1);
    const unsigned count = systems.m_usSize;
    width = 4;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &count, 4, &width, 1);
    for (unsigned i = 0; i < count; ++i)
        stream.SaveLinkID(systems.m_pBase[i]);
}

// @fnv 0x00c5e830
bool BSMasterParticleSystem::IsEqual(NiObject* object) const
{
    if (!NiNode::IsEqual(object))
        return false;
    auto* other = static_cast<BSMasterParticleSystem*>(object);
    if (activeCount != other->activeCount || maxCount != other->maxCount ||
        id != other->id || addonIndex != other->addonIndex)
        return false;
    auto* a = emitters.m_pkHead;
    auto* b = other->emitters.m_pkHead;
    while (a && b) {
        if (a->m_element.m_pObject != b->m_element.m_pObject)
            return false;
        a = a->m_pkNext;
        b = b->m_pkNext;
    }
    if (systems.m_usSize != other->systems.m_usSize)
        return false;
    for (unsigned i = 0; i < systems.m_usSize; ++i) {
        auto* left = systems.m_pBase[i];
        auto* right = other->systems.m_pBase[i];
        if (left ? (!right || !left->IsEqual(right)) : right != nullptr)
            return false;
    }
    return !a && !b;
}

// @fnv 0x00c5e9f0
void BSMasterParticleSystem::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(masterParticleSystemType.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("Index", id));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("Max Emitter Objs", maxCount));
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title("Emitter Objs"));
    auto* cell = emitters.m_pkHead;
    while (cell) {
        auto* object = cell->m_element.m_pObject;
        cell = cell->m_pkNext;
        const auto* name = object->m_kName.m_kHandle;
        AppendViewerString(*strings, NiGetViewerString_00a7d5a0(name ? name : "No Name", object));
    }
}

// @fnv 0x00c5dcd0
void BSMasterParticleSystem::AddEmitterObj(NiAVObject* object)
{
    // The search temporary is released before the tail insertion takes
    // its own reference (C5DD8B and C5DDC1).
    {
        NiPointer<NiAVObject> search(object);
        for (auto* cell = emitters.m_pkHead; cell; cell = cell->m_pkNext)
            if (cell->m_element.m_pObject == search.m_pObject)
                return;
    }
    NiPointer<NiAVObject> insert(object);
    auto* cell = ::new (emitters.m_kItemCount.Allocate()) Cell;
    cell->m_element = insert.m_pObject;
    cell->m_pkNext = nullptr;
    cell->m_pkPrev = emitters.m_pkTail;
    if (emitters.m_pkTail)
        emitters.m_pkTail->m_pkNext = cell;
    else
        emitters.m_pkHead = cell;
    emitters.m_pkTail = cell;
    ++emitters.m_kItemCount.m_uiCount;
}

// @fnv 0x00c5de30
void BSMasterParticleSystem::ClearAllEmitterObj()
{
    activeCount = 0;
    cursor = nullptr;
    emitters.RemoveAll();
}

// @fnv 0x00c5e080
void BSMasterParticleSystem::ClearUnreferencedEmitters()
{
    activeCount = 0;
    if (!cursor)
        cursor = emitters.m_pkHead;
    Cell* resume = nullptr;
    unsigned left = emitters.m_kItemCount.m_uiCount;
    while (cursor && left--) {
        auto* cell = cursor;
        auto* object = cell->m_element.m_pObject;
        if (object->GetRefCount() == 1 || (object->m_uFlags & NiAVObject::APP_CULLED)) {
            // C5BFB0 returns a retained object. Its last release comes after
            // unlink, recycling and decrementing the count, before wrapping.
            cursor = cell->m_pkNext;
            NiPointer<NiAVObject> held(object);
            if (cell->m_pkPrev)
                cell->m_pkPrev->m_pkNext = cell->m_pkNext;
            else
                emitters.m_pkHead = cell->m_pkNext;
            if (cell->m_pkNext)
                cell->m_pkNext->m_pkPrev = cell->m_pkPrev;
            else
                emitters.m_pkTail = cell->m_pkPrev;
            cell->m_element = static_cast<NiAVObject*>(nullptr);
            cell->~Cell();
            emitters.m_kItemCount.Deallocate(cell);
            --emitters.m_kItemCount.m_uiCount;
        } else {
            if (activeCount == maxCount)
                resume = cursor;
            ++activeCount;
            cursor = cursor->m_pkNext;
        }
        if (!cursor)
            cursor = emitters.m_pkHead;
    }
    if (resume)
        cursor = resume;
    if (activeCount > maxCount)
        activeCount = maxCount;
    if (!activeCount)
        cursor = nullptr;
}

// @fnv 0x00c5de70
void BSMasterParticleSystem::UpdateParticleSystemList()
{
    systems.RemoveAll();
    FindNiParticlesRecurse(this);
}

// @fnv 0x00c5e280
void BSMasterParticleSystem::FindNiParticlesRecurse(NiAVObject* object)
{
    if (!object)
        return;
    if (object->IsParticlesGeom()) {
        if (systems.m_usSize >= systems.m_usMaxSize)
            systems.SetSize(systems.m_usSize + systems.m_usGrowBy);
        systems.SetAt(systems.m_usSize, static_cast<NiParticles*>(object));
    } else if (auto* node = object->IsSceneNode()) {
        const unsigned count = node->m_kChildren.m_usSize;
        for (unsigned i = 0; i < count; ++i)
            if (auto* child = node->m_kChildren.m_pBase[i].m_pObject)
                FindNiParticlesRecurse(child);
    }
}

// @fnv 0x00c5dea0
void BSMasterParticleSystem::ClearAllParticles()
{
    const unsigned count = systems.m_usSize;
    for (unsigned i = 0; i < count; ++i)
        if (auto* child = systems.m_pBase[i])
            reinterpret_cast<unsigned char*>(child)[0xd8] = 1;
}

// @fnv 0x00c5eb90
bool BSMasterParticleSystem::ChildHasActiveParticles() const
{
    const unsigned count = systems.m_usSize;
    for (unsigned i = 0; i < count; ++i)
        if (auto* child = systems.m_pBase[i])
            if (child->m_spModelData.m_pObject->GetVertexCount())
                return true;
    return false;
}

// @fnv 0x00c5e350
void BSMasterParticleSystem::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    ClearUnreferencedEmitters();
    if (activeCount || ChildHasActiveParticles()) {
        elapsed += data.fTime;
        const float saved = data.fTime;
        data.fTime = elapsed;
        NiNode::UpdateDownwardPass(data, flags);
        data.fTime = saved;
    }
}

// @fnv 0x00c5e3d0
void BSMasterParticleSystem::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    ClearUnreferencedEmitters();
    if (activeCount || ChildHasActiveParticles()) {
        elapsed += data.fTime;
        const float saved = data.fTime;
        data.fTime = elapsed;
        NiNode::UpdateSelectedDownwardPass(data, flags);
        data.fTime = saved;
    }
}

// @fnv 0x00c5e450
void BSMasterParticleSystem::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    ClearUnreferencedEmitters();
    if (activeCount || ChildHasActiveParticles()) {
        elapsed += data.fTime;
        const float saved = data.fTime;
        data.fTime = elapsed;
        NiNode_UpdateRigidDownwardPass(this, 0, data, flags);
        data.fTime = saved;
    }
}
