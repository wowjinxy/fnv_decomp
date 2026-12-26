#include "hkRotation.h"

// PC 00C7F700. Only the input XYZ are broadcast, but all four output
// lanes are written. Read everything before modifying an aliased input.
void hkVector4::hkVector4_setRotatedDir(const hkRotation& rotation, const hkVector4& direction)
{
    const __m128 d = direction.m_vComponents;
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x55), rotation.m_kColumn1.m_vComponents);
    const __m128 x = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x00), rotation.m_kColumn0.m_vComponents);
    const __m128 z = _mm_mul_ps(_mm_shuffle_ps(d, d, 0xaa), rotation.m_kColumn2.m_vComponents);
    m_vComponents = _mm_add_ps(_mm_add_ps(y, x), z);
}

void hkVector4::hkVector4_setRotatedDir(const hkRotation* rotation, const hkVector4* direction)
{
    hkVector4_setRotatedDir(*rotation, *direction);
}
