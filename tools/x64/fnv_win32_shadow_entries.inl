#pragma once

// PC 00E74D40. Only the owning shadow lists use this helper. A release
// may reenter the pointer pool, so do not recycle or lock a node early.
namespace {
template<class Item, class GetNext, class GetObject>
void ClearShadowEntries(Item*& head, Item*& tail, unsigned& count,
                        GetNext next, GetObject object)
{
    static_assert(sizeof(Item) == 12);
    NiTPointerAllocator<unsigned> pool;
    auto* item = head;
    while (item) {
        auto* current = item;
        item = next(current);
        auto& held = object(current);
        if (held) {
            static_cast<NiRefObject*>(held)->DecRefCount();
            held = nullptr;
        }
        pool.Deallocate(current);
    }
    count = 0;
    head = tail = nullptr;
}

template<class T>
void ClearShadowQueue(NiTPointerListBase<NiTPointerAllocator<unsigned>, NiPointer<T>>& list)
{
    using Item = NiTListItem<NiPointer<T>>;
    static_assert(offsetof(Item, m_element) == 8);
    ClearShadowEntries(list.m_pkHead, list.m_pkTail, list.m_kItemCount.m_uiCount,
                       [](Item* item) { return item->m_pkNext; },
                       [](Item* item) -> auto& { return item->m_element.m_pObject; });
}
}
