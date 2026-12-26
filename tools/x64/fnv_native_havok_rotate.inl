#include "hkRotation.h"
#include "hkMatrix3.h"
#include <cstring>

// PC 00C7F700. Only the input XYZ are broadcast, but all four output
// lanes are written. Read everything before modifying an aliased input.
static __forceinline __m128 MultiplyColumns(__m128 c0, __m128 c1, __m128 c2, __m128 d)
{
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x55), c1);
    const __m128 x = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x00), c0);
    const __m128 z = _mm_mul_ps(_mm_shuffle_ps(d, d, 0xaa), c2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

void hkVector4::hkVector4_setRotatedDir(const hkRotation& rotation, const hkVector4& direction)
{
    m_vComponents = MultiplyColumns(rotation.m_kColumn0.v, rotation.m_kColumn1.v,
                                    rotation.m_kColumn2.v, direction.v);
}

void hkVector4::hkVector4_setRotatedDir(const hkRotation* rotation, const hkVector4* direction)
{
    hkVector4_setRotatedDir(*rotation, *direction);
}

// 00C7F750. Solver packets carry two consecutive 48-byte matrices, not
// hkRotation objects. Copy their representations without type punning.
void hkVector4::hkVector4_setMul3(const void* matrix, const hkVector4* vector)
{
    __m128 columns[3];
    std::memcpy(columns, matrix, sizeof columns);
    m_vComponents = MultiplyColumns(columns[0], columns[1], columns[2], vector->v);
}

void hkVector4::hkVector4_setMul3(const hkMatrix3& matrix, const hkVector4& vector)
{
    m_vComponents = MultiplyColumns(matrix.m_kColumn0.v, matrix.m_kColumn1.v,
                                    matrix.m_kColumn2.v, vector.v);
}
