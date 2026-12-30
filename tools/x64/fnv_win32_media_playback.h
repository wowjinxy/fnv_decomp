#pragma once
#include "MEDIATYPE.h"

class BGSMusicType;

// PC media state is shared between both slots, the menu and radio.
class FalloutAudioMedia
{
public:
    static void EndMediaUpdate();
    static void FadeOutMedia(int, MEDIATYPE);
    static void PlayMedia(BGSMusicType*);
    static void PlayMedia(MEDIATYPE, const char*, unsigned int, bool, bool, float, unsigned int);
    static char IsRadioPlaying();
    static void Startup();
    static void Update();
};

bool __cdecl FalloutAudioMedia_MediaIsPlaying(unsigned long type, bool includeFading);
unsigned int __cdecl FalloutAudioMedia_MediaGetDuration(unsigned long type);
void __cdecl FalloutAudioMedia_MediaSetRadio(unsigned char value);
unsigned char __cdecl FalloutRadio_GetIsDialogueOnlyRadio();
unsigned char __cdecl FalloutAudio_IsRadioMute();
