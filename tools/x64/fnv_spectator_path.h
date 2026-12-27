#pragma once
#include "NiPoint3.h"
#include <cstddef>

class PathingAvoidNodeArray;

// Borrowed prefix of the PC spectator package. The shared SpectatorPackage
// declaration stops before these fields; this view never constructs a package.
struct SpectatorPathView
{
    unsigned char prefix[0x8c];
    float distance;
    unsigned char reserved[4];
    NiPoint3 eventCenter;
    unsigned char threats[16];

    NiPoint3 GetEventCenter() const;
    PathingAvoidNodeArray* CreateAvoidNodeArray();
};
static_assert(offsetof(SpectatorPathView, distance) == 0x8c);
static_assert(offsetof(SpectatorPathView, eventCenter) == 0x94);
static_assert(offsetof(SpectatorPathView, threats) == 0xa0);
