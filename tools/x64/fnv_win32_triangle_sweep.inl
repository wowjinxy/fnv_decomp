#include "fnv_win32_collision_distances.h"
#include "fnv_win32_collision_triangles.h"

namespace FnvCollision
{
// EB3230. Three triangle edges against the parallelogram, then all
// four parallelogram edges against the triangle. The first tie wins.
float __cdecl TriangleParallelogram(const Triangle& a, const Parallelogram& b,
                                   float& au, float& av, float& bu, float& bv)
{
    float best = SegmentParallelogram({a.origin, a.edge0}, b, au, bu, bv);
    av = 0.0f;
    float x, y, z;
    float candidate = SegmentParallelogram({a.origin, a.edge1}, b, x, y, z);
    if (candidate < best)
    {
        best = candidate;
        au = 0.0f; av = x; bu = y; bv = z;
    }
    candidate = SegmentParallelogram({a.edge0 + a.origin, a.edge1 - a.edge0}, b, x, y, z);
    if (candidate < best)
    {
        best = candidate;
        au = 1.0f - x; av = x; bu = y; bv = z;
    }
    auto edge = [&](const NiSegment& segment, bool alongU, float fixed) {
        float r, u, v;
        float d2 = SegmentTriangle(segment, a, r, u, v);
        if (d2 < best)
        {
            best = d2;
            au = u; av = v;
            bu = alongU ? r : fixed;
            bv = alongU ? fixed : r;
        }
    };
    edge({b.origin, b.edge0}, true, 0);
    edge({b.origin, b.edge1}, false, 0);
    edge({b.edge1 + b.origin, b.edge0}, true, 1);
    edge({b.origin + b.edge0, b.edge1}, false, 1);
    return best;
}
}
