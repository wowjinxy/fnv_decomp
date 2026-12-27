#include <cassert>
#include <cmath>
#include <cstdio>
#include "fnv_scene_bounds.h"
#include "scene_bound_bodies.inl"

static_assert(offsetof(FUN_0043d450_Owner, worldBound) == 0x20);
static_assert(offsetof(BC6D6B0Tracker, m_fHitDistance) == 0x5fc);
static_assert(offsetof(BC6D6B0AVObject, m_pkWorldBound) == 0x20);
static_assert(offsetof(BoundedObject, bound) == 0x20);

int main()
{
    auto& fallback = DAT_011f4288;
    fallback.m_kCenter.x = 1;
    fallback.m_kCenter.y = 2;
    fallback.m_kCenter.z = 3;
    fallback.m_fRadius = 2;
    FUN_0043d450_Owner owner{};
    assert(owner.NiAVObject_GetWorldBound() == &fallback);
    NiBound local;
    owner.worldBound = &local;
    assert(owner.NiAVObject_GetWorldBound() == &local);

    BC6D6B0Tracker tracker{};
    BC6D6B0AVObject object{};
    BC6D6B0Point3 point{4, 6, 3};
    tracker.UpdateDistance(point, &object);
    assert(tracker.m_fHitDistance == 3);
    tracker.UpdateDistance(point, nullptr);
    assert(tracker.m_fHitDistance == 3);
    BC6D6B0Bound own{{4, 6, 3}, 1};
    object.m_pkWorldBound = &own;
    tracker.UpdateDistance(point, &object);
    assert(tracker.m_fHitDistance == 0);

    BoundedObject ray{};
    const LocalVector3 start(4.f, 2.f, 3.f), away(1.f, 0.f, 0.f), toward(-1.f, 0.f, 0.f);
    assert(!RayIntersectsBound(&ray, start, away));
    assert(RayIntersectsBound(&ray, start, toward));
    fallback.m_fRadius = 4;
    assert(RayIntersectsBound(&ray, start, away));
    SphereBound separate{LocalVector3(10.f, 2.f, 3.f), 1};
    ray.bound = &separate;
    assert(!RayIntersectsBound(&ray, start, toward));
    assert(fallback.m_fRadius == 4 && separate.radius == 1 && own.m_fBoundRadius == 1);
    std::puts("Win32: shared sphere identity, mutable fallback, distance and ray checks passed.");
}
