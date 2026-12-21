#pragma once

#include "MEDIATYPE.h"

struct BGSMusicType;

// pdb: class FalloutAudioMedia, size 0x1, 0 members
class FalloutAudioMedia
{
  public:
    static void BeginMediaUpdate();
    static void EndMediaUpdate();
    static void FadeOutMedia(int, MEDIATYPE);
    static void PlayMedia(BGSMusicType*);
    static void PlayMedia(MEDIATYPE, const char*, unsigned int, bool, bool, float, unsigned int);
    static unsigned char IsRadioPlaying();
    static bool IsMediaPlaying(MEDIATYPE, bool);
    static void Startup();
    static void Update();
};

// 008325A0 stores the byte verbatim. 00830AD0 returns a normalized result.
extern unsigned char DAT_011dd313;
void __cdecl FalloutAudioMedia_MediaPause();
void __cdecl ResetThreadFlags();
void __cdecl FalloutAudioMedia_MediaSetRadio(unsigned char value);
bool __cdecl FalloutAudioMedia_MediaIsPlaying(unsigned long type, bool includeFading);
unsigned int __cdecl FalloutAudioMedia_MediaGetDuration(unsigned long type);
unsigned int __cdecl FalloutAudioMedia_MediaGetSubDuration(MEDIATYPE type);
unsigned int __cdecl FalloutAudioMedia_MediaGetPosition(MEDIATYPE type);
