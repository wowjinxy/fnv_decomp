#include "fnv_animation_keys.h"
#include "fnv_position_curve.h"
#include "fnv_position_sample.h"
#include "fnv_native_allocator.h"
#include "niposkey_decls.h"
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

template<class Key>
void TestInsert(unsigned mode)
{
    using Insert = bool (__cdecl*)(float, Key*&, unsigned&);
    auto insert = reinterpret_cast<Insert>(FnvKeys::registry.functions[FnvKeys::Insert][6 + mode]);
    unsigned count = 0;
    Key* keys = nullptr;
    auto header = [&] { return reinterpret_cast<unsigned*>(keys) - 1; };
    auto point = [&](unsigned i) -> A27760Data& {
        if constexpr (sizeof(Key) == 16)
            return keys[i];
        else
            return keys[i].base;
    };
    auto add = [&](float time) {
        auto* old = keys;
        const auto n = count;
        assert(insert(time, keys, count));
        assert(keys && keys != old && count == n + 1 && *header() == count);
        assert(FnvMemory::Size(header()) >= 4 + count * sizeof(Key));
    };
    auto sample = [&](float time) {
        return GetKeyPosAtTime(time, reinterpret_cast<PositionKeyInterpolator*>(keys),
                               static_cast<NiAnimationKey::KeyType>(mode), count, sizeof(Key));
    };
    add(0);
    assert(point(0).m_kValue == A27760Point3{});
    point(0).m_kValue = {2, -2, 4};
    add(4);
    assert(point(1).m_kValue == point(0).m_kValue);
    point(1).m_kValue = {10, 6, -4};
    if constexpr (sizeof(Key) > 16) {
        if constexpr (sizeof(Key) == 64) {
            keys[0].second = {4, -4, -8};
            keys[1].first = {12, 4, 8};
        }
        using Fill = void (__cdecl*)(Key*, unsigned, unsigned char);
        auto fill = reinterpret_cast<Fill>(FnvKeys::registry.functions[FnvKeys::Fill][6 + mode]);
        fill(keys, count, sizeof(Key));
    }

    const auto before = sample(1);
    const auto first = sample(0.5f);
    const auto second = sample(2.5f);
    add(1);
    assert(point(0).time == 0 && point(1).time == 1 && point(2).time == 4);
    assert((point(1).m_kValue == A27760Point3{before.x, before.y, before.z}));
    assert((point(2).m_kValue == A27760Point3{10, 6, -4}));
    if constexpr (sizeof(Key) == 64) {
        const auto near = [](NiPoint3 a, NiPoint3 b) {
            return fabsf(a.x - b.x) < 1e-5f && fabsf(a.y - b.y) < 1e-5f && fabsf(a.z - b.z) < 1e-5f;
        };
        assert(near(sample(0.5f), first) && near(sample(2.5f), second));
    }
    if constexpr (sizeof(Key) == 76) {
        assert(keys[1].tension == 0 && keys[1].continuity == 0 && keys[1].bias == 0);
        assert(keys[1].vectors[0].x == 2 && keys[1].vectors[1].x == 6);
    }
    auto* stable = keys;
    unsigned char snapshot[3 * sizeof(Key)];
    memcpy(snapshot, keys, sizeof(snapshot));
    assert(!insert(1, keys, count) && keys == stable && count == 3 && *header() == 3);
    assert(!memcmp(snapshot, keys, sizeof(snapshot)));
    add(-1);
    assert(point(0).time == -1 && point(0).m_kValue == point(1).m_kValue);
    assert(point(3).time == 4);
    g_memoryManager.Deallocate(header());
}

