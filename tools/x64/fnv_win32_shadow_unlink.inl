#pragma once
#include "fnv_win32_shadow_dispatch.h"
#include "fnv_win32_shadow_queue.h"
#include "NiTPointerAllocator.h"

static_assert(offsetof(ShadowSceneNode, lLightList) == 0xb4);
static_assert(offsetof(ShadowSceneNode, lShadowLightList) == 0xc0);
static_assert(offsetof(ShadowSceneNode, pBSPortalGraph) == 0x1e0);
static_assert(offsetof(ShadowSceneLight, bCastShadow) == 0xec);
static_assert(offsetof(ShadowSceneLight, pPortalGraph) == 0x240);
static_assert(sizeof(ShadowListItem) == 12 && offsetof(ShadowListItem, light) == 8);

namespace {
ShadowListItem* FindShadowEntry(ShadowList& list, ShadowSceneLight* light)
{
    for (auto* item = list.head; item; item = item->next)
        if (item->light == light)
            return item;
    return nullptr;
}

// B9EFA0 selects B9E7C0 or B9E850 at the ends. Each returns a held
// light, advances the caller's iterator and releases the list's reference
// through E6E830 before reducing the count. Middle removal copies its
// local result once more before returning.
NiPointer<ShadowSceneLight> UnlinkShadowEntry(ShadowList& list, ShadowListItem*& position)
{
    auto* node = position;
    bool middle = node != list.head && node != list.tail;
    position = node->next;
    if (node == list.head)
        list.head = node->next;
    else if (node->prev)
        node->prev->next = node->next;
    if (node == list.tail)
        list.tail = node->prev;
    else if (node->next)
        node->next->prev = node->prev;

    NiPointer<ShadowSceneLight> held(node->light);
    if (node->light) {
        node->light->DecRefCount();
        node->light = nullptr;
    }
    NiTPointerAllocator<unsigned>().Deallocate(node);
    --list.count;
    if (middle)
        return NiPointer<ShadowSceneLight>(held.m_pObject);
    return held;
}

// B9FCC0 returns the input on a miss; only the first match is removed.
NiPointer<ShadowSceneLight> RemoveShadowEntry(ShadowList& list, ShadowSceneLight* light)
{
    auto* item = FindShadowEntry(list, light);
    if (!item)
        return NiPointer<ShadowSceneLight>(light);
    auto removed = UnlinkShadowEntry(list, item);
    return NiPointer<ShadowSceneLight>(removed.m_pObject);
}
}
