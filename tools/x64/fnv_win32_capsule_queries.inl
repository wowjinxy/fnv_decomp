#include "fnv_win32_capsule_queries.h"

namespace FnvCollision
{
// EAE9E0, EAEDC0: round the sum, then the reciprocal of the square.
static float InverseRadiusSumSquared(float a, float b)
{
    const float sum = a + b;
    return float(1.0 / (double(sum) * sum));
}

CapsuleSphereQuery::CapsuleSphereQuery(const NiCapsuleBV& a, const NiSphereBV& b,
    float duration, float step, float threshold, int iterations)
    : Intersector(duration, step, threshold, iterations), first(&a), second(&b),
      scale(InverseRadiusSumSquared(a.m_kCapsule.radius, b.m_kSphere.m_fRadius)), u(FLT_MAX)
{}

CapsuleCapsuleQuery::CapsuleCapsuleQuery(const NiCapsuleBV& a, const NiCapsuleBV& b,
    float duration, float step, float threshold, int iterations)
    : Intersector(duration, step, threshold, iterations), first(&a), second(&b),
      scale(InverseRadiusSumSquared(a.m_kCapsule.radius, b.m_kCapsule.radius)), u(FLT_MAX), v(FLT_MAX)
{}
}
