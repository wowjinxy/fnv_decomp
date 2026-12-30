#pragma once

class TESSound;

// 011DD650: rows are materials; columns 8 and 9 are land and jump.
// 011DD670 is the first Land slot, not the base of a separate array.
extern TESSound* g_footstepSounds[13][10];
extern unsigned char g_bFootstepsInit_011dd85c;

const char* __cdecl ImpactMixer_GetMaterialSoundName(int material);
void __cdecl SetGlobalPointerAtOffset(int material, const char* name);
void __cdecl ResetFootstepSounds();

namespace fnv_00839ab0 {
void __cdecl ImpactMixer_InitFootsteps();
}
