#pragma once

#include <stddef.h>
#include "NiPoint3.h"

class TESForm;

// A worldspace outdoors, the parent cell indoors, or no space.
class BGSWorldLocation
{
public:
    NiPoint3 position;
    TESForm* space;

    BGSWorldLocation(const NiPoint3&, TESForm*);
    float GetDistanceSquared(const BGSWorldLocation& other) const;
};

static_assert(sizeof(void*) != 4 || sizeof(BGSWorldLocation) == 0x10, "Win32 world location");
static_assert(sizeof(void*) != 4 || offsetof(BGSWorldLocation, space) == 0x0c, "Win32 space");
