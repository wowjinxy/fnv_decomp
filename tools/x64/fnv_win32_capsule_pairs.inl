#include "fnv_win32_collision_distances.h"
#include "fnv_win32_collision_pairs.h"
#include "fnv_win32_capsule_queries.h"
#include "NiSphereBV.h"

namespace FnvCollision
{
// E9F620 and E9F760 use relative velocity for the branch, not the
// displacement. The sweep can still be zero when duration is zero.
static NiPoint3 RelativeVelocity(const void* first, const void* second)
{
    const auto& v = *static_cast<const NiPoint3*>(first);
    const auto& w = *static_cast<const NiPoint3*>(second);
    return w - v;
}

static bool Moving(const NiPoint3& v)
{
    return v.x != NiPoint3::ZERO.x || v.y != NiPoint3::ZERO.y || v.z != NiPoint3::ZERO.z;
}

bool __cdecl CapsuleSphere(float duration, void* first, void* v, void* second, void* w)
{
    const auto& cap = static_cast<const NiCapsuleBV*>(first)->m_kCapsule;
    const auto& ball = static_cast<const NiSphereBV*>(second)->m_kSphere;
    NiPoint3 center;
    center.x = ball.m_kCenter;
    center.y = ball.y;
    center.z = ball.z;
    NiPoint3 delta = RelativeVelocity(v, w);
    float d2, s, t;
    if (Moving(delta))
    {
        delta *= duration;
        d2 = SegmentSegment({center, delta}, cap.segment, s, t);
    }
    else
        d2 = PointSegment(center, cap.segment, s);

    const float sum = cap.radius + ball.m_fRadius;
    return d2 <= sum * sum;
}

bool __cdecl CapsuleCapsule(float duration, void* first, void* v, void* second, void* w)
{
    const auto& a = static_cast<const NiCapsuleBV*>(first)->m_kCapsule;
    const auto& b = static_cast<const NiCapsuleBV*>(second)->m_kCapsule;
    NiPoint3 delta = RelativeVelocity(v, w);
    float d2, s, t, u;
    if (Moving(delta))
    {
        delta *= duration;
        const Parallelogram swept{b.segment.origin, b.segment.direction, delta};
        d2 = SegmentParallelogram(a.segment, swept, s, t, u);
    }
    else
        d2 = SegmentSegment(a.segment, b.segment, s, t);

    const float sum = a.radius + b.radius;
    return d2 <= sum * sum;
}

template<class Query, class Other>
static bool CapsuleContact(float duration, void* first, void* v, const Other& second, void* w,
                           float* time, void* point, bool normals, void* n0, void* n1)
{
    Query query(*static_cast<const NiCapsuleBV*>(first), second, duration, 0.001f, 0.0001f, 32);
    query.Find(*static_cast<const NiPoint3*>(v), *static_cast<const NiPoint3*>(w));
    *time = query.time;
    if (query.state != Intersector::Overlap && query.state != Intersector::Contact)
        return false;
    *static_cast<NiPoint3*>(point) = query.point;
    if (normals)
    {
        *static_cast<NiPoint3*>(n0) = query.normal;
        *static_cast<NiPoint3*>(n1) = -query.normal;
    }
    return true;
}

// E9F400 and E9F510
bool __cdecl FindCapsuleSphere(float t, void* a, void* v, void* b, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    return CapsuleContact<CapsuleSphereQuery>(t, a, v, *static_cast<const NiSphereBV*>(b),
                                              w, time, point, normals, n0, n1);
}

bool __cdecl FindCapsuleCapsule(float t, void* a, void* v, void* b, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    return CapsuleContact<CapsuleCapsuleQuery>(t, a, v, *static_cast<const NiCapsuleBV*>(b),
                                               w, time, point, normals, n0, n1);
}
}
