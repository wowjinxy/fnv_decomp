#pragma once
#include "NiRect.h"

namespace FnvStartup {
// PC 011AD840. Do not change the initial camera port used during construction.
extern NiRect<float> WorldDisplayPort;
static_assert(sizeof(WorldDisplayPort) == 16);

// Several recovered local rectangles use a different class for the same
// four values. Convert by value rather than aliasing incompatible structs.
template<class T> inline T DisplayPortAs()
{
    const auto& p = WorldDisplayPort;
    return T{p.m_fMinimumU, p.m_fMaximumU, p.m_fMinimumV, p.m_fMaximumV};
}
}
extern unsigned char DAT_011f948a;
