#pragma once
#include "NiTMap.h"

class TESObjectREFR;
using SelfDamageMap = NiTMap<TESObjectREFR*, unsigned>;
static_assert(sizeof(SelfDamageMap) == 0x10);
static_assert(sizeof(NiTMapItem<TESObjectREFR*, unsigned>) == 0xc);
extern SelfDamageMap g_011c4104;
