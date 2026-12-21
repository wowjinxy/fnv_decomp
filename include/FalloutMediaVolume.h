#pragma once

#include "FnvPower.h"

namespace FalloutMediaVolume
{
    // The double comparison at 01032980 is the widened float at 010141CC.
    constexpr float Minimum = 0.0001f;
}

float __cdecl ComputeAttenuatedVolume(int mediaType, float attenuation);
float __cdecl log_0082ffd0(float value);
