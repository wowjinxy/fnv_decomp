#include "fnv_win32_footsteps.h"

namespace {
// 011A1888 and 011DD87C. Only the first ten names come from IMPF.
constexpr const char* defaultMaterials[13] = {
    "ConcSolid", "ConcBroken", "MetalSolid", "MetalHollow", "MetalSheet",
    "Wood", "Sand", "Dirt", "Grass", "Water", "ChainLink", "Tile", "Carpet"
};
const char* alternateMaterials[13]{};
}

// @fnv 0x008374b0
const char* __cdecl ImpactMixer_GetMaterialSoundName(int material)
{
    const auto* name = alternateMaterials[material];
    return name ? name : defaultMaterials[material];
}

// @fnv 0x008374e0
void __cdecl SetGlobalPointerAtOffset(int material, const char* name)
{
    alternateMaterials[material] = name;
}

// @fnv 0x00837500
void __cdecl ResetFootstepSounds()
{
    g_bFootstepsInit_011dd85c = 0;
    fnv_00839ab0::ImpactMixer_InitFootsteps();
}
