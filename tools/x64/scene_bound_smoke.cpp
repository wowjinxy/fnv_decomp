#include <cassert>
#include <cmath>
#include <cstdio>
#include "fnv_scene_bounds.h"
#include <cstddef>

#include "fnv_property_ids.h"

// Property and node fixture. The Win32 menu test covers the actual list
// search and sparse node implementation; record the search order here.
struct NiProperty { enum { SHADE = 3 }; };
struct NiShadeProperty : NiProperty {
    unsigned char prefix[28];
    int iShaderPropertyType;
};
struct BSShaderProperty : NiProperty {
    unsigned char prefix[32];
    unsigned long ulFlags[2];
    bool GetFlag(unsigned);
};
#include "fnv_shader_flag.inl"
struct NiNode;
struct NiAVObject {
    NiNode* node = nullptr;
    NiProperty* property = nullptr;
    unsigned reads = 0;
    NiNode* IsSceneNode() { return node; }
    NiProperty** sequence = nullptr;
    NiProperty* GetProperty(unsigned type)
    {
        assert(type == 3);
        ++reads;
        if (!sequence)
            return property;
        assert(reads <= 4);
        return sequence[reads - 1];
    }
};
struct NiNode { NiAVObject* children[3]; };
namespace FnvSceneSlots {
unsigned Size(NiNode*) { return 3; }
NiAVObject* At(NiNode* node, unsigned i) { assert(i < 3); return node->children[i]; }
}
#include "scene_bound_bodies.inl"

static_assert(offsetof(FUN_0043d450_Owner, worldBound) == 0x20);
static_assert(offsetof(BC6D6B0Tracker, m_fHitDistance) == 0x5fc);
static_assert(offsetof(BC6D6B0AVObject, m_pkWorldBound) == 0x20);
static_assert(offsetof(BoundedObject, bound) == 0x20);
static_assert(offsetof(FUN_00bc2b30_cls, m_kPlaneArray) == 0x2c);
static_assert(sizeof(SpawnedPlane) == 16);

// Isolated input fixture. Only GetTarget (slot +10) is expected.
static SpawnedObject* fixtureTarget;
void SpawnedSource::v00() { assert(false); }
void SpawnedSource::v04() { assert(false); }
void SpawnedSource::v08() { assert(false); }
void SpawnedSource::v0c() { assert(false); }
SpawnedObject* SpawnedSource::GetTarget() { return fixtureTarget; }

static void CheckFadeCuller()
{
    FUN_00bc2b30_cls culler{};
    SpawnedObject target{};
    target.m_uiObjectFlags = 0x80000004u;
    SpawnedSource source;
    culler.BSFadeNodeCuller_Process_00bc2b30(&source);
    fixtureTarget = &target;
    // Fallback center (1,2,3), radius 2. Test each plane separately.
    for (auto& plane : culler.m_kPlaneArray) {
        plane = {2, 3, 4, 22};
        culler.BSFadeNodeCuller_Process_00bc2b30(&source);
        assert(target.m_uiObjectFlags == 0x80101004u);
        plane.m_fD = 21.75f;
        culler.BSFadeNodeCuller_Process_00bc2b30(&source);
        assert(target.m_uiObjectFlags == 0x80001004u && !target.worldBound);
    }
    NiBound local;
    local.m_kCenter = DAT_011f4288.m_kCenter;
    local.m_fRadius = 1.5f;
    target.worldBound = &local;
    culler.BSFadeNodeCuller_Process_00bc2b30(&source);
    assert(target.m_uiObjectFlags == 0x80101004u && target.worldBound == &local);
    local.m_kCenter.y = 3;
    culler.BSFadeNodeCuller_Process_00bc2b30(&source);
    assert(target.m_uiObjectFlags == 0x80001004u && target.worldBound == &local);
    fixtureTarget = nullptr;
}

static void CheckMenuShade()
{
    NiShadeProperty first{}, lower{}, upper{}, result{};
    NiProperty* answers[] = {nullptr, &lower, &upper, &result};
    NiAVObject obj{};
    obj.sequence = answers;
    assert(!FnvMenuShade(&obj) && obj.reads == 1);
    answers[0] = &first;
    lower.iShaderPropertyType = -1;
    obj.reads = 0;
    assert(!FnvMenuShade(&obj) && obj.reads == 2);
    lower.iShaderPropertyType = 7;
    obj.reads = 0;
    assert(!FnvMenuShade(&obj) && obj.reads == 2);
    lower.iShaderPropertyType = 8;
    upper.iShaderPropertyType = 13;
    obj.reads = 0;
    assert(!FnvMenuShade(&obj) && obj.reads == 3);
    upper.iShaderPropertyType = 12;
    obj.reads = 0;
    assert(FnvMenuShade(&obj) == &result && obj.reads == 4);
}

static void CheckEmittance()
{
    BSShaderProperty shader{};
    for (unsigned bit = 0; bit < 64; ++bit) {
        shader.ulFlags[bit / 32] = 1u << (bit % 32);
        for (unsigned test = 0; test < 64; ++test)
            assert(shader.GetFlag(test) == (bit == test));
        shader.ulFlags[bit / 32] = 0;
    }
    NiAVObject match{nullptr, &shader}, later{};
    NiNode children{{nullptr, &match, &later}};
    NiAVObject root{&children};
    assert(!FindEmittanceProperty(nullptr));
    shader.ulFlags[1] = 1u << 29;
    assert(!FindEmittanceProperty(&root));
    assert(match.reads == 1 && later.reads == 1);
    shader.ulFlags[0] = 1u << 29;
    assert(FindEmittanceProperty(&root));
    assert(match.reads == 2 && later.reads == 1);
    root.property = &shader;
    assert(FindEmittanceProperty(&root));
    assert(match.reads == 2 && root.reads == 3);
}

int main()
{
    assert(NiMaterialProperty_GetType() == 2u);
    assert(NiShadeProperty_GetType() == NiProperty::SHADE);
    assert(NiStencilProperty_GetType() == 4);
    assert(NiZBufferProperty_GetType() == 11);
    CheckEmittance();
    CheckMenuShade();
    auto& fallback = DAT_011f4288;
    fallback.m_kCenter.x = 1;
    fallback.m_kCenter.y = 2;
    fallback.m_kCenter.z = 3;
    fallback.m_fRadius = 2;
    CheckFadeCuller();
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
