// Build with cl /EHsc /std:c++17 /Iinclude tools/x64/havok_rotate_smoke.cpp
#include <cassert>
#include "fnv_native_havok_rotate.inl"
#ifdef _M_IX86
#include "fnv_win32_inverse.inl"
inline hkTransform::hkTransform() {}
#endif

inline hkRotation::hkRotation() {}
inline hkMatrix3::hkMatrix3() {}

#ifdef FNV_TEST_INVERSE_HINGE
#include <cmath>
struct alignas(16) hkpHingeConstraintData {
    unsigned char m_atoms[0xa0];
    void SetLocalTransforms(const hkTransform&, const hkTransform&, const hkVector4&, const hkVector4&);
};
#include "hinge_body.inl"
#include "solver_body.inl"
#include "plane_body.inl"
namespace ray {
using LocalM128 = __m128;
#include "ray_body.inl"
}
static void checkPlaneAndRay() {
    using namespace fnv_00d847c0;
    hkTransform t;
    t.m_kColumn0 = _mm_setr_ps(0,1,0,0);
    t.m_kColumn1 = _mm_setr_ps(-1,0,0,0);
    t.m_kColumn2 = _mm_setr_ps(0,0,1,0);
    t.m_vTranslation = _mm_setr_ps(3,5,7,0);
    hkVector4 point;
    point.v = ray::point(t, _mm_setr_ps(3,-4,2,0));
    assert(point.x == 7 && point.y == 8 && point.z == 9);
    Trans_d847c0 a{}, b{};
    std::memcpy(&b, &t, sizeof(b));
    a.m_rotation.col0(0) = a.m_rotation.col1(1) = a.m_rotation.col2(2) = 1;
    Vec_d849a0 pivot{}, normal{};
    std::memcpy(&pivot, &point, 16);
    normal(0) = 1;
    for (int n = 0; n < 3; ++n) {
        PointToPlane_d847c0 frame{};
        frame.m_a2 = static_cast<unsigned char>(n);
        frame.SetFromTransforms(a, b, pivot, normal);
        assert(frame.m_50(0) == 7 && frame.m_50(1) == 8 && frame.m_50(2) == 9);
        assert(frame.m_90(0) == 3 && frame.m_90(1) == -4 && frame.m_90(2) == 2);
        assert(frame.m_60.getColumn(n)(1) == -1 && frame.m_a2 == n);
    }
    point.hkVector4_setTransformedInversePos(t, point);
    assert(point.x == 3 && point.y == -4 && point.z == 2);
}
static void checkSolver() {
    using namespace fnv_00d6c080;
    Obj4 a{}, b{};
    a.m_scratch1.v = b.m_scratch2.v = _mm_setr_ps(1,0,0,0);
    a.m_scratch2.v = b.m_scratch3.v = _mm_setr_ps(0,1,0,0);
    a.m_scratch3.v = b.m_scratch1.v = _mm_setr_ps(0,0,1,0);
    a.m_vAngularVelocity.v = _mm_setr_ps(0,0,2,11);
    b.m_vAngularVelocity.v = _mm_setr_ps(0,3,0,12);
    a.m_vCenterOfMass.v = _mm_setr_ps(1,1,1,0);
    b.m_vCenterOfMass.v = _mm_setr_ps(4,0,0,0);
    F4 first{4,2,0,17}, second{2,1,1,12}, out{};
    Object_UpdateFields_00d6c080(&a, &second, &first, &b, 4, 2, &out);
    // (2,1,-1) + 0.5 * ((0,2,0) x (0,0,3) - (1,0,0) x (0,0,2)).
    assert(out.x == 5 && out.y == 2 && out.z == -1 && out.w == 5);
}
static void checkHinge() {
    hkpHingeConstraintData fixture;
    std::memset(&fixture, 0xed, sizeof(fixture));
    hkTransform a, b;
    a.m_kColumn0 = _mm_setr_ps(1,0,0,0);
    a.m_kColumn1 = _mm_setr_ps(0,1,0,0);
    a.m_kColumn2 = _mm_setr_ps(0,0,1,0);
    a.m_vTranslation = _mm_setr_ps(1,2,3,0);
    b.m_kColumn0 = a.m_kColumn1;
    b.m_kColumn1 = _mm_setr_ps(-1,0,0,0);
    b.m_kColumn2 = a.m_kColumn2;
    b.m_vTranslation = _mm_setr_ps(3,5,7,0);
    hkVector4 pivot, axis;
    pivot.v = _mm_setr_ps(7,8,9,10);
    axis.v = _mm_setr_ps(0,0,1,0);
    fixture.SetLocalTransforms(a,b,pivot,axis);
    const float expected[8][3] = {
        {0,0,1},{0,1,0},{-1,0,0},{6,6,6},
        {0,0,1},{1,0,0},{0,1,0},{3,-4,2}
    };
    float slots[8][4];
    std::memcpy(slots, fixture.m_atoms+16, sizeof(slots));
    for (int i=0; i<8; ++i)
        for (int j=0; j<3; ++j)
            assert(std::fabs(slots[i][j]-expected[i][j]) < 1e-6f);
    for (int i=0; i<16; ++i)
        assert(fixture.m_atoms[i] == 0xed && fixture.m_atoms[0x90+i] == 0xed);
}
#endif

