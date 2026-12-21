#pragma once

#include "BSSimpleList.h"

// GetItem borrows the slot itself, not a copy of the stored value.
// @fnv 0x006815c0
template<class T> T& BSSimpleList<T>::GetItem()
{
    return m_item;
}

// @fnv 0x00726070
template<class T> BSSimpleList<T>* BSSimpleList<T>::GetNext()
{
    return m_pkNext;
}

// @fnv 0x008256d0
template<class T> bool BSSimpleList<T>::IsEmpty()
{
    return !m_pkNext && !m_item;
}
