#pragma once
#include <cstddef>
#include <new>
#include "NiRefObject.h"
#include "NiTListItem.h"
#include "NiTPointerListBase.h"
#include "NiTPointerAllocator.h"

namespace FnvPresentedTargets {
using Node = NiTListItem<NiRefObject*>;
using List = NiTPointerListBase<NiTPointerAllocator<unsigned>, NiRefObject*>;
static_assert(sizeof(Node) == 12 && offsetof(Node, m_element) == 8);
static_assert(sizeof(List) == 12 && offsetof(List, m_pkHead) == 0 &&
              offsetof(List, m_pkTail) == 4 && offsetof(List, m_kItemCount) == 8);

// PC E7562A: only +900..90B belongs to this list; +90C is a different owner.
constexpr size_t Offset = 0x900 - 0x8cc;
template<size_t N> inline void Initialize(unsigned char (&storage)[N])
{
    static_assert(Offset + sizeof(List) <= N);
    ::new (storage + Offset) List{};
}

template<size_t N> inline List& Get(unsigned char (&storage)[N])
{
    static_assert(Offset + sizeof(List) <= N);
    auto* list = reinterpret_cast<List*>(storage + Offset);
#if _MSVC_LANG >= 201703L
    list = std::launder(list);
#endif
    return *list;
}

// E6E830: release the payload before returning the slot to the shared pool.
inline void ReleaseNode(Node* node)
{
    if (node->m_element) {
        node->m_element->DecRefCount();
        node->m_element = nullptr;
    }
    NiTPointerAllocator<unsigned>{}.Deallocate(node);
}

// E74F81: RemoveHead returns a retained pointer. Final release happens only
// after the node has been recycled and the list count has been decremented.
inline void Drop(List& list)
{
    while (list.m_kItemCount.m_uiCount) {
        auto* node = list.m_pkHead;
        list.m_pkHead = node->m_pkNext;
        if (list.m_pkHead)
            list.m_pkHead->m_pkPrev = nullptr;
        else
            list.m_pkTail = nullptr;
        auto* held = node->m_element;
        if (held)
            held->IncRefCount();
        ReleaseNode(node);
        --list.m_kItemCount.m_uiCount;
        if (held)
            held->DecRefCount();
    }
}

// E760A4 -> E74D40: destruction instead walks next links and clears the
// entire list at the end, with no temporary reference on each element.
template<size_t N> inline void Destroy(unsigned char (&storage)[N])
{
    auto& list = Get(storage);
    auto* node = list.m_pkHead;
    while (node) {
        auto* next = node->m_pkNext;
        ReleaseNode(node);
        node = next;
    }
    list = {};
}
}
