#pragma once
#include "fnv_win32_intersector.h"
#include "NiBoxBV.h"

namespace FnvCollision
{
struct BoxQuery : Intersector
{
    BoxQuery(const NiBoxBV&, const NiBoundingVolume&, float, float, float, int, float);
    const NiBoxBV* box;
    const NiBoundingVolume* other;
    float scale, axis[3];
};

struct BoxCapsuleQuery : BoxQuery
{
    BoxCapsuleQuery(const NiBoxBV&, const NiCapsuleBV&, float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
    void Finish(const NiPoint3&, const NiPoint3&) override;
};

struct BoxSphereQuery : BoxQuery
{
    BoxSphereQuery(const NiBoxBV&, const NiSphereBV&, float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
    void Finish(const NiPoint3&, const NiPoint3&) override;
};
static_assert(sizeof(BoxCapsuleQuery) == 0x50 && sizeof(BoxSphereQuery) == 0x50);
static_assert(offsetof(BoxQuery, box) == 0x38 && offsetof(BoxQuery, other) == 0x3c);
static_assert(offsetof(BoxQuery, scale) == 0x40 && offsetof(BoxQuery, axis) == 0x44);

NiPoint3 BoxFaceNormal(const NiBox&, int, int, int, NiPoint3);
}
