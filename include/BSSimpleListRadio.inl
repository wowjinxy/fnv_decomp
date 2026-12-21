#pragma once

#include "BSSimpleList.h"
#include "FalloutRadio.h"

// PC 005F65D0 tests even a null item against the inline head.
template<> inline bool BSSimpleList<FalloutRadio::RadioReceiver*>::IsInList(FalloutRadio::RadioReceiver*& item)
{
    const BSSimpleList* node = this;
    while (node && node->m_item != item)
        node = node->m_pkNext;
    return node != nullptr;
}

// PC 00905330 removes one matching pointer. The item can be a reference
// to the head slot itself, and the detached node must not delete the tail.
template<> inline void BSSimpleList<FalloutRadio::RadioReceiver*>::Remove(FalloutRadio::RadioReceiver* const& item)
{
    if (!item || IsEmpty())
        return;
    BSSimpleList* node = this;
    BSSimpleList* previous = this;
    while (node && node->m_item != item)
    {
        previous = node;
        node = node->m_pkNext;
    }
    if (!node)
        return;
    if (node == this)
        RemoveHead();
    else
    {
        previous->m_pkNext = node->m_pkNext;
        node->m_pkNext = nullptr;
        delete node;
    }
}
