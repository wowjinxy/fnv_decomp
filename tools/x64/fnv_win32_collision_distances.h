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
    struct Triangle
    {
        NiPoint3 origin, edge0, edge1;
        NiPoint3 Normal() const; // EB3830
    };
    static_assert(sizeof(Triangle) == 36 && offsetof(Triangle, edge1) == 24);

    float __cdecl PointSegment(const NiPoint3&, const NiSegment&, float&);              // EAF1F0
    float __cdecl PointBox(const NiPoint3*, const NiBox*, float*, float*, float*);       // EB42E0
    float __cdecl SegmentBox(const NiSegment*, const NiBox*, float*, float*, float*, float*); // EB50F0
    float __cdecl SegmentSegment(const NiSegment&, const NiSegment&, float&, float&); // EAF310
    float __cdecl PointParallelogram(const NiPoint3&, const Parallelogram&, float&, float&); // EB6150
    float __cdecl SegmentParallelogram(const NiSegment&, const Parallelogram&,
                                       float&, float&, float&);                      // EAFF20
    float __cdecl PointTriangle(const NiPoint3&, const Triangle&, float&, float&);    // EB5450
    float __cdecl SegmentTriangle(const NiSegment&, const Triangle&,
                                  float&, float&, float&);                           // EB1D20
    float __cdecl TriangleParallelogram(const Triangle&, const Parallelogram&,
                                         float&, float&, float&, float&);            // EB3230
}
