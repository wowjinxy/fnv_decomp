#pragma once
#include <stddef.h>
#include "NiPoint3.h"

class BSSoundHandle;
class TESObjectREFR;

// 00705210: ECX is not the receiver here. The caller releases 0x24 bytes.
bool __cdecl Interface_ShowSubtitle(const char*, BSSoundHandle, NiPoint3, TESObjectREFR*, bool);

// 00775210 only constructs the uninitialized position member.
class HUDMainMenu__SubtitleData {
public:
    char text[260];
    unsigned timestamp;
    float duration;
    NiPoint3 position;
    int visibility;
};
static_assert(sizeof(HUDMainMenu__SubtitleData) == 0x11C);
static_assert(offsetof(HUDMainMenu__SubtitleData, timestamp) == 0x104);
static_assert(offsetof(HUDMainMenu__SubtitleData, duration) == 0x108);
static_assert(offsetof(HUDMainMenu__SubtitleData, position) == 0x10C);
static_assert(offsetof(HUDMainMenu__SubtitleData, visibility) == 0x118);
