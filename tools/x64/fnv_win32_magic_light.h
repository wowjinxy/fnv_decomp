#pragma once
#include <stddef.h>
#include "NiPointer.h"

class NiRefObject;
class NiPointLight;
class ShadowSceneNode;
class TESObjectLIGH;

// 0050DE20 takes a pointer to the pair, copies the light and borrows time.
struct FnvLightUpdate
{
    NiPointer<NiRefObject> point;
    float time;
};

// MagicLight in the PC spell path. Both links own a Gamebryo reference;
// the light form itself is borrowed. The first word is not a vtable.
class MagicEffectCollection
{
public:
    NiPointer<NiRefObject> owner;
    TESObjectLIGH* form;
    FnvLightUpdate state;
    float elapsed;
    float duration;
    bool fadeIn;

    void MagicLight_Fade(bool rising, float seconds);
    void MagicLight_Update(float delta);
    bool IsActive() const;
    ~MagicEffectCollection();
    void* MagicLight_ScalarDtor(unsigned int flags);
};

static_assert(sizeof(FnvLightUpdate) == 8 && offsetof(FnvLightUpdate, time) == 4, "light state");
static_assert(sizeof(MagicEffectCollection) == 0x1c &&
              offsetof(MagicEffectCollection, form) == 4 &&
              offsetof(MagicEffectCollection, state) == 8 &&
              offsetof(MagicEffectCollection, elapsed) == 0x10 &&
              offsetof(MagicEffectCollection, duration) == 0x14 &&
              offsetof(MagicEffectCollection, fadeIn) == 0x18, "MagicLight");
void FnvRemoveMagicLight(ShadowSceneNode*, NiPointLight*);
