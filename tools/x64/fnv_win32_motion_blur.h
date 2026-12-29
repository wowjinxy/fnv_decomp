#pragma once
#include "ImageSpaceManager.h"
#include "ImageSpaceEffect.h"

using FnvEffectList = NiTPrimitiveArray<ImageSpaceEffect*>;
static_assert(offsetof(ImageSpaceManager, pEffectList) == 4 && sizeof(FnvEffectList) == 16);
static_assert(offsetof(FnvEffectList, m_pBase) == 4);
static_assert(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MOTION_BLUR == 12);

// Only the prefix touched by 005B9F80 and 00B8D31D. The neighboring
// object-blur value at +5C is independent. Never allocate a full effect here.
struct FnvMotionBlurPrefix : ImageSpaceEffect {
    float strength;
    void SetStrength(float value) {
        bParamsChanged = true;
        strength = value;
    }
};
static_assert(offsetof(ImageSpaceEffect, bParamsChanged) == 5);
static_assert(offsetof(FnvMotionBlurPrefix, strength) == 0x58);
