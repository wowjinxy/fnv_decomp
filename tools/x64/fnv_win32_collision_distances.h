#pragma once
#include "fnv_win32_collision_shapes.h"

// E9F760 forms a parallelogram from segment 1 and its displacement.
// The two parameters range independently over [0,1], unlike a triangle.
namespace FnvCollision
{
    struct Parallelogram
    {
        NiPoint3 origin, edge0, edge1;
    };
    static_assert(sizeof(Parallelogram) == 36 && offsetof(Parallelogram, edge1) == 24);

    float __cdecl PointSegment(const NiPoint3&, const NiSegment&, float&);              // EAF1F0
    float __cdecl SegmentSegment(const NiSegment&, const NiSegment&, float&, float&); // EAF310
    float __cdecl PointParallelogram(const NiPoint3&, const Parallelogram&, float&, float&); // EB6150
    float __cdecl SegmentParallelogram(const NiSegment&, const Parallelogram&,
                                       float&, float&, float&);                      // EAFF20
}
