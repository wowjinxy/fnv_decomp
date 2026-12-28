#pragma once
#include <stddef.h>

// 00B04D40: two borrowed XYZ triples, no writes or retained pointers.
// Keep the mapped __thiscall ABI. Adapt the staging types by value so
// unrelated classes never alias one another (or a guide's extra fields).
struct V3cdd0
{
    float x, y, z;
    float CVec3_Distance(const V3cdd0* cVec);
};
static_assert(sizeof(V3cdd0) == 12 && offsetof(V3cdd0, z) == 8);

template<class A, class B>
static float TreePointDistance(const A& from, const B& to)
{
    static_assert(offsetof(A, x) == 0 && offsetof(A, y) == 4 && offsetof(A, z) == 8);
    static_assert(offsetof(B, x) == 0 && offsetof(B, y) == 4 && offsetof(B, z) == 8);
    V3cdd0 a{from.x, from.y, from.z};
    const V3cdd0 b{to.x, to.y, to.z};
    return a.CVec3_Distance(&b);
}
