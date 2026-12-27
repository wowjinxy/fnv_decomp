#pragma once

#include "NiColor.h"

extern NiColor DAT_011f4998;

namespace FnvShadeRGB {
// 004390C0 is ordered component equality, not a byte comparison.
// 00439090 negates it. Keep signed zero equal and NaNs unequal.
inline bool Equal(const NiColor& a, const NiColor& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b;
}
inline bool Different(const NiColor& a, const NiColor& b)
{
    return !Equal(a, b);
}
}
