#pragma once
#include "fnv_key_equal.h"
class ColorAnimationKey;
struct NiStream;

void* __cdecl AllocateLinearColors(unsigned);
void* __cdecl AllocateStepColors(unsigned);
ColorAnimationKey* __cdecl ReadLinearColors(NiStream&, unsigned);
ColorAnimationKey* __cdecl ReadStepColors(NiStream&, unsigned);
void __cdecl WriteColors(NiStream&, ColorAnimationKey*, unsigned);