static void check(const hkVector4& result)
{
    assert(result.x == 24 && result.y == 28 && result.z == 32 && result.w == 36);
}

int main()
{
#ifdef FNV_TEST_INVERSE_HINGE
    checkHinge();
    checkSolver();
    checkPlaneAndRay();
#endif
    hkRotation r;
    r.m_kColumn0.v = _mm_setr_ps(1, 2, 3, 4);
    r.m_kColumn1.v = _mm_setr_ps(5, 6, 7, 8);
    r.m_kColumn2.v = _mm_setr_ps(9, 10, 11, 12);
    hkVector4 input, output;
    input.v = _mm_setr_ps(2, -1, 3, 100);
#ifdef _M_IX86
    // Deliberately asymmetric columns. W is c2.y*x + c2.w*y + c2.w*z.
    const auto inverseCheck = [](const hkVector4& v) {
        assert(v.x == 9 && v.y == 25 && v.z == 41 && v.w == 44);
    };
    hkVector4 d;
    d.v = input.v;
    d.hkVector4_setRotatedInverseDir(r, d);
    inverseCheck(d);
    hkTransform t;
    t.m_kColumn0 = r.m_kColumn0.v;
    t.m_kColumn1 = r.m_kColumn1.v;
    t.m_kColumn2 = r.m_kColumn2.v;
    t.m_vTranslation = _mm_setr_ps(7,11,13,17);
    hkVector4 point;
    point.v = _mm_setr_ps(9,10,16,-100);
    d.hkVector4_setTransformedInversePos(t, point);
    inverseCheck(d);
    point.hkVector4_setTransformedInversePos(&t, &point);
    inverseCheck(point);
    float raw[5] = {9,10,16,0,42};
    FnvHavok::inversePosition(raw, &t, raw);
    assert(raw[0] == 9 && raw[1] == 25 && raw[2] == 41 && raw[3] == 44 && raw[4] == 42);
    assert(t.m_vTranslation.m128_f32[3] == 17);
#endif
    output.hkVector4_setRotatedDir(r, input);
    check(output);
    input.v = _mm_setr_ps(2, -1, 3, -10);
    input.hkVector4_setRotatedDir(&r, &input);
    check(input);
    hkMatrix3 matrix;
    matrix.m_kColumn0.v = r.m_kColumn0.v;
    matrix.m_kColumn1.v = r.m_kColumn1.v;
    matrix.m_kColumn2.v = r.m_kColumn2.v;
    input.v = _mm_setr_ps(2, -1, 3, 99);
    input.hkVector4_setMul3(matrix, input);
    check(input);
    alignas(16) unsigned char packet[96] = {};
    static_assert(sizeof(matrix) == 48);
    std::memcpy(packet + 48, &matrix, sizeof matrix);
    input.v = _mm_setr_ps(2, -1, 3, -99);
    output.hkVector4_setMul3(packet, &input);
    assert(_mm_movemask_ps(_mm_cmpeq_ps(output.v, _mm_setzero_ps())) == 15);
    output.hkVector4_setMul3(packet + 48, &input);
    check(output);
    // Adding Z before the two large values cancel loses the final unit.
    r.m_kColumn0.v = _mm_set1_ps(1e20f);
    r.m_kColumn1.v = _mm_set1_ps(-1e20f);
    r.m_kColumn2.v = _mm_set1_ps(1);
    input.v = _mm_set1_ps(1);
    input.hkVector4_setRotatedDir(r, input);
    assert(_mm_movemask_ps(_mm_cmpeq_ps(input.v, _mm_set1_ps(1))) == 15);
}
