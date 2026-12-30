#pragma once

#include "FalloutRadio.h"

// Save loading temporarily holds the base object in this slot. InitLoadGame
// resolves it to a station before normal playback. No additional storage.
extern FalloutRadio::RadioStationState* DAT_011dd42c;
extern bool DAT_011dd434;
extern unsigned char DAT_011dd437;
extern char DAT_011dd448[260];

bool __cdecl FalloutRadio_TunePipboyToStation(TESObjectREFR*, bool);
void __cdecl FalloutRadio_ActivateRadio(TESObjectREFR*, bool);
void __cdecl FalloutRadio_EnableNPCRadio(TESObjectREFR*, TESObjectREFR*);
void __cdecl FalloutRadio_DisableNPCRadio(TESObjectREFR*);
FalloutRadio::RadioReceiver* __cdecl FalloutRadio_GetActiveReceiver(TESObjectREFR*);
