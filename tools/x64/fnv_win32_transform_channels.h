#pragma once
#include "NiBlendTransformInterpolator.h"
#include "NiQuatTransform.h"
#include <cfloat>
#include <cstddef>

namespace TransformChannels {
static_assert(sizeof(NiQuatTransform) == 0x20 && offsetof(NiQuatTransform, m_kRotate) == 12 &&
              offsetof(NiQuatTransform, qy) == 16 && offsetof(NiQuatTransform, m_fScale) == 28);

// The recovered field names predate the WXYZ correction. PC A40B30
// and A40C10 test +0x10 (X), not the first word of the rotation.
inline NiQuaternion Rotation(const NiQuatTransform& t)
{
    return NiQuaternion(t.m_kRotate, t.qy, t.qz, t.qw);
}
inline void Store(NiQuatTransform& t, const NiQuaternion& q)
{
    t.m_kRotate = q.m_fW;
    t.qy = q.m_fX;
    t.qz = q.m_fY;
    t.qw = q.m_fZ;
}
inline void Invalidate(NiQuatTransform& t)
{
    t.m_kTranslate = t.qy = t.m_fScale = -FLT_MAX;
}
}
