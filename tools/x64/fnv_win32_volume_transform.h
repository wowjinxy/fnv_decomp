#pragma once
#include "NiTransform.h"

namespace FnvCollision {
static_assert(sizeof(NiTransform) == 0x34 && offsetof(NiTransform, m_Translate) == 0x24);
static_assert(offsetof(NiTransform, m_fScale) == 0x30);

// E9F2C0 and EA08C0 rotate the axes but only scale and translate the center.
inline NiPoint3 Rotate(const NiTransform& world, const NiPoint3& p)
{
    NiPoint3 out;
    for (int i = 0; i < 3; ++i) {
        const auto& row = world.m_Rotate.m_pEntry[i];
        out.components[i] = row[0] * p.x + row[1] * p.y + row[2] * p.z;
    }
    return out;
}

inline NiPoint3 WorldCenter(const NiTransform& world, const NiPoint3& p)
{
    auto out = Rotate(world, p);
    out *= world.m_fScale;
    out += world.m_Translate;
    return out;
}
}
