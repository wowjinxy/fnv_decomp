#pragma once
#include "fnv_key_equal.h"
class ColorAnimationKey;
struct NiStream;
class NiColorA;

NiColorA __cdecl NiColorKey_GenInterp(float, const char*, unsigned, unsigned, unsigned*, unsigned char);
void __cdecl InterpolateLinearColor(float, const char*, const char*, void*);
void __cdecl SelectPayloadByThreshold(float, const char*, const char*, void*);
bool __cdecl InsertLinearColor(float, void**, unsigned*);
bool __cdecl InsertStepColor(float, void**, unsigned*);

void* __cdecl AllocateLinearColors(unsigned);
void* __cdecl AllocateStepColors(unsigned);
ColorAnimationKey* __cdecl ReadLinearColors(NiStream&, unsigned);
ColorAnimationKey* __cdecl ReadStepColors(NiStream&, unsigned);
void __cdecl WriteColors(NiStream&, ColorAnimationKey*, unsigned);
