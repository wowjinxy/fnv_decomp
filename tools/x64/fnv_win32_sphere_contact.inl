#include "fnv_win32_scene_basis.h"

// EABB20, find[0]. The sphere stores the center as three scalars.
// Never reinterpret the sphere as a vector or borrow another unit's V3.
namespace FnvCollision
{
bool __cdecl FindSphereSphere(float duration, void* first, void* velocity0,
    void* second, void* velocity1, float* time, void* point, bool normals,
    void* normal0, void* normal1)
{
    const auto& a = static_cast<const NiSphereBV*>(first)->m_kSphere;
    const auto& b = static_cast<const NiSphereBV*>(second)->m_kSphere;
    const auto& v = *static_cast<const NiPoint3*>(velocity0);
    const auto& w = *static_cast<const NiPoint3*>(velocity1);
    auto* contact = static_cast<NiPoint3*>(point);
    auto* n0 = static_cast<NiPoint3*>(normal0);
    auto* n1 = static_cast<NiPoint3*>(normal1);

    const auto center = [](const NiSphere& s) {
        NiPoint3 p;
        p.x = s.m_kCenter; p.y = s.y; p.z = s.z;
        return p;
    };
    const auto offset = [](NiPoint3 p, float scale, const NiPoint3& axis) {
        p.x += scale * axis.x;
        p.y += scale * axis.y;
        p.z += scale * axis.z;
        return p;
    };
    const auto opposite = [](NiPoint3 p) {
        p.x = -p.x; p.y = -p.y; p.z = -p.z;
        return p;
    };

    const NiPoint3 relative = w - v;
    const NiPoint3 delta = center(b) - center(a);
    const float speedSq = relative.Dot(relative);
    const float distanceSq = delta.Dot(delta);
    const float sum = a.m_fRadius + b.m_fRadius;
    const float radiusSq = sum * sum;
    if (speedSq > 0.0f)
    {
        const float dot = delta.Dot(relative);
        if (dot <= 0.0f)
        {
            if (!(dot >= -duration * speedSq) &&
                !(duration * (speedSq * duration + 2.0f * dot) + distanceSq
                    <= radiusSq + static_cast<double>(1.0e-5f)))
                return false;
            const float gap = distanceSq - radiusSq;
            const float discriminant = dot * dot - speedSq * gap;
            if (!(discriminant >= 0.0f))
                return false;
            if (gap <= 0.0f)
            {
                *time = 0.0f;
                *contact = center(a);
                *contact += center(b);
                *contact *= 0.5f;
                if (normals)
                {
                    if (distanceSq > 1.1920928955078125e-7f)
                    {
                        *n0 = delta;
                        n0->Unitize();
                    }
                    else
                        *n0 = FnvBasis::UnitX();
                    *n1 = opposite(*n0);
                }
                return true;
            }

            *time = -(dot + static_cast<float>(sqrt(discriminant))) / speedSq;
            if (*time < 0.0f)
                *time = 0.0f;
            else if (*time > duration)
                *time = duration;
            const NiPoint3 separation = offset(delta, *time, relative);
            *contact = offset(offset(center(a), *time, v), a.m_fRadius / sum, separation);
            if (normals)
            {
                *n0 = separation;
                n0->Unitize();
                *n1 = opposite(*n0);
            }
            return true;
        }
    }
    if (!(distanceSq <= radiusSq))
        return false;
    // EABF62: stationary or separating. Both normals are written even
    // when not requested, and equal speeds choose the second surface.
    *time = 0.0f;
    if (w.Dot(w) > v.Dot(v))
    {
        *n0 = delta;
        n0->Unitize();
        *contact = offset(center(a), a.m_fRadius, *n0);
        *n1 = opposite(*n0);
    }
    else
    {
        *n1 = center(a) - center(b);
        n1->Unitize();
        *contact = offset(center(b), b.m_fRadius, *n1);
        *n0 = opposite(*n1);
    }
    return true;
}
}
