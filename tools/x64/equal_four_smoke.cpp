#include <cassert>
#include <limits>
#include <cstdio>
#include "fnv_equal_four.h"
#include "fnv_invalid_rotation.h"
#include "NiSphere.h"

// The menu tests exercise the real NiNode comparison. Here its verdict
// is controlled to isolate both subclass branches.
static bool parent;
struct NiObject {};
struct NiNode : NiObject {
    unsigned char bytes[0xac];
    bool IsEqual(NiObject*) { return parent; }
};
struct NiBSPNode : NiNode { NiSphere m_pSphere; };
struct NiQuaternionInterpolator {
    unsigned char bytes[12];
    NiQuaternion m_kQuaternionValue;
    struct { void* m_pObject; } m_spQuaternionData;
};
#include "four_bodies.inl"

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

    UHelper a{}, b{};
    A2BDE0BezRotKey r{}, s{};
    assert(NiBezRotKey_Equal(&a, &b) && BezRotKeyEqual(r, s));
    b.key.time = 1;
    assert(!NiBezRotKey_Equal(&a, &b));
    b.key.time = -0.0f;
    for (int i = 0; i < 4; ++i) {
        b.key.quaternion[i] = 1;
        assert(!NiBezRotKey_Equal(&a, &b) && !Object_ForwardCall_00a2d680(&a, &b));
        b.key.quaternion[i] = -0.0f;
        b.intermediate[i] = nan;
        assert(!NiBezRotKey_Equal(&b, &b) && Object_ForwardCall_00a2d680(&a, &b));
        b.intermediate[i] = 0;
        s.m_kInQuat[i] = 1;
        assert(!BezRotKeyEqual(r, s));
        s.m_kInQuat[i] = 0;
        s.m_kOutQuat[i] = 1;
        assert(!BezRotKeyEqual(r, s));
        s.m_kOutQuat[i] = 0;
    }
    s.m_fValueZ = 4;
    assert(!BezRotKeyEqual(r, s));
    assert(NiBezRotKey_Equal(&a, &b));

    NiBSPNode left{}, right{};
    FUN_00bc2d20_cls u{}, v{};
    assert(!IsEqualWithBound(&left, nullptr, &right) && !u.BSOrderedNode_IsEqual(&v));
    parent = true;
    assert(IsEqualWithBound(&left, nullptr, &right));
    right.m_pSphere.m_fRadius = 1;
    assert(!IsEqualWithBound(&left, nullptr, &right));
    v.m_ac[3] = 2;
    assert(u.BSOrderedNode_IsEqual(&v));
    v.m_bc = 1;
    assert(!u.BSOrderedNode_IsEqual(&v));
    u.m_bc = 1;
    assert(!u.BSOrderedNode_IsEqual(&v));
    u.m_ac[3] = 2;
    assert(u.BSOrderedNode_IsEqual(&v));
    puts("Win32 rotation keys, invalid pose, model plane and optional ordered bound passed");
}
