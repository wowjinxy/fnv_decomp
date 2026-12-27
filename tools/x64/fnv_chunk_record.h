#pragma once

#include <cstddef>
#include <cstdlib>

// 004141E0: serialized directly after the preceding payload, even at odd offsets.
#pragma pack(push, 1)
struct FUN_004141e0_class
{
    unsigned int chunk;
    unsigned short length;
    void __thiscall CHUNK_Endian();
};
#pragma pack(pop)
static_assert(sizeof(FUN_004141e0_class) == 6 && alignof(FUN_004141e0_class) == 1);
static_assert(offsetof(FUN_004141e0_class, length) == 4);
