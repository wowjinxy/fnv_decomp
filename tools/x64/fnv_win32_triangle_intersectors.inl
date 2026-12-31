#include "fnv_win32_intersector.h"

namespace FnvCollision
{
TriangleIntersector::TriangleIntersector(const NiBoundingVolume& shape,
    const NiPoint3& a, const NiPoint3& b, const NiPoint3& c,
    float duration, float step, float threshold, int iterations, float radius)
    : Intersector(duration, step, threshold, iterations), volume(&shape),
      triangle{a, b - a, c - a},
      invRadiusSquared(static_cast<float>(1.0 / (static_cast<double>(radius) * radius))),
      u(FLT_MAX), v(FLT_MAX)
{}

// EB5E30
SphereTriangle::SphereTriangle(const NiSphereBV& sphere, const NiPoint3& a,
    const NiPoint3& b, const NiPoint3& c, float duration, float step, float threshold, int iterations)
    : TriangleIntersector(sphere, a, b, c, duration, step, threshold, iterations, sphere.m_kSphere.m_fRadius)
{}

// EB3750
CapsuleTriangle::CapsuleTriangle(const NiCapsuleBV& capsule, const NiPoint3& a,
    const NiPoint3& b, const NiPoint3& c, float duration, float step, float threshold, int iterations)
    : TriangleIntersector(capsule, a, b, c, duration, step, threshold, iterations, capsule.m_kCapsule.radius)
{}
}
