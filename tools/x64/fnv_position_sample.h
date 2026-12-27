#pragma once
#include "NiAnimationKey.h"
#include "NiPoint3.h"

class PositionKeyInterpolator;

// PC 00A276A0 returns three floats through a hidden output pointer.
NiPoint3 __cdecl GetKeyPosAtTime(float, PositionKeyInterpolator*, NiAnimationKey::KeyType,
                                unsigned count, unsigned char stride);
