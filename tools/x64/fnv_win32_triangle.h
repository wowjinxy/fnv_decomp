#pragma once

// DE9E10 / DE9F10 use aligned four-float packets. The distance is
// squared in XYZ; W on the output is not necessarily zero.
static_assert(sizeof(__m128) == 16 && alignof(__m128) == 16);
float __cdecl hkGeometryProcessing_squaredDistanceFromPointToLine(
    const __m128&, const __m128&, const __m128&, __m128&, float*);
float __cdecl hkGeometryProcessing_squaredDistanceFromPointToTriangle(
    const __m128&, const __m128&, const __m128&, const __m128&, __m128&, __m128*);
