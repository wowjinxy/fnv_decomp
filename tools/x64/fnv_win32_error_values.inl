#pragma once
#include "NiTransform.h"
#include <cstdlib>

namespace FnvErrorValues {
static_assert(RAND_MAX == 32767); // PC ECADB8, shared CRT sequence

// E90590: the divisor at 0109ED88 is negative. Round the quotient
// to float, multiply by 127 in the FPU and truncate towards zero.
inline unsigned Color()
{
    const auto channel = []() -> unsigned {
        const float value = static_cast<float>(std::rand() / -32767.0);
        return 128 - static_cast<int>(value * 127.0);
    };
    const unsigned red = channel();
    const unsigned green = channel();
    const unsigned blue = channel();
    return 0xff000000u | (red << 16) | (green << 8) | blue;
}

// E90760: operate on the shader's local copy. The x87 stores round
// the range and each signed sample, but not the product before adding.
inline void Jitter(NiTransform& copy, float radius)
{
    const float range = radius * 0.1f;
    const auto offset = [range](float& coordinate) {
        const float sample = static_cast<float>((2.0 * std::rand()) / 32767.0 - 1.0);
        coordinate = static_cast<float>(static_cast<double>(sample) * range + coordinate);
    };
    offset(copy.m_Translate.x);
    offset(copy.m_Translate.y);
    offset(copy.m_Translate.z);
}
} // namespace FnvErrorValues
