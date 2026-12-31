#include "fnv_win32_box_queries.h"

namespace FnvCollision
{
// EB38F0
float BoxCapsuleQuery::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    NiBox bounds = box->m_kBox;
    NiSegment segment = static_cast<const NiCapsuleBV*>(other)->m_kCapsule.segment;
    bounds.center += a * t;
    segment.origin += b * t;
    float parameter;
    return float(double(SegmentBox(&segment, &bounds, &parameter, axis, axis+1, axis+2)) * scale - 1.0);
}

// EB3A00 uses exact side comparisons, negative first even on a zero extent.
void BoxCapsuleQuery::Finish(const NiPoint3& a, const NiPoint3& b)
{
    const NiBox& bounds = box->m_kBox;
    point = bounds.center;
    point += a * time;
    int sides[3];
    for (int i = 0; i < 3; ++i)
    {
        point += bounds.axes[i] * axis[i];
        sides[i] = axis[i] == -bounds.extents[i] ? -1 : axis[i] == bounds.extents[i] ? 1 : 0;
    }
    normal = BoxFaceNormal(bounds, sides[0], sides[1], sides[2], b - a);
}
}
