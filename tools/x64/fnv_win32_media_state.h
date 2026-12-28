#pragma once
#include "fnv_native_media_threads.h" // owns the alternating selector at 011DD36C

// PC 0082FA30, 008300C0 and both halves of the media worker. These
// paths are NOT adjacent: a worker pointer occupies 011DD1F4.
extern char DAT_011dd0f0[260], DAT_011dd1f8[260];
extern float DAT_011dd300, DAT_011dd304, DAT_011dd308, DAT_011dd30c;
extern float DAT_011dd338, DAT_011dd33c, DAT_011dd340, DAT_011dd344;
extern char DAT_011dd310, DAT_011dd311;
extern unsigned char DAT_011dd312, DAT_011dd313; // pause and radio survive MediaClear

// Type, sync time, position, duration, subduration, fade time/end,
// last update, track ID. Win32 has 32-bit int, long and float.
extern unsigned long DAT_011dd314, DAT_011dd318, DAT_011dd31c, DAT_011dd320, DAT_011dd324;
extern unsigned long DAT_011dd328, DAT_011dd32c, DAT_011dd330, DAT_011dd334;
extern unsigned long DAT_011dd348, DAT_011dd34c, DAT_011dd350, DAT_011dd354, DAT_011dd358;
extern unsigned long DAT_011dd35c, DAT_011dd360, DAT_011dd364, DAT_011dd368;

static_assert(sizeof(unsigned long) == 4 && sizeof(float) == 4);
static_assert(sizeof(DAT_011dd0f0) == 0x104 && sizeof(DAT_011dd1f8) == 0x104);
