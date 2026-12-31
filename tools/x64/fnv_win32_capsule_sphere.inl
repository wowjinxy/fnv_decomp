#include "fnv_win32_capsule_queries.h"

namespace FnvCollision
{
// EAEA50
float CapsuleSphereQuery::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    NiSegment axis = first->m_kCapsule.segment;
    const auto& ball = second->m_kSphere;
    NiPoint3 center(ball.m_kCenter, ball.y, ball.z);
    axis.origin += a * t;
    center += b * t;
    return float(double(PointSegment(center, axis, u)) * scale - 1.0);
}

// EAEB50
void CapsuleSphereQuery::Finish(const NiPoint3& a, const NiPoint3& b)
{
    const auto& shape = first->m_kCapsule;
    const auto& ball = second->m_kSphere;
    FinishCapsulePair(*this, shape.segment.GetPoint(u), NiPoint3(ball.m_kCenter, ball.y, ball.z),
                      a, b, shape.radius);
}
}
