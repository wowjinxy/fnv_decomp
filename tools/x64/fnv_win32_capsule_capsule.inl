#include "fnv_win32_capsule_queries.h"
#include "fnv_win32_scene_basis.h"

namespace FnvCollision
{
// EAEE50
float CapsuleCapsuleQuery::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    NiSegment left = first->m_kCapsule.segment;
    NiSegment right = second->m_kCapsule.segment;
    left.origin += a * t;
    right.origin += b * t;
    return float(double(SegmentSegment(left, right, u, v)) * scale - 1.0);
}

// EAEB50 / EAEF80: overlap uses the midpoint, even with unequal radii.
// Only the moving contact case advances both closest points first.
void FinishCapsulePair(Intersector& query, NiPoint3 left, NiPoint3 right,
                       const NiPoint3& a, const NiPoint3& b, float radius)
{
    if (query.state == Intersector::Contact)
    {
        left += a * query.time;
        right += b * query.time;
        query.normal = right - left;
        query.normal.Unitize();
        query.point = left + query.normal * radius;
        return;
    }
    query.point = (left + right) * 0.5f;
    if (left.x == right.x && left.y == right.y && left.z == right.z)
        query.normal = FnvBasis::UnitZ();
    else
    {
        query.normal = right - left;
        query.normal.Unitize();
    }
}

// EAEF80
void CapsuleCapsuleQuery::Finish(const NiPoint3& a, const NiPoint3& b)
{
    const auto& shape = first->m_kCapsule;
    const auto left = shape.segment.GetPoint(u);
    const auto right = second->m_kCapsule.segment.GetPoint(v);
    FinishCapsulePair(*this, left, right, a, b, shape.radius);
}
}