void TestPositionSampling()
{
    using K = NiAnimationKey;
    PositionKeyInterpolator keys[4]{};
    for (unsigned i = 0; i < 4; ++i) {
        keys[i].m_fTime = 2.0f * i + 1;
        auto& p = keys[i].m_kPositionValue;
        p.x = 4.0f * i;
        p.y = -p.x;
        p.z = 5;
    }
    static_assert(sizeof(keys[0]) == 16);
    auto get = [&](float t, K::KeyType mode, unsigned count = 4) {
        return GetKeyPosAtTime(t, count ? keys : nullptr, mode, count, sizeof(keys[0]));
    };
    const auto empty = get(1, K::LINKEY, 0);
    assert(empty.x == 0 && empty.y == 0 && empty.z == 0);
    assert(get(1, K::LINKEY, 1).z == 5);
    assert(get(-1, K::LINKEY).x == 0 && get(8, K::LINKEY).x == 12);
    assert(get(4, K::LINKEY).y == -6 && get(4, K::STEPKEY).x == 4);
    assert(get(5, K::STEPKEY).x == 8 && get(7, K::STEPKEY).x == 12);
    unsigned last = 0;
    auto sample = [&](float t) {
        return PositionKeyInterpolator::InterpolatePosition(t, keys, K::LINKEY, 4, last, sizeof(keys[0]));
    };
    assert(sample(6).x == 10 && last == 2);
    assert(sample(-std::numeric_limits<float>::max()).x == 0 && last == 2);
    assert(sample(2).x == 2 && last == 0);
    assert(sample(5).x == 8 && last == 1);

    BezierPositionKey bez[3]{};
    TCBPositionKey tcb[3]{};
    for (unsigned i = 0; i < 3; ++i)
        bez[i].base = tcb[i].base = {2.0f * i, {4.0f * i, 0, 0}};
    bez[1].second.x = 2;
    bez[1].derived[0].x = 4;
    bez[1].derived[1].x = 8;
    NiTCBPosKey_FillDerivedVals(tcb, 3, sizeof(tcb[0]));
    assert(GetKeyPosAtTime(3, reinterpret_cast<PositionKeyInterpolator*>(bez),
                           K::BEZKEY, 3, sizeof(bez[0])).x == 7);
    assert(GetKeyPosAtTime(3, reinterpret_cast<PositionKeyInterpolator*>(tcb),
                           K::TCBKEY, 3, sizeof(tcb[0])).x == 6);
}

void TestKeySearch()
{
    unsigned index = 99;
    assert(NiAnimationKey::FindKeyIndex(0, nullptr, 0, index, 16) && index == 0);
    const unsigned char strides[] = {8, 16, 20, 28, 36, 64, 76};
    const float times[] = {-3, 0, 0, 4};
    for (auto stride : strides) {
        alignas(float) unsigned char data[4 * 76];
        memset(data, 0xff, sizeof(data));
        for (unsigned i = 0; i < 4; ++i)
            memcpy(data + i * stride, times + i, sizeof(float));
        auto check = [&](float t, unsigned expected, bool insert) {
            index = 99;
            assert(NiAnimationKey::FindKeyIndex(t, reinterpret_cast<NiAnimationKey*>(data),
                                                4, index, stride) == insert);
            assert(index == expected);
        };
        check(-4, 0, true);
        check(-3, 0, false);
        check(-0.0f, 1, false);
        check(2, 3, true);
        check(4, 3, false);
        check(5, 4, true);
        check(std::numeric_limits<float>::quiet_NaN(), 0, false);
        memset(data + stride, 0xff, sizeof(float));
        check(2, 1, false);
    }
}

