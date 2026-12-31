#pragma once
#include "fnv_win32_collision_distances.h"
#include "NiSphereBV.h"
#include "NiCapsuleBV.h"
#include <float.h>

namespace FnvCollision
{
// 010F1A84: Test forwards both velocities to the third slot (Find).
struct Intersector
{
    Intersector(float duration, float step, float threshold, int iterations);
    virtual ~Intersector() = default;
    void operator delete(void*) noexcept;
    virtual void Test(const NiPoint3& v, const NiPoint3& w) { Find(v, w); }
    virtual void Find(const NiPoint3&, const NiPoint3&);
    virtual float Evaluate(const NiPoint3&, const NiPoint3&, float) = 0;
    virtual void Finish(const NiPoint3&, const NiPoint3&) = 0;

    enum State : int { Initial, Miss, Contact, Overlap };
    float duration, step, invStep, threshold;
    int iterations;
    State state;
    float time;
    NiPoint3 point, normal;
};
static_assert(sizeof(Intersector) == 0x38 && offsetof(Intersector, state) == 0x18);
static_assert(offsetof(Intersector, time) == 0x1c && offsetof(Intersector, point) == 0x20
              && offsetof(Intersector, normal) == 0x2c);

// EB3750 and EB5E30 borrow their volume and copy the triangle.
// Both tables use EB5CE0; only the distance evaluation differs.
struct TriangleIntersector : Intersector
{
    TriangleIntersector(const NiBoundingVolume&, const NiPoint3&, const NiPoint3&,
                         const NiPoint3&, float, float, float, int, float radius);
    void Finish(const NiPoint3&, const NiPoint3&) override;
    const NiBoundingVolume* volume;
    Triangle triangle;
    float invRadiusSquared, u, v;
};

struct SphereTriangle : TriangleIntersector
{
    SphereTriangle(const NiSphereBV&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
                   float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
};

struct CapsuleTriangle : TriangleIntersector
{
    CapsuleTriangle(const NiCapsuleBV&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
                    float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
};
static_assert(sizeof(SphereTriangle) == 0x6c && sizeof(CapsuleTriangle) == 0x6c);
static_assert(offsetof(TriangleIntersector, volume) == 0x38 && offsetof(TriangleIntersector, triangle) == 0x3c);
static_assert(offsetof(TriangleIntersector, invRadiusSquared) == 0x60
              && offsetof(TriangleIntersector, u) == 0x64 && offsetof(TriangleIntersector, v) == 0x68);
}
