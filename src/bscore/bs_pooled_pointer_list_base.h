#pragma once

#include "../../include/NiTListItem.h"
#include "../../include/NiTPointerAllocator.h"
#include "../../include/NiTPointerListBase.h"

// PC 00a1b940 is shared between lists with different payload types. Own the
// nodes, not the payloads: Menu deletes its tokens, Audio recycles messages.
template<class T> class BSPooledPointerList
    : public NiTPointerListBase<NiTPointerAllocator<unsigned>, T*>
{
    using Base = NiTPointerListBase<NiTPointerAllocator<unsigned>, T*>;
public:
    using Node = NiTListItem<T*>;
    BSPooledPointerList() : Base{} {}
    BSPooledPointerList(const BSPooledPointerList&) = delete;
    BSPooledPointerList& operator=(const BSPooledPointerList&) = delete;
    ~BSPooledPointerList() { ClearNodes(); }

    bool Empty() const { return !this->m_kItemCount.m_uiCount; }

    void Push(T* value);

    T* PopFront() { return Unlink(this->m_pkHead); } // 00ae7f90
    T* PopBack() { return Unlink(this->m_pkTail); }

    void ClearNodes() // 00ae8370
    {
        auto& count = this->m_kItemCount;
        while (auto* node = this->m_pkHead) {
            this->m_pkHead = node->m_pkNext;
            node->m_element = nullptr;
            count.Deallocate(node);
        }
        this->m_pkTail = nullptr;
        count.m_uiCount = 0;
    }

private:
    T* Unlink(Node* node)
    {
        if (!node)
            return nullptr;
        if (node->m_pkNext)
            node->m_pkNext->m_pkPrev = node->m_pkPrev;
        else
            this->m_pkTail = node->m_pkPrev;
        if (node->m_pkPrev)
            node->m_pkPrev->m_pkNext = node->m_pkNext;
        else
            this->m_pkHead = node->m_pkNext;
        auto* value = node->m_element;
        node->m_element = nullptr;
        this->m_kItemCount.Deallocate(node);
        --this->m_kItemCount.m_uiCount;
        return value;
    }
};

static_assert(sizeof(BSPooledPointerList<void>) == 3 * sizeof(void*), "pointer list header");
