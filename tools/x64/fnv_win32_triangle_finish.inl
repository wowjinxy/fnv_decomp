#include "fnv_win32_intersector.h"

// EB3640. Translate the cached segment, not the owning capsule.
float FnvCollision::CapsuleTriangle::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    NiSegment axis = static_cast<const NiCapsuleBV*>(volume)->m_kCapsule.segment;
    Triangle face = triangle;
    axis.origin += a * t;
    face.origin += b * t;
    float parameter;
    return float(double(SegmentTriangle(axis, face, parameter, u, v)) * invRadiusSquared - 1.0);
}

// EB5CE0. The triangle has not moved yet in the stored copy.
void FnvCollision::TriangleIntersector::Finish(const NiPoint3&, const NiPoint3& translation)
{
    point = (triangle.origin + triangle.edge0 * u) + triangle.edge1 * v;
    normal = -triangle.Normal();
    if (state == Contact)
        point += translation * time;
}
