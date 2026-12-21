#pragma once

// The two PC channels have separate path, level, flag and timing storage.
// Keep individual symbols: the intervening words at 011DD1F4/2FC and the
// separate pause/radio flags at 011DD312/313 are not part of MediaClear.
extern char DAT_011dd0f0[260];
extern char DAT_011dd1f8[260];

extern float DAT_011dd300;
extern float DAT_011dd304;
extern float DAT_011dd308;
extern float DAT_011dd30c;
extern char DAT_011dd310;
extern char DAT_011dd311;
extern unsigned char DAT_011dd312; // menu pause
extern unsigned char DAT_011dcfa5; // main-menu music, set by 00761460

extern unsigned long DAT_011dd314;
extern unsigned int DAT_011dd318;
extern unsigned int DAT_011dd31c;
extern unsigned int DAT_011dd320;
extern unsigned int DAT_011dd324;
extern unsigned int DAT_011dd328;
extern unsigned int DAT_011dd32c;
extern unsigned int DAT_011dd330;
extern int DAT_011dd334;

extern float DAT_011dd338;
extern float DAT_011dd33c;
extern float DAT_011dd340;
extern float DAT_011dd344;
extern unsigned long DAT_011dd348;
extern unsigned int DAT_011dd34c;
extern unsigned int DAT_011dd350;
extern unsigned int DAT_011dd354;
extern unsigned int DAT_011dd358;
extern unsigned int DAT_011dd35c;
extern unsigned int DAT_011dd360;
extern unsigned int DAT_011dd364;
extern int DAT_011dd368;
extern int DAT_011dd36c; // next channel, owned by the media thread service
extern int DAT_011dd370; // active workers, updated under the media lock

void __cdecl FalloutAudio_SetMainMenuMusic(unsigned char value);
void __cdecl FalloutAudioMedia_MediaMenuPause();
void __cdecl FalloutAudioMedia_MediaMenuUnPause();

void __cdecl FalloutAudioMedia_MediaAccessEnter();
void __cdecl FalloutAudioMedia_MediaAccessLeave();
void __cdecl FalloutAudioMedia_MediaClear();
