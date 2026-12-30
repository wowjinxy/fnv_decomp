#pragma once

// 00761460 stores the byte checked by 008300C0 (main menu has priority).
extern unsigned char DAT_011dcfa5;
void __cdecl FalloutAudio_SetMainMenuMusic(unsigned char value);

namespace fnv_008300c0 {
void __cdecl PlayAudioMedia(int type, const char* name, unsigned int fade,
                            bool loop, bool force, float attenuation, unsigned int syncTime);
}
