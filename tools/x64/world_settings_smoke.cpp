#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "LoadedAreaBound.h"
#include "BSFadeMultipliers.h"
#include "fnv_game_settings.h"
#include "fnv_setting_globals.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include "fnv_native_nirefobject.inl"

static unsigned released;
#if defined(_M_IX86)
#include "fnv_win32_loaded_bound.inl"
struct TestBound final : LoadedAreaBound
{
    TestBound() : LoadedAreaBound(20.0f, 600.0f, 1000.0f, 0.3f) {}
    ~TestBound() override { ++released; }
};
#else
// x64 still tests just the owning pointer, not the Win32 physics layout.
LoadedAreaBound::~LoadedAreaBound() { ++released; }
using TestBound = LoadedAreaBound;
#endif

static bool CheckBoundLifetime()
{
    const unsigned before = NiRefObject::ms_lObjectCount;
    {
        NiPointer<LoadedAreaBound> bound(nullptr);
        auto* first = new TestBound;
        bound = first;
        bound = first;
        if (static_cast<LoadedAreaBound*>(bound) != first || first->GetRefCount() != 1 || released)
            return false;
        bound = new TestBound;
        if (released != 1 || bound->GetRefCount() != 1)
            return false;
    }
    return released == 2 && NiRefObject::ms_lObjectCount == before;
}

#include "world_settings_bodies.inl"

static bool CheckHavokStartup()
{
    if (DAT_011afe5c != 3 || *g_011cc2e8.Int() != 1)
        return false;
    ApplyHavokSimulationSetting();
    if (DAT_011afe5c != 2)
        return false;
    const int modes[][2] = {{0, 1}, {4, 3}, {5, 2}, {1, 2}};
    for (const auto& mode : modes)
    {
        *g_011cc2e8.Int() = mode[0];
        ApplyHavokSimulationSetting();
        if (DAT_011afe5c != mode[1])
            return false;
    }
    char prefix[5] = "keep";
    CopyHavokSourcePrefix(prefix, sizeof(prefix), "D:\\Games");
    CopyHavokSourcePrefix(prefix, sizeof(prefix), "D:\\xxTES4");
    if (std::strcmp(prefix, "keep"))
        return false;
    CopyHavokSourcePrefix(prefix, sizeof(prefix), "D:\\xTES4");
    if (std::strcmp(prefix, "D:\\x"))
        return false;
    CopyHavokSourcePrefix(prefix, sizeof(prefix), "D:\\tes4\\Data");
    if (std::strcmp(prefix, "D:\\"))
        return false;
    CopyHavokSourcePrefix(prefix, sizeof(prefix), "TES4");
    return !prefix[0];
}

int main()
{
    if (DAT_011b0128 != 95.f || DAT_011b0150 != 10.f || bhkCharacterController_fMinHurtfulMass != 0.f ||
        BSFadeNode_GetFadeEnabled() != 1 || DAT_011ad7f8 != 0.1f)
        return 1;
    ApplyWorldDebrisSettings();
    ApplyControllerAndFadeSettings();
    if (DAT_012677bc != 2.f || DAT_012677c0 != 25.f || DAT_011b0150 != 625.f ||
        bhkCharacterController_fMinHurtfulMass != 10.f)
        return 2;

    auto* game = GameSettingCollection::Instance();
    auto set = [game](const char* name, float value) {
        Setting* setting = nullptr;
        if (!game->GetSetting(name, &setting) || !setting)
            return false;
        *setting->Float() = value;
        return true;
    };
    if (!set("fDebrisMaxVelocity", 33.f) || !set("fDebrisMinExtent", 1.5f) ||
        !set("fCharacterControllerMultipleStepSpeed", 7.f) || !set("fPhysicsDamage1Mass", 14.f))
        return 3;
    *g_011c3d4c.Float() = 102.f;
    *g_011c3d0c.Float() = 4.5f;
    *g_011c3ec0.Float() = 7.25f;
    *g_011c3d78.Float() = 6.75f;
    *g_011c3df4.Float() = 0.5f;
    *g_011c3c5c.Float() = 1.5f;
    *g_011c3d00.Float() = 0.8f;
    *g_011c3e18.Float() = 0.2f;
    *g_011c3d60.Float() = 2.5f;
    ApplyWorldDebrisSettings();
    ApplyControllerAndFadeSettings();
    if (DAT_012677bc != 1.5f || DAT_012677c0 != 33.f || DAT_011b0150 != 49.f ||
        DAT_011b0128 != 102.f || bhkCharacterController_fMinHurtfulMass != 14.f ||
        &FnvGame::Float721 != &g_011cfb38)
        return 4;
    if (DAT_011ad7e4 != 0.5f || DAT_011ad7e8 != 1.5f || DAT_011ad7ec != 0.8f ||
        DAT_011ad7f0 != 0.2f || DAT_011ad7f4 != 2.5f || DAT_011ad7f8 != 0.1f)
        return 5;
    const float expected[] = {6.75f, 6.75f, 4.5f, 7.25f, 6.75f, 6.75f, 0.f, -1.f, 6.75f, 1e-6f, 6.75f};
    static_assert(sizeof(expected) == sizeof(DAT_011ad7b8));
    for (int i = 0; i < _LODMultType::COUNT; ++i)
        if (BSFadeNode_GetFadeOutMultiplier(i) != expected[i])
            return 6;
    const auto enabled = BSFadeNode_GetFadeEnabled();
    BSFadeNode_SetFadeEnabled(0);
    if (BSFadeNode_GetFadeEnabled())
        return 7;
    BSFadeNode_SetFadeEnabled(enabled);
    BSFadeNode_SetLODFadeOutActorMult(1.5f);
    BSFadeNode_SetLODFadeOutItemMult(2.5f);
    BSFadeNode_SetLODFadeOutObjectMult(3.5f);
    if (BSFadeNode_GetFadeEnabled() != enabled || DAT_011ad7fc != 1.5f ||
        DAT_011ad800 != 2.5f || DAT_011ad804 != 3.5f)
        return 8;
    if (DAT_011c3c00 != 0)
        return 9;
    TrackWorldGridArea(7);
    TrackWorldGridArea(5);
    if (DAT_011c3c00 != 49)
        return 10;
    TrackWorldGridArea(9);
    if (DAT_011c3c00 != 81 || !CheckBoundLifetime())
        return 11;
    if (!CheckHavokStartup())
        return 12;
    std::puts("World settings: live GMSTs, controller, debris, 11 fade slots, switch, LOD, grid, ownership, Havok mode and path passed.");
    return 0;
}
