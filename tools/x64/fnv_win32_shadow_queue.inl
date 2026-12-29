#include "fnv_win32_shadow_queue.h"
#include <new>

// FB98F0 and FB9900 initialize two aligned, zero-depth locks.
RecursiveSpinLock g_shadowLightQueueLock;
RecursiveSpinLock g_shadowObjectQueueLock;

static_assert(offsetof(ShadowSceneNode, lLightQueueAdd) == 0xe4);
static_assert(offsetof(ShadowSceneNode, lLightQueueRemove) == 0xf0);
static_assert(offsetof(ShadowSceneNode, lLightQueueUpdate) == 0xfc);
static_assert(offsetof(ShadowSceneNode, lObjectQueueUpdate) == 0x108);
static_assert(offsetof(ShadowSceneNode, lObjectQueueUpdateActiveOnly) == 0x114);
static_assert(offsetof(ShadowSceneNode, bAllowLightRemoveQueues) == 0x1fc);
static_assert(offsetof(ShadowSceneLight, spShadowScene) == 0x128);

namespace {
// 00A5A310: 0043A010 returns a cleared 3-word slot in the shared
// pointer pool. This node owns exactly one reference until 00E74D40.
template<class T>
void AppendShadowEntry(NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<T>>& list,
                       T* const& value)
{
    using Node = NiTListItem<NiPointer<T>>;
    static_assert(sizeof(Node) == 12 && offsetof(Node, m_element) == 8);
    auto* item = ::new (list.m_kItemCount.Allocate()) Node;
    item->m_element.m_pObject = value;
    if (value)
        static_cast<NiRefObject*>(value)->IncRefCount();
    item->m_pkNext = nullptr;
    item->m_pkPrev = list.m_pkTail;
    if (list.m_pkTail)
        list.m_pkTail->m_pkNext = item;
    else
        list.m_pkHead = item;
    ++list.m_kItemCount.m_uiCount;
    list.m_pkTail = item;
}
}

template<> void NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<ShadowSceneLight>>::AddTail(
    const NiPointer<ShadowSceneLight>& light)
{
    AppendShadowEntry<ShadowSceneLight>(*this, light.m_pObject);
}

// @fnv 0x00b5cff0
void __fastcall QueueLightRemoval(ShadowSceneNode* self, int, const NiPointer<ShadowSceneLight>& light)
{
    if (!light.m_pObject || !self->bAllowLightRemoveQueues)
        return;
    g_shadowLightQueueLock.Lock(nullptr);
    self->lLightQueueRemove.AddTail(light);
    g_shadowLightQueueLock.Unlock();
}

// @fnv 0x00b5d9f0
// The reconstructed name is misleading: this queues a lighting update.
void ShadowSceneNode::RemoveSceneObject(NiAVObject* object, bool activeOnly)
{
    if (!object)
        return;
    g_shadowObjectQueueLock.Lock(nullptr);
    // PC holds a temporary across the insertion; its release precedes unlock.
    auto* ref = static_cast<NiRefObject*>(object);
    ref->IncRefCount();
    AppendShadowEntry<NiAVObject>(activeOnly ? lObjectQueueUpdateActiveOnly : lObjectQueueUpdate,
                                  object);
    ref->DecRefCount();
    g_shadowObjectQueueLock.Unlock();
}
