#include "fnv_win32_box_queries.h"

namespace FnvCollision
{
BoxQuery::BoxQuery(const NiBoxBV& a, const NiBoundingVolume& b, float duration,
                   float step, float threshold, int iterations, float radius)
    : Intersector(duration, step, threshold, iterations), box(&a), other(&b),
      scale(float(1.0 / (double(radius) * radius))), axis{FLT_MAX, FLT_MAX, FLT_MAX}
{}

// EB3890: the radius belongs to the capsule, not its extent.
BoxCapsuleQuery::BoxCapsuleQuery(const NiBoxBV& a, const NiCapsuleBV& b,
    float duration, float step, float threshold, int iterations)
    : BoxQuery(a, b, duration, step, threshold, iterations, b.m_kCapsule.radius)
{}

// EB3C40
BoxSphereQuery::BoxSphereQuery(const NiBoxBV& a, const NiSphereBV& b,
    float duration, float step, float threshold, int iterations)
    : BoxQuery(a, b, duration, step, threshold, iterations, b.m_kSphere.m_fRadius)
{}
}
