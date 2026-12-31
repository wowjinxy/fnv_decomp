#include <cassert>
#include <limits>
#include <initializer_list>
#include <cstdio>
#include "fnv_equal_four.h"
#include "fnv_invalid_rotation.h"
#include "fnv_key_equal.h"
#include "fnv_animation_keys.h"
#include "NiSphere.h"

// The menu tests exercise the real NiNode comparison. Here its verdict
// is controlled to isolate both subclass branches.
static bool parent;
struct NiObject {};
struct NiNode : NiObject {
    unsigned char bytes[0xac];
    bool IsEqual(NiObject*) const { return parent; }
};
struct NiBSPNode : NiNode {
    struct { float x, y, z, m_fConstant; } m_kModelPlane;
    bool IsEqual(NiObject*) const;
};
struct BSOrderedNode : NiNode {
    NiSphere bound;
    bool staticBound;
    bool IsEqual(NiObject*) const;
};
struct NiQuaternionInterpolator {
    unsigned char bytes[12];
    NiQuaternion m_kQuaternionValue;
    struct { void* m_pObject; } m_spQuaternionData;
};
#include "four_bodies.inl"
FnvKeys::Registry FnvKeys::registry{};

int main()
{
    const float nan = std::numeric_limits<float>::quiet_NaN();
    NiQuaternionInterpolator pose{{}, {-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX}, {}};
    assert(!IsQuaternionPose(&pose, nullptr, 0));
    pose.m_kQuaternionValue.m_fZ = 0;
    assert(IsQuaternionPose(&pose, nullptr, 0));
    pose.m_spQuaternionData.m_pObject = &pose;
    assert(!IsQuaternionPose(&pose, nullptr, 0));
    assert(static_cast<unsigned>(FnvKeys::InvalidRotationWord(DAT_011f4208.m_fX)) == 0xff7fffff);

    FnvRotationIO::Bezier a{}, b{};
    FnvRotationIO::TCB r{}, s{};
    RegisterComparisons();
    auto* slots = FnvKeys::registry.functions[FnvKeys::Equal];
    RegisterPositionComparisons();
    auto bez = reinterpret_cast<decltype(&EqualBezierPosition)>(slots[8]);
    auto tcb = reinterpret_cast<decltype(&EqualTCBPosition)>(slots[9]);
    BezierPositionKey ba{}, bb{};
    bb.derived[0].x = nan;
    bb.derived[1].z = 9;
    assert(bez(&ba, &bb));
    bb.second.z = nan;
    assert(!bez(&bb, &bb));
    bb.second.z = 0;
    bb.first.y = 1;
    assert(!bez(&ba, &bb));
    TCBPositionKey ta{}, tb{};
    assert(tcb(&ta, &tb));
    for (auto& vector : tb.vectors) {
        vector.z = 1;
        assert(!tcb(&ta, &tb));
        vector.z = 0;
    }
    tb.bias = 1;
    assert(!tcb(&ta, &tb));
    tb.bias = 0;
    tb.base.time = nan;
    assert(!tcb(&tb, &tb));
    puts("Win32 Bezier and TCB position callbacks passed");
    assert(slots[13] == slots[17] && slots[19] == slots[23]);
    assert(reinterpret_cast<decltype(&NiBezRotKey_Equal)>(slots[14])(&a, &b));
    b.intermediate[3] = 1;
    assert(!reinterpret_cast<decltype(&NiBezRotKey_Equal)>(slots[14])(&a, &b));
    FnvRotationIO::Linear linear{}, step{};
    auto compareLinear = reinterpret_cast<decltype(&Object_ForwardCall_00a2d680)>(slots[13]);
    assert(compareLinear(&linear, &step));
    step.rotation[3] = 1;
    assert(!compareLinear(&linear, &step));
    b.intermediate[3] = 0;
    assert(reinterpret_cast<decltype(&Object_ProcessAndReturnValue_00a28a80)>(slots[12])(&a.base, &b.base));
    assert(reinterpret_cast<decltype(&BezRotKeyEqual)>(slots[15])(r, s));
    ColorKeyA299 c{}, d{};
    for (int slot : {18, 19, 23}) {
        auto compare = reinterpret_cast<decltype(&CompareHelpers)>(slots[slot]);
        assert(compare(&c, &d));
        d.rgba[3] = nan;
        assert(!compare(&d, &d));
        d = {};
        d.time = 2;
        assert(!compare(&c, &d));
        d = {};
    }
    BoolKeyA291 p{-0.f, 1}, q{0, 1};
    auto boolean = reinterpret_cast<decltype(&NiBoolKey_Equal)>(slots[35]);
    assert(boolean(&p, &q));
    q.b = 2;
    assert(!boolean(&p, &q));
    q = {nan, 1};
    assert(!boolean(&q, &q));
    A27760Data pos{}, other{};
    assert(Object_AreDataEqual_Thunk(&pos, &other));
    other.m_kValue.z = 1;
    assert(!Object_AreDataEqual_Thunk(&pos, &other));
    other = {};
    other.time = 1;
    assert(!AreDataEqual(&pos, &other));
    TimedAnimationKey f{}, g{};
    assert(fnv_00a2d1d0::Runtime_AreRecordsEqual_Thunk(&f.key, &g.key));
    g._0c = 1;
    assert(!NiBezFloatKey_Equal(f, g) && AreRecordsEqual(&f.key, &g.key));
    g._0c = 0;
    g.key.m_04 = nan;
    assert(!NiBezFloatKey_Equal(g, g));
    A2C550Key t{}, u2{};
    assert(Runtime_AreRecordsAndFloatFieldsEqual(t, u2));
    u2.m_fData7 = 1;
    assert(!Runtime_AreRecordsAndFloatFieldsEqual(t, u2));
    puts("Win32 nine key registrations and float, position, color and Boolean comparisons passed");
    assert(NiBezRotKey_Equal(&a, &b) && BezRotKeyEqual(r, s));
    b.base.time = 1;
    assert(!NiBezRotKey_Equal(&a, &b));
    b.base.time = -0.0f;
    for (int i = 0; i < 4; ++i) {
        b.base.rotation[i] = 1;
        assert(!NiBezRotKey_Equal(&a, &b) && !Object_ForwardCall_00a2d680(&a.base, &b.base));
        b.base.rotation[i] = -0.0f;
        b.intermediate[i] = nan;
        assert(!NiBezRotKey_Equal(&b, &b) && Object_ForwardCall_00a2d680(&a.base, &b.base));
        b.intermediate[i] = 0;
        s.controls[0][i] = 1;
        assert(!BezRotKeyEqual(r, s));
        s.controls[0][i] = 0;
        s.controls[1][i] = 1;
        assert(!BezRotKeyEqual(r, s));
        s.controls[1][i] = 0;
    }
    s.bias = 4;
    assert(!BezRotKeyEqual(r, s));
    assert(NiBezRotKey_Equal(&a, &b));

    NiBSPNode left{}, right{};
    BSOrderedNode u{}, v{};
    assert(!left.IsEqual(&right) && !u.IsEqual(&v));
    parent = true;
    assert(left.IsEqual(&right));
    right.m_kModelPlane.m_fConstant = 1;
    assert(!left.IsEqual(&right));
    v.bound.m_fRadius = 2;
    assert(u.IsEqual(&v));
    v.staticBound = true;
    assert(!u.IsEqual(&v));
    u.staticBound = true;
    assert(!u.IsEqual(&v));
    u.bound.m_fRadius = 2;
    assert(u.IsEqual(&v));
    puts("Win32 rotation keys, invalid pose, model plane and optional ordered bound passed");
}
