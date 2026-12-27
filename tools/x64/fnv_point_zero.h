#pragma once
#include "NiPoint3.h"
#include <string.h>

namespace FnvPoint {
// 011F426C, 011F4270 and 011F4274 are three consecutive floats.
// A few matching units model them as words. Preserve their representation.
static_assert(sizeof(NiPoint3) == 12 && offsetof(NiPoint3, z) == 8);
inline void CopyZero(void* destination)
{
    memcpy(destination, &NiPoint3::ZERO, sizeof(NiPoint3));
}

template<class T>
inline T ZeroValue()
{
    static_assert(sizeof(T) == sizeof(NiPoint3) && __is_trivially_copyable(T));
    T value;
    CopyZero(&value);
    return value;
}
}
