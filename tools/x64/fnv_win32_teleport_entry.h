#pragma once

#include "NiPoint3.h"
#include <stddef.h>

struct Door;

// 006D510A and 006DBD59: 16-byte teleport entries. 006D5320 only
// constructs the point at +4; it does not initialize the door pointer.
struct FUN_006d5320
{
    Door* unk00;
    NiPoint3 unk04;
    FUN_006d5320();
};

static_assert(sizeof(FUN_006d5320) == 16 && offsetof(FUN_006d5320, unk04) == 4);