void TestSimplePositions()
{
    using namespace FnvKeys;
    const A27760Data keys[] = {{3, {2, 4, -6}}, {8, {6, -4, 2}}};
    struct { unsigned left; A27760Point3 v; unsigned right; } result{123, {}, 456};
    auto sample = [&](Operation op, unsigned slot, float t) {
        auto f = reinterpret_cast<PositionCurve<A27760Data>*>(registry.functions[op][slot]);
        result.v = {41, 42, 43};
        f(t, keys, keys + 1, &result.v);
        assert(result.left == 123 && result.right == 456);
        return result.v;
    };
    unsigned slots[] = {6, 7, 11};
    for (unsigned slot : slots) {
        auto maximum = reinterpret_cast<float (__cdecl*)()>(registry.functions[Curvature][slot]);
        assert(maximum() == 0);
        assert(sample(Derivative2, slot, 1) == A27760Point3{});
    }
    assert(sample(Interpolate, 6, 1) == A27760Point3{});
    assert(sample(Derivative1, 6, 0) == A27760Point3{});
    assert((sample(Interpolate, 7, 0.25f) == A27760Point3{3, 2, -4}));
    assert((sample(Interpolate, 7, 2) == A27760Point3{10, -12, 10}));
    assert((sample(Derivative1, 7, 0) == A27760Point3{4, -8, 8}));
    assert((sample(Derivative1, 11, 0) == A27760Point3{-4, 8, -8}));
    assert(sample(Interpolate, 11, nextafterf(1, 0)) == keys[0].m_kValue);
    assert(sample(Interpolate, 11, 1) == keys[1].m_kValue);
    assert(sample(Interpolate, 11, std::numeric_limits<float>::quiet_NaN()) == keys[1].m_kValue);
}

void TestTCBFill()
{
    auto fill = reinterpret_cast<decltype(&NiTCBPosKey_FillDerivedVals)>(
        FnvKeys::registry.functions[FnvKeys::Fill][9]);
    TCBPositionKey keys[3]{};
    keys[0].vectors[0].x = 123;
    fill(keys, 1, sizeof(keys[0]));
    assert(keys[0].vectors[0].x == 123);
    keys[1].base = {1, {2, -4, 8}};
    keys[2].base = {4, {10, -4, 8}};
    fill(keys, 2, sizeof(keys[0]));
    A27760Point3 result{};
    NiTCBPosKey_Interpolate(0.5f, keys, keys + 1, &result);
    assert((result == A27760Point3{1, -2, 4}));
    assert(keys[0].vectors[0] == keys[1].base.m_kValue);
    assert(keys[1].vectors[1] == keys[1].base.m_kValue);

    keys[2].vectors[2] = {90, 91, 92};
    keys[2].vectors[3] = {93, 94, 95};
    fill(keys, 3, sizeof(keys[0]));
    assert(keys[1].vectors[0].x == 2.5f && keys[1].vectors[1].x == 7.5f);
    assert(keys[2].vectors[0].x == 8 && keys[2].vectors[1].x == 8);
    keys[1].tension = keys[1].continuity = keys[1].bias = 0.5f;
    fill(keys, 3, sizeof(keys[0]));
    assert(keys[1].vectors[0].x == 0.9375f && keys[1].vectors[1].x == 2.4375f);
    for (unsigned i = 0; i < 2; ++i) {
        NiTCBPosKey_Interpolate(1, keys + i, keys + i + 1, &result);
        assert(result == keys[i + 1].base.m_kValue);
        ComputeInterpolatedPosition(0, keys + i, keys + i + 1, &result);
        assert(result == keys[i].vectors[1]);
        ComputeInterpolatedPosition(1, keys + i, keys + i + 1, &result);
        assert(result == keys[i + 1].vectors[0]);
    }
    assert((keys[2].vectors[2] == A27760Point3{90, 91, 92}));
    assert((keys[2].vectors[3] == A27760Point3{93, 94, 95}));
}

int main()
{
    RegisterPositionCurves();
    TestInsert<A27760Data>(NiAnimationKey::LINKEY);
    TestInsert<A27760Data>(NiAnimationKey::STEPKEY);
    TestInsert<BezierPositionKey>(NiAnimationKey::BEZKEY);
    TestInsert<TCBPositionKey>(NiAnimationKey::TCBKEY);
    TestPositionSampling();
    TestKeySearch();
    TestSimplePositions();
    TestTCBFill();
    BezierPositionKey bez[3]{};
    TCBPositionKey tcb[3]{};
    TestSlot(8, bez, bez[1].second, bez[1].derived[0], bez[1].derived[1]);
    TestSlot(9, tcb, tcb[1].vectors[1], tcb[1].vectors[2], tcb[1].vectors[3]);
    puts("Win32 keys: search, position sampling, four allocator-backed insertions and curvature passed");
}
