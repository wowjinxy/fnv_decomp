#pragma once
#include "fnv_win32_vector_checks.h"
#include "hkVector4.h"

struct FUN_00cb24c0_cls {
    hkVector4 vector;
    unsigned char* hkQuaternion_isOk(unsigned char*) const;
};
static_assert(sizeof(FUN_00cb24c0_cls) == 0x10);
