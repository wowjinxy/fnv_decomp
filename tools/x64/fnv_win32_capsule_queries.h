#pragma once
#include "fnv_win32_intersector.h"

namespace FnvCollision
{
struct CapsuleSphereQuery : Intersector
{
    CapsuleSphereQuery(const NiCapsuleBV&, const NiSphereBV&, float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
    void Finish(const NiPoint3&, const NiPoint3&) override;
    const NiCapsuleBV* first;
    const NiSphereBV* second;
    float scale, u;
};

struct CapsuleCapsuleQuery : Intersector
{
    CapsuleCapsuleQuery(const NiCapsuleBV&, const NiCapsuleBV&, float, float, float, int);
    float Evaluate(const NiPoint3&, const NiPoint3&, float) override;
    void Finish(const NiPoint3&, const NiPoint3&) override;
    const NiCapsuleBV *first, *second;
    float scale, u, v;
};
static_assert(sizeof(CapsuleSphereQuery) == 0x48 && offsetof(CapsuleSphereQuery, u) == 0x44);
static_assert(sizeof(CapsuleCapsuleQuery) == 0x4c && offsetof(CapsuleCapsuleQuery, v) == 0x48);
static_assert(offsetof(CapsuleSphereQuery, first) == 0x38 && offsetof(CapsuleCapsuleQuery, second) == 0x3c);
static_assert(offsetof(CapsuleSphereQuery, scale) == 0x40 && offsetof(CapsuleCapsuleQuery, scale) == 0x40);

void FinishCapsulePair(Intersector&, NiPoint3, NiPoint3, const NiPoint3&, const NiPoint3&, float);
}
