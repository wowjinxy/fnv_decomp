// E9F8C0: reject motion away from the plane before the distance query.
bool __cdecl FnvCollision::TestCapsuleTriangle(float duration, void* volume, void* v,
    void* p0, void* p1, void* p2, void* w)
{
    const auto& cap = *static_cast<const NiCapsuleBV*>(volume);
    const auto& shape = cap.m_kCapsule;
    const auto& origin = *static_cast<const NiPoint3*>(p0);
    const Triangle tri{origin, *static_cast<const NiPoint3*>(p1) - origin,
                               *static_cast<const NiPoint3*>(p2) - origin};
    NiPoint3 velocity = *static_cast<const NiPoint3*>(v) - *static_cast<const NiPoint3*>(w);
    NiPoint3 n = -tri.edge0.Cross(tri.edge1);
    const float center = cap.m_kCenter.Dot(n);
    const float limit = cap.m_fExtent > shape.radius ? cap.m_fExtent : shape.radius;
    const float plane = origin.Dot(n);
    const float diff = center - plane;
    if (diff * diff > n.Dot(n) * limit * limit)
    {
        n.Unitize();
        NiPoint3 support;
        if (center > plane)
        {
            if (n.Dot(velocity) >= 0.0f)
                return false;
            support = cap.m_kCenter - n * limit;
        }
        else
        {
            if (n.Dot(velocity) <= 0.0f)
                return false;
            support = cap.m_kCenter + n * limit;
        }
        const double bound = plane + static_cast<double>(0.001f);
        if (support.Dot(n) > bound && (support + velocity * duration).Dot(n) > bound)
            return false;
    }

    float d2, s, t, r, u;
    if (Moving(velocity))
    {
        const auto& line = shape.segment;
        const Parallelogram swept{line.origin, line.direction, velocity * duration};
        d2 = TriangleParallelogram(tri, swept, s, t, r, u);
    }
    else
        d2 = SegmentTriangle(shape.segment, tri, r, s, t);
    const double radius = shape.radius;
    return d2 <= radius * radius;
}

#include "fnv_win32_triangle_contact.h"

// E9FDC0
bool __cdecl FnvCollision::FindCapsuleTriangle(float duration, void* volume, void* v,
    void* a, void* b, void* c, void* w, float* time, void* point, bool normals, void* n0, void* n1)
{
    return TriangleContact<CapsuleTriangle>(duration, *static_cast<const NiCapsuleBV*>(volume),
        *static_cast<const NiPoint3*>(a), *static_cast<const NiPoint3*>(b), *static_cast<const NiPoint3*>(c),
        *static_cast<const NiPoint3*>(v), *static_cast<const NiPoint3*>(w), *time, *static_cast<NiPoint3*>(point),
        normals, static_cast<NiPoint3*>(n0), static_cast<NiPoint3*>(n1));
}
