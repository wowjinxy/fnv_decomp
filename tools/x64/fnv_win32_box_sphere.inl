#include "fnv_win32_box_queries.h"

namespace FnvCollision
{
// EB3CA0
float BoxSphereQuery::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    NiBox bounds = box->m_kBox;
    bounds.center += a * t;
    const auto& sphere = static_cast<const NiSphereBV*>(other)->m_kSphere;
    NiPoint3 center(sphere.m_kCenter, sphere.y, sphere.z);
    center += b * t;
    return float(double(PointBox(&center, &bounds, axis, axis+1, axis+2)) * scale - 1.0);
}

// EB3D90. Overlap picks a different point depending on which shape
// is moving faster. Compare squared speeds, not relative speed.
void BoxSphereQuery::Finish(const NiPoint3& a, const NiPoint3& b)
{
    const auto& bounds = box->m_kBox;
    const auto& sphere = static_cast<const NiSphereBV*>(other)->m_kSphere;
    const NiPoint3 center(sphere.m_kCenter, sphere.y, sphere.z);
    const auto onBox = [&](NiPoint3 p) {
        for (int i = 0; i < 3; ++i)
            p += bounds.axes[i] * axis[i];
        return p;
    };
    if (state == Contact)
    {
        point = onBox(bounds.center + a * time);
        normal = center + b * time - point;
        normal.Unitize();
        return;
    }
    const auto squared = [](const NiPoint3& v) {
        return float(double(v.x)*v.x + double(v.y)*v.y + double(v.z)*v.z);
    };
    const float delta = squared(b) - squared(a);
    if (delta < -1e-5f)
    {
        NiPoint3 direction = a;
        direction.Unitize();
        direction = bounds.center - direction * (2.0f * sphere.m_fRadius) - center;
        direction.Unitize();
        point = center + direction * sphere.m_fRadius;
        normal = -direction;
        return;
    }
    point = delta > 1e-5f ? onBox(bounds.center) : (center + bounds.center) * 0.5f;
    normal = center - point;
    normal.Unitize();
}
}
