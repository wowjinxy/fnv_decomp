#pragma once

class TESSound;
class BGSAcousticSpace;
class NiPoint3;
class BGSLoadGameBuffer;

// Shared by the callback publisher and the two resolvers.
bool __cdecl GetSoundPathAndFlags(unsigned int, char*, unsigned int*, TESSound**);

class FalloutAudio
{
  public:
    static void UpdateRegionSounds();
    static bool ResolveSoundName(const char*, char*, unsigned int*, void**);
    static void ClearAcousticSpace(BGSAcousticSpace*);
    static bool SoundDistanceTest(TESSound*, NiPoint3, float);
    static void LoadGame(BGSLoadGameBuffer*);
    static void SetAcousticSpace(BGSAcousticSpace*);
    static void ImpactMixer_InitFootsteps();
    static void InitializeSlots();
};
