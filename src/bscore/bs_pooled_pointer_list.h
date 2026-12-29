#pragma once

#include <new>
#include "bs_pooled_pointer_list_base.h"

// Keep placement new out of headers which only contain a list member.
template<class T> void BSPooledPointerList<T>::Push(T* value)
{
    auto& count = this->m_kItemCount;
    auto* node = ::new (count.Allocate()) Node{nullptr, this->m_pkTail, value};
    if (this->m_pkTail)
        this->m_pkTail->m_pkNext = node;
    else
        this->m_pkHead = node;
    this->m_pkTail = node;
    ++count.m_uiCount;
}
