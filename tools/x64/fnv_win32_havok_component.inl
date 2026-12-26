#include "hkVector4.h"

inline hkSimdReal::hkSimdReal()
{}

// 00458700: lane zero copies the whole register (004A3C90).
// Only the other cases broadcast. Out-of-range indices select W.
hkSimdReal& hkVector4::hkVector4_getSimdAt(hkSimdReal& out, int index) const
{
    switch (index) {
    case 0: out.m_vValue = m_vComponents; break;
    case 1: out.m_vValue = _mm_shuffle_ps(m_vComponents, m_vComponents, 0x55); break;
    case 2: out.m_vValue = _mm_shuffle_ps(m_vComponents, m_vComponents, 0xaa); break;
    default: out.m_vValue = _mm_shuffle_ps(m_vComponents, m_vComponents, 0xff); break;
    }
    return out;
}

hkSimdReal hkVector4::getComponent(int index) const
{
    hkSimdReal result;
    hkVector4_getSimdAt(result, index);
    return result;
}
