#pragma once
#include "BSStringT.h"

// PC 00559450: borrow the string buffer, including a possible null.
template <class T> inline const T* BSStringT<T>::String() const
{
    return pString;
}
