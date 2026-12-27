#pragma once
#include "NiPoint3.h"
#include <stddef.h>

// The path builder and activation routines have private three-float views.
// Copy the borrowed point without aliasing unrelated C++ classes.
template<class T>
static T fnvDoorPoint(const NiPoint3& source)
{
    static_assert(sizeof(T) == sizeof(NiPoint3) && sizeof(T) == 12);
    static_assert(offsetof(T, x) == 0 && offsetof(T, y) == 4 && offsetof(T, z) == 8);
    static_assert(__is_trivially_copyable(T));
    return __builtin_bit_cast(T, source);
}
