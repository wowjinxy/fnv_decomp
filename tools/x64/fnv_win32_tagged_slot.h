#pragma once
#include "fnv_win32_hk_tagged.h"

struct SStringPtr
{
    unsigned tagged;
    void* UpdateState_00cb0c10(const char* s);
};
static_assert(sizeof(SStringPtr) == 4);
