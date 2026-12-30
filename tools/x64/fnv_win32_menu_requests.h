#pragma once
#include <cstddef>
#include "RecursiveSpinLock.h"

class TESObjectREFR;

// Keep the type used by both original CRT initializers. These are two
// independent records, not an array: the second starts 0x48 bytes later.
class GlobalObject_00709f80
{
public:
    GlobalObject_00709f80();
    int menuType;
    TESObjectREFR* reference;
    int greeting;
    int speakAs;
    int raceContext;
    int containerMode;
};

static_assert(sizeof(GlobalObject_00709f80) == 0x18);
static_assert(offsetof(GlobalObject_00709f80, menuType) == 0);
static_assert(offsetof(GlobalObject_00709f80, reference) == 4);
static_assert(offsetof(GlobalObject_00709f80, greeting) == 8);
static_assert(offsetof(GlobalObject_00709f80, speakAs) == 0xc);
static_assert(offsetof(GlobalObject_00709f80, raceContext) == 0x10);
static_assert(offsetof(GlobalObject_00709f80, containerMode) == 0x14);

extern GlobalObject_00709f80 g_011d8950;
extern GlobalObject_00709f80 g_011d8998;
extern RecursiveSpinLock g_011d89c0;
