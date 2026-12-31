#pragma once
#include <type_traits>
#include "fnv_win32_intersector.h"
#include "fnv_win32_collision_triangles.h"

namespace FnvCollision
{
// Match the PC's single store after each dot product or cross component.
inline float Project(const NiPoint3& a, const NiPoint3& b)
{
    return static_cast<float>(double(a.x) * b.x + double(a.y) * b.y + double(a.z) * b.z);
}

inline NiPoint3 TriangleCross(const Triangle& tri)
{
    const auto& a = tri.edge0;
    const auto& b = tri.edge1;
    return NiPoint3(float(double(a.y)*b.z - double(a.z)*b.y),
                    float(double(a.z)*b.x - double(a.x)*b.z),
                    float(double(a.x)*b.y - double(a.y)*b.x));
}

// EAC3F0 and E9FDC0. The early tests leave all outputs intact on a miss.
// Once the solver runs the caller always gets its time, even on failure.
template<class Query, class Volume>
bool TriangleContact(float duration, const Volume& shape, const NiPoint3& a,
    const NiPoint3& b, const NiPoint3& c, const NiPoint3& velocity, const NiPoint3& translation,
    float& time, NiPoint3& point, bool normals, NiPoint3* n0, NiPoint3* n1)
{
    const Triangle tri{a, b - a, c - a};
    float u, v, radius, extent, distance;
    NiPoint3 center;
    if constexpr (std::is_same_v<Volume, NiSphereBV>)
    {
        const auto& s = shape.m_kSphere;
        center = NiPoint3(s.m_kCenter, s.y, s.z);
        radius = extent = s.m_fRadius;
        distance = PointTriangle(center, tri, u, v);
    }
    else
    {
        center = shape.m_kCenter;
        radius = shape.m_kCapsule.radius;
        extent = shape.m_fExtent > radius ? shape.m_fExtent : radius;
        float position;
        distance = SegmentTriangle(shape.m_kCapsule.segment, tri, position, u, v);
    }
    const float radiusSquared = radius * radius;
    if (distance - radiusSquared <= 0)
    {
        time = 0;
        point = (a + tri.edge0 * u) + tri.edge1 * v;
        if (normals)
        {
            *n1 = tri.Normal();
            *n0 = -*n1;
        }
        return true;
    }

    const NiPoint3 motion = velocity - translation;
    if (double(Project(motion, motion)) * duration <= double(1e-5f))
        return false;
    NiPoint3 normal = -TriangleCross(tri);
    const float side = Project(normal, center);
    const float plane = Project(normal, a);
    const float delta = side - plane;
    const float lengthSquared = Project(normal, normal);
    float bound;
    if constexpr (std::is_same_v<Volume, NiSphereBV>)
        bound = lengthSquared * radiusSquared;
    else
        bound = float(double(lengthSquared) * extent * extent);
    if (double(delta) * delta > bound)
    {
        normal.Unitize();
        const float speed = Project(normal, motion);
        NiPoint3 support;
        if (side > plane)
        {
            if (speed >= 0)
                return false;
            support = center - normal * extent;
        }
        else
        {
            if (speed <= 0)
                return false;
            support = center + normal * extent;
        }
        // This is a signed comparison against the normalized plane.
        const double limit = Project(normal, a) + double(0.001f);
        if (Project(normal, support) > limit && Project(normal, support + motion * duration) > limit)
            return false;
    }

    Query query(shape, a, b, c, duration, 0.001f, 0.0001f, 32);
    query.Find(velocity, translation);
    time = query.time;
    if (query.state != Intersector::Overlap && query.state != Intersector::Contact)
        return false;
    point = query.point;
    if (normals)
    {
        *n0 = query.normal;
        *n1 = -*n0;
    }
    return true;
}
}
