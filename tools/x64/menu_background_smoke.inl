#include "fnv_win32_menu_background.h"
#include "fnv_render_cleanup.h"
#include "menu_background_bodies.inl"

// Own only a token in this GPU-free test. Returning it must precede
// the setter calls and the unconditional active-flag clear.
namespace FnvStartup {
static BSRenderedTexture* held;
static unsigned returns;
static FnvMenuBackgroundPrefix* observed;
BSRenderedTexture* GetMainTarget(MainTarget slot)
{
    assert(slot == MainTarget::MenuBackground);
    return held;
}
void ReturnMainTarget(MainTarget slot)
{
    assert(GetMainTarget(slot) && DAT_011dea29);
    assert(observed->blend == 0.75f);
    ++returns;
    held = nullptr;
}
}

static void CheckMenuBackground()
{
    using namespace FnvStartup;
    DAT_011dea29 = true;
    assert(!DAT_011f91ac);
    ReleaseMenuBackgroundForDeviceReset();
    assert(!DAT_011dea29 && !returns);
    FnvMenuBackgroundPrefix left{}, effect{}, right{};
    ImageSpaceManager manager;
    auto& slots = *reinterpret_cast<FnvEffectList*>(manager.pEffectList);
    slots.SetSize(17);
    slots.SetAt(14, &left);
    slots.SetAt(15, &effect);
    slots.SetAt(16, &right);
    DAT_011f91ac = &manager;
    unsigned token;
    observed = &effect;
    effect.texture = reinterpret_cast<ImageSpaceTexture*>(&token);
    effect.bParamsChanged = false;
    for (bool enabled : {false, true}) {
        effect.blend = 0.75f;
        manager.SetMenuBGBlendEnabled(enabled);
        assert(effect.enabled == enabled);
        DAT_011dea29 = true;
        held = reinterpret_cast<BSRenderedTexture*>(&token);
        ReleaseMenuBackgroundForDeviceReset();
        assert(!held && !DAT_011dea29 && !effect.enabled);
        assert(effect.blend == (enabled ? 0.f : 0.75f));
        assert(!effect.bParamsChanged && effect.texture == reinterpret_cast<ImageSpaceTexture*>(&token));
        assert(!left.enabled && !right.enabled && !left.blend && !right.blend);
        ReleaseMenuBackgroundForDeviceReset();
    }
    assert(returns == 2);
    DAT_011f91ac = nullptr;
    observed = nullptr;
}
