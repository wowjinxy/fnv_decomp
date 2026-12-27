#include "fnv_animation_keys.h"
#include "fnv_position_curve.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <limits>

FnvKeys::Registry FnvKeys::registry{};
#include "position_slots.inl"

template<class Key>
void TestSlot(unsigned slot, Key* keys, A27760Point3& b, A27760Point3& c, A27760Point3& d)
{
    using namespace FnvKeys;
    using Curve = PositionCurve<Key>*;
    using Measure = float (__cdecl*)(const Key*, unsigned);
    auto value = reinterpret_cast<Curve>(registry.functions[Interpolate][slot]);
    auto first = reinterpret_cast<Curve>(registry.functions[Derivative1][slot]);
    auto second = reinterpret_cast<Curve>(registry.functions[Derivative2][slot]);
    auto maximum = reinterpret_cast<Measure>(registry.functions[Curvature][slot]);
    // Segment zero is stationary. Test the second segment at the actual
    // stride; give the unused next key a deliberately unrelated position.
    keys[1].base.m_kValue = {2, 4, 6};
    keys[2].base.m_kValue = {50, 60, 70};
    b = {4, -2, 0};
    c = {8, 4, 2};
    d = {-8, 8, 16};
    struct { unsigned left; A27760Point3 v; unsigned right; } result{123, {}, 456};
    value(0.5f, keys + 1, keys + 2, &result.v);
    assert((result.v == A27760Point3{5, 5, 8.5f}));
    first(0.5f, keys + 1, keys + 2, &result.v);
    assert((result.v == A27760Point3{6, 8, 14}));
    second(0.5f, keys + 1, keys + 2, &result.v);
    assert((result.v == A27760Point3{-8, 32, 52}));
    value(1, keys + 1, nullptr, &result.v);
    assert((result.v == A27760Point3{6, 14, 24}));
    assert(result.left == 123 && result.right == 456);
    assert(maximum(keys, 1) == 0 && maximum(keys, 2) == 0);
    // d1 = (1, 20t - 7, 0); curvature reaches 20 only at sample 7.
    b = {1, -7, 0};
    c = {0, 10, 0};
    d = {};
    assert(maximum(keys, 3) == 20);
    b.y = -20;
    assert(maximum(keys, 3) == 20); // end included
    b.y = 0;
    assert(maximum(keys, 3) == 20); // beginning included
    b.y = -7.5f;
    assert(fabsf(maximum(keys, 3) - 16.0f) < 0.0001f); // peak between samples
    b.y = std::numeric_limits<float>::quiet_NaN();
    assert(maximum(keys, 3) == 0);
}

int main()
{
    RegisterPositionCurves();
    BezierPositionKey bez[3]{};
    TCBPositionKey tcb[3]{};
    TestSlot(8, bez, bez[1].second, bez[1].derived[0], bez[1].derived[1]);
    TestSlot(9, tcb, tcb[1].vectors[1], tcb[1].vectors[2], tcb[1].vectors[3]);
    puts("Win32 positions: eight callbacks, two strides, derivatives and 21-point curvature passed");
}
