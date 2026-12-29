#pragma once
#include "ImageSpaceManager.h"
#include "ImageSpaceEffect.h"

// The menu effect belongs to the manager. Only inspect the existing object;
// its background texture is distinct from Main's owning render target.
struct FnvMenuBackgroundPrefix : ImageSpaceEffect {
    ImageSpaceTexture* texture;
    float blend;
    bool enabled;

    void SetEnabled(bool value);
    void SetBlend(float value);
};

static_assert(ImageSpaceManager__ImageSpaceEffectEnum_EFFECT_MENUBG == 15);
static_assert(offsetof(FnvMenuBackgroundPrefix, texture) == 0x58);
static_assert(offsetof(FnvMenuBackgroundPrefix, blend) == 0x5c);
static_assert(offsetof(FnvMenuBackgroundPrefix, enabled) == 0x60);
