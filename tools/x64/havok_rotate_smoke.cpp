// Build with cl /EHsc /std:c++17 /Iinclude tools/x64/havok_rotate_smoke.cpp
#include <cassert>
#include "fnv_native_havok_rotate.inl"

inline hkRotation::hkRotation() {}

static void check(const hkVector4& result)
{
    assert(result.x == 24 && result.y == 28 && result.z == 32 && result.w == 36);
}

int main()
{
    hkRotation r;
    r.m_kColumn0.v = _mm_setr_ps(1, 2, 3, 4);
    r.m_kColumn1.v = _mm_setr_ps(5, 6, 7, 8);
    r.m_kColumn2.v = _mm_setr_ps(9, 10, 11, 12);
    hkVector4 input, output;
    input.v = _mm_setr_ps(2, -1, 3, 100);
    output.hkVector4_setRotatedDir(r, input);
    check(output);
    input.v = _mm_setr_ps(2, -1, 3, -10);
    input.hkVector4_setRotatedDir(&r, &input);
    check(input);
    // Adding Z before the two large values cancel loses the final unit.
    r.m_kColumn0.v = _mm_set1_ps(1e20f);
    r.m_kColumn1.v = _mm_set1_ps(-1e20f);
    r.m_kColumn2.v = _mm_set1_ps(1);
    input.v = _mm_set1_ps(1);
    input.hkVector4_setRotatedDir(r, input);
    assert(_mm_movemask_ps(_mm_cmpeq_ps(input.v, _mm_set1_ps(1))) == 15);
}
