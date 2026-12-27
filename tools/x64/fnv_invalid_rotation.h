#pragma once
#include "NiQuaternion.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

static_assert(sizeof(NiQuaternion) == 16 && offsetof(NiQuaternion, m_fW) == 0 &&
              offsetof(NiQuaternion, m_fX) == 4 && offsetof(NiQuaternion, m_fY) == 8 &&
              offsetof(NiQuaternion, m_fZ) == 12);
// 00FB5530 initializes 011F4208 via 00A6DB50 with four copies of
// 01015F5C (FF7FFFFF). One object, including the NiPathInterpolator read.
extern NiQuaternion DAT_011f4208;

namespace FnvKeys {
inline int InvalidRotationWord(const float& component)
{
    int word;
    memcpy(&word, &component, sizeof(word));
    return word;
}
}
