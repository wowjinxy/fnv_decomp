#pragma once

#include "hkpBroadPhase.h"
#include <type_traits>

// The legacy world TU packs hkVector4 as a struct; the sweep TU uses
// the class header. Pass the two 16-byte bounds by address only, with
// one C linkage name and a checked factory type on both sides.
extern "C" hkpBroadPhase* __cdecl hk3AxisSweep16CreateBroadPhase(
    const hkVector4&, const hkVector4&, int);
static_assert(sizeof(hkVector4) == 16 && offsetof(hkVector4, m_vComponents) == 0);
static_assert(std::is_same_v<decltype(&hk3AxisSweep16CreateBroadPhase), hkpBroadPhase::createBroadPhaseFunc>);
