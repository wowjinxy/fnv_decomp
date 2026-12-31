#include "fnv_win32_collision_distances.h"
#include "fnv_win32_collision_triangles.h"

// EAC240. Unlike E9F620, compare against the radius squared in double.
bool __cdecl FnvCollision::TestSphereTriangle(float duration, void* volume, void* v,
    void* p0, void* p1, void* p2, void* w)
{
    const auto& ball = static_cast<const NiSphereBV*>(volume)->m_kSphere;
    const auto& origin = *static_cast<const NiPoint3*>(p0);
    const Triangle tri{origin, *static_cast<const NiPoint3*>(p1) - origin,
                               *static_cast<const NiPoint3*>(p2) - origin};
    NiPoint3 center;
    center.x = ball.m_kCenter;
    center.y = ball.y;
    center.z = ball.z;
    const NiPoint3 velocity = *static_cast<const NiPoint3*>(v) - *static_cast<const NiPoint3*>(w);
    float d2, r, s, t;
    if (SpherePointsDiffer(velocity, NiPoint3::ZERO))
        d2 = SegmentTriangle({center, velocity * duration}, tri, r, s, t);
    else
        d2 = PointTriangle(center, tri, s, t);
    const double radius = ball.m_fRadius;
    return d2 <= radius * radius;
}

#include "fnv_win32_triangle_contact.h"

// EAC3F0
bool __cdecl FnvCollision::FindSphereTriangle(float duration, void* volume, void* v,
    void* a, void* b, void* c, void* w, float* time, void* point, bool normals, void* n0, void* n1)
{
    return TriangleContact<SphereTriangle>(duration, *static_cast<const NiSphereBV*>(volume),
        *static_cast<const NiPoint3*>(a), *static_cast<const NiPoint3*>(b), *static_cast<const NiPoint3*>(c),
        *static_cast<const NiPoint3*>(v), *static_cast<const NiPoint3*>(w), *time, *static_cast<NiPoint3*>(point),
        normals, static_cast<NiPoint3*>(n0), static_cast<NiPoint3*>(n1));
}
