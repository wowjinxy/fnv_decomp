#include "NiBoxBV.h"
#include "NiSphereBV.h"
#include "fnv_win32_collision_distances.h"
#include <cmath>

namespace FnvCollision
{
// EA7530: the table receives bounding volumes; the clamp at EA7730
// uses the same path with an unchanged center and a 0.01f allowance.
static bool SweepBoxSphere(float duration, const NiBox& box, const NiPoint3& v,
                           const NiPoint3& center, float radius, const NiPoint3& w)
{
    const NiPoint3 d(center.x - box.center.x, center.y - box.center.y, center.z - box.center.z);
    auto inside = [&](int i) {
        const auto& a = box.axes[i];
        const float dot = d.x * a.x + d.y * a.y + d.z * a.z;
        return std::fabs(dot) <= box.extents[i];
    };
    if (inside(0) && inside(1) && inside(2))
        return true;

    float distance, t, x, y, z;
    const NiPoint3 relative(w.x - v.x, w.y - v.y, w.z - v.z);
    if (relative.x != 0 || relative.y != 0 || relative.z != 0) {
        const NiSegment path{center, relative * duration};
        distance = SegmentBox(&path, &box, &t, &x, &y, &z);
    } else {
        distance = PointBox(&center, &box, &x, &y, &z);
    }
    return distance <= static_cast<double>(radius) * radius;
}

bool __cdecl BoxSphere(float duration, void* a, void* v, void* b, void* w)
{
    const auto& sphere = static_cast<NiSphereBV*>(b)->m_kSphere;
    return SweepBoxSphere(duration, static_cast<NiBoxBV*>(a)->m_kBox, *static_cast<NiPoint3*>(v),
        NiPoint3(sphere.m_kCenter, sphere.y, sphere.z), sphere.m_fRadius, *static_cast<NiPoint3*>(w));
}
}
