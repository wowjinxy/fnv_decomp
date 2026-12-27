#pragma once

#include "NiLight.h"
#include <string.h>

// Verified local RGB/XYZ records pass the same three adjacent floats.
// A byte copy also handles unaligned records without type-punning.
template<class T>
inline NiColor FnvLightRGB(const T& value)
{
    static_assert(sizeof(T) == 12 && sizeof(NiColor) == 12);
    static_assert(__is_trivially_copyable(T) && __is_trivially_copyable(NiColor));
    NiColor result(0.0f, 0.0f, 0.0f);
    memcpy(&result, &value, sizeof(result));
    return result;
}
