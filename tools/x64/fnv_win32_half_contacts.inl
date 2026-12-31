#include "NiCapsuleBV.h"
#include "NiSphereBV.h"

namespace FnvCollision
{
namespace
{
NiPoint3 contactNormal(const NiPlane& plane)
{
    return NiPoint3(plane.m_kNormal, plane.y, plane.z);
}

void storeHalfNormals(const NiPoint3& normal, bool requested, void* first, void* second)
{
    if (requested) {
        *static_cast<NiPoint3*>(second) = normal;
        *static_cast<NiPoint3*>(first) = -normal;
    }
}
}

// E9DA30. Use the stored segment, which need not have been recomputed
// from the center and axis. Only the two-cap overlap uses the center.
bool __cdecl FindHalfCapsule(float duration, void* half, void* v, void* body, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    const auto& plane = static_cast<NiHalfSpaceBV*>(half)->m_kHalfSpacePlane;
    const auto& capsule = *static_cast<NiCapsuleBV*>(body);
    const auto& seg = capsule.m_kCapsule.segment;
    const float radius = capsule.m_kCapsule.radius;
    const NiPoint3 normal = contactNormal(plane);
    const NiPoint3 end = seg.origin + seg.direction;
    const float d0 = normal * seg.origin - plane.m_fConstant;
    const float d1 = normal * end - plane.m_fConstant;
    auto& hit = *static_cast<NiPoint3*>(point);

    if ((d0 < 0 && d1 > 0) || (d0 > 0 && d1 < 0)) {
        *time = 0;
        hit = seg.origin + seg.direction * (d0 / (d0 - d1));
    } else if (d0 >= -radius || d1 >= -radius) {
        *time = 0;
        const NiPoint3& center = d0 >= -radius
            ? (d1 >= -radius ? capsule.m_kCenter : seg.origin) : end;
        NiSphereBV sphere;
        sphere.m_kSphere = {center.x, center.y, center.z, radius};
        return FindHalfSphere(duration, half, v, &sphere, w, time, point, normals, n0, n1);
    } else {
        const auto& velocity = *static_cast<NiPoint3*>(w);
        const float rate = normal * (velocity - *static_cast<NiPoint3*>(v));
        if (rate <= 0)
            return false;
        const float reach = -(rate * duration + radius);
        if (!(d0 >= reach || d1 >= reach))
            return false;
        // E9DD91 uses a widened float tolerance. In a tie the time
        // comes from endpoint 1, but the point uses the segment midpoint.
        constexpr double tolerance = 1.0e-6f;
        const bool first = d1 + tolerance < d0;
        const bool second = d0 + tolerance < d1;
        *time = -(radius + (first ? d0 : d1)) / rate;
        const NiPoint3 base = first ? seg.origin : second ? end : seg.origin + seg.direction * 0.5f;
        hit = base + velocity * *time + normal * radius;
    }
    storeHalfNormals(normal, normals, n0, n1);
    return true;
}

// E9E2C0: intersect the first vertex already in the half-space, otherwise
// select the nearest approaching vertex, retaining the first on equal distance.
bool __cdecl FindHalfTriangle(float duration, void* half, void* v,
    void* a, void* b, void* c, void* w, float* time, void* point,
    bool normals, void* n0, void* n1)
{
    const auto& plane = static_cast<NiHalfSpaceBV*>(half)->m_kHalfSpacePlane;
    const NiPoint3 normal = contactNormal(plane);
    const NiPoint3* vertices[] = {static_cast<NiPoint3*>(a), static_cast<NiPoint3*>(b),
                                  static_cast<NiPoint3*>(c)};
    auto& hit = *static_cast<NiPoint3*>(point);
    float d[3];
    for (int i = 0; i < 3; ++i) {
        d[i] = normal * *vertices[i] - plane.m_fConstant;
        if (d[i] >= 0) {
            *time = 0;
            hit = *vertices[i];
            storeHalfNormals(normal, normals, n0, n1);
            return true;
        }
    }
    const auto& velocity = *static_cast<NiPoint3*>(w);
    const float rate = (velocity - *static_cast<NiPoint3*>(v)) * normal;
    if (rate <= 0)
        return false;
    const float reach = -duration * rate;
    if (!(reach <= d[0] || reach <= d[1] || reach <= d[2]))
        return false;
    const int near01 = d[0] >= d[1] ? 0 : 1;
    const int best = d[near01] >= d[2] ? near01 : 2;
    *time = -d[best] / rate;
    // E9E58E, E9E5BD, E9E5E1 pass the original duration, not *time.
    hit = *vertices[best] + velocity * duration;
    storeHalfNormals(normal, normals, n0, n1);
    return true;
}
}
