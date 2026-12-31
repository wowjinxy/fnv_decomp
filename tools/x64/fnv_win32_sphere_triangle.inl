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
