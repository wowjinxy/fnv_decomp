#pragma once

#include <stddef.h>

// Four independently tested bytes, then the search radius (PC 0x011a5650).
struct CombatLocationInfo
{
    bool bSkipSearch;
    bool bMeasure;
    bool bUseCoveredMove;
    bool bUseMovementAvoidance;
    float fRadius;
};

static_assert(sizeof(void*) != 4 || sizeof(CombatLocationInfo) == 8, "PC combat location stride");
static_assert(sizeof(void*) != 4 || offsetof(CombatLocationInfo, bMeasure) == 1, "PC location measurement");
static_assert(sizeof(void*) != 4 || offsetof(CombatLocationInfo, bUseCoveredMove) == 2, "PC covered move");
static_assert(sizeof(void*) != 4 || offsetof(CombatLocationInfo, bUseMovementAvoidance) == 3, "PC movement avoidance");
static_assert(sizeof(void*) != 4 || offsetof(CombatLocationInfo, fRadius) == 4, "PC location radius");

// Storage extent only. The adjacent debug-name table is not an enum bound.
extern const CombatLocationInfo g_combatLocationInfo[22];
