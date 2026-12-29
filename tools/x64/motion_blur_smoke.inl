#include "fnv_win32_motion_blur.h"
#include "motion_blur_bodies.inl"

// Isolate the 16-byte native effect list from device and renderer setup.
// These constructor fixtures are not part of the game link.
NiColorA::NiColorA(float red, float green, float blue, float alpha)
    : r(red), g(green), b(blue), a(alpha) {}
ImageSpaceManager::ImageSpaceManager() { ::new (pEffectList) FnvEffectList(14); }
ImageSpaceManager::~ImageSpaceManager() { reinterpret_cast<FnvEffectList*>(pEffectList)->~FnvEffectList(); }

struct BlurProbe : FnvMotionBlurPrefix {
    float neighbor = 98.f;
};
static_assert(offsetof(BlurProbe, neighbor) == 0x5c);

static void CheckMotionBlur()
{
    BlurProbe left, motion, right;
    for (auto* effect : {&left, &motion, &right}) {
        effect->strength = 43.f;
        effect->bParamsChanged = false;
        effect->bIsActive = false;
    }
    ImageSpaceManager manager;
    auto& slots = *reinterpret_cast<FnvEffectList*>(manager.pEffectList);
    slots.SetAt(11, &left);
    slots.SetAt(12, &motion);
    slots.SetAt(13, &right);
    assert(!ImageSpaceManager::BSShaderManager_GetImageSpaceManager());
    DAT_011f91ac = &manager;
    assert(ImageSpaceManager::BSShaderManager_GetImageSpaceManager() == &manager);
    for (float value : {-.5f, 0.f, 2.25f, 2.25f}) {
        motion.bParamsChanged = false;
        ApplyStartupMotionBlur(value);
        assert(motion.bParamsChanged && !motion.bIsActive && motion.strength == value);
        motion.bParamsChanged = false;
        manager.SetMotionBlurConst(value);
        assert(motion.bParamsChanged && !motion.bIsActive && motion.strength == value);
        assert(motion.neighbor == 98.f && !left.bParamsChanged && !right.bParamsChanged);
        assert(left.strength == 43.f && right.strength == 43.f);
    }
    DAT_011f91ac = nullptr;
}
