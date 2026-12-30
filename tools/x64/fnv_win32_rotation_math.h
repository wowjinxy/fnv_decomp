#pragma once
#include "NiQuaternion.h"

NiQuaternion __cdecl NiQuaternion_Log(const NiQuaternion&);
NiQuaternion __cdecl NiQuaternion_Exp(const NiQuaternion&);
NiQuaternion __cdecl NiQuaternion_Intermediate(const NiQuaternion&, const NiQuaternion&, const NiQuaternion&);

namespace FnvRotation {
// 00A2BCF0: no normalization here. The reference-frame path needs the
// raw product; both composition paths subsequently call 00A38560.
inline NiQuaternion HamiltonProduct(const NiQuaternion& a, const NiQuaternion& b)
{
    const float w = a.m_fW, x = a.m_fX, y = a.m_fY, z = a.m_fZ;
    return NiQuaternion(
        w*b.m_fW - x*b.m_fX - y*b.m_fY - z*b.m_fZ,
        w*b.m_fX + x*b.m_fW + y*b.m_fZ - z*b.m_fY,
        w*b.m_fY + y*b.m_fW + z*b.m_fX - x*b.m_fZ,
        w*b.m_fZ + z*b.m_fW + x*b.m_fY - y*b.m_fX);
}

inline NiQuaternion Conjugate(const NiQuaternion& value)
{
    return NiQuaternion(value.m_fW, -value.m_fX, -value.m_fY, -value.m_fZ);
}

// 00A43C44: apply the sampled delta after the current object rotation.
inline NiQuaternion Accumulate(const NiMatrix3& local, const NiQuaternion& sample, const NiQuaternion& previous)
{
    const auto delta = HamiltonProduct(sample, Conjugate(previous));
    NiQuaternion orientation(1.f, 0.f, 0.f, 0.f);
    orientation.FromRotationMatrix(local);
    auto result = HamiltonProduct(orientation, delta);
    result.MakeUnitLength();
    return result;
}
}
