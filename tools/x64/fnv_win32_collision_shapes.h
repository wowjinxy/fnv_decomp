#pragma once
#include "NiPoint3.h"

struct NiStream;

// The capsule's cached segment and radius occupy the last 28 bytes of
// NiCapsuleBV. They are compared together, not read as seven stream fields.
struct NiSegment
{
    NiPoint3 origin, direction;
    NiPoint3 GetPoint(float parameter) const; // EB6090
    bool operator==(const NiSegment&) const;
};

struct NiCapsule
{
    NiSegment segment;
    float radius;
    bool operator==(const NiCapsule&) const;
};

struct NiBox
{
    NiPoint3 center, axes[3];
    float extents[3];
    bool operator==(const NiBox&) const;
    void ComputeFromPoints(unsigned short count, const NiPoint3* points);
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
};

static_assert(sizeof(NiSegment) == 24 && offsetof(NiSegment, direction) == 12);
static_assert(sizeof(NiCapsule) == 28 && offsetof(NiCapsule, radius) == 24);
static_assert(sizeof(NiBox) == 60 && offsetof(NiBox, axes) == 12 && offsetof(NiBox, extents) == 48);
