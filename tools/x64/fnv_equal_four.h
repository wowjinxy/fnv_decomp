#pragma once
#include <stddef.h>
#include <string.h>

// PC 00A92660, and its negation 00A926B0. The callers pass spheres,
// planes or quaternions. Compare as floats (+0 == -0, NaNs unequal),
// without treating one of those types as an instance of another.
namespace FnvScene {
template<class T>
inline bool EqualFour(const T& left, const T& right)
{
    float a[4], b[4];
    static_assert(sizeof(T) == sizeof(a));
    memcpy(a, &left, sizeof(a));
    memcpy(b, &right, sizeof(b));
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}
}
