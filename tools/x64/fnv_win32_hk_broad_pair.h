#pragma once
#include <cstddef>

class hkpBroadPhaseHandle;

// Pair element in the shared hkpBroadPhase interface, as used by hkpPhantom.
// Not the ray-cast callback hkpBroadPhaseCastCollector.
class BroadPhaseCastCollector {
public:
    hkpBroadPhaseHandle* m_kPointA;
    hkpBroadPhaseHandle* m_kPointB;
};
static_assert(sizeof(BroadPhaseCastCollector) == 8 && offsetof(BroadPhaseCastCollector, m_kPointB) == 4);
