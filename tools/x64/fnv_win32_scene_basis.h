#pragma once

#include "NiMatrix3.h"
#include <string.h>

// PC 011A9448, 011A946C, 011A9478, 011A9484, 011A9490 and 011F4248.
// Copy into the caller's real type. Some local views use integer storage
// for the same bits. Never run a dynamic constructor for these defaults.
namespace FnvBasis {
constexpr float Identity[3][3] = {{1,0,0}, {0,1,0}, {0,0,1}};
constexpr float ZeroMatrix[3][3] = {};
constexpr float Ones[3] = {1,1,1};

template<class T, class U>
inline void Copy(T& dst, const U& src)
{
    static_assert(sizeof(T) == sizeof(U) && __is_trivially_copyable(T));
    memcpy(&dst, &src, sizeof(src));
}

inline NiPoint3 Point(const float (&axis)[3])
{
    NiPoint3 result;
    Copy(result, axis);
    return result;
}

static inline NiPoint3 UnitX() { return Point(Identity[0]); }
static inline NiPoint3 UnitY() { return Point(Identity[1]); }
static inline NiPoint3 UnitZ() { return Point(Identity[2]); }
}
