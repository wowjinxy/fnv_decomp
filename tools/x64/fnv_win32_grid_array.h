#pragma once
#include <stddef.h>

// 6E1020 constructs only the first 10h bytes. 6E0E80 then clears the
// extra word on the enclosing grid. Keep its vtable a real dependency.
struct FUN_006e1020_shell
{
    int* table;
    void** cells;
    unsigned size;
    unsigned capacity;
    FUN_006e1020_shell* __thiscall BSSimpleArray_PathingLOSGridCell_1024_BSSimpleArray_PathingLOSGridCell_1024();
    FUN_006e1020_shell* __thiscall ProcessAndReturnValue_006e0e80();
};
static_assert(sizeof(FUN_006e1020_shell) == 0x10);
static_assert(offsetof(FUN_006e1020_shell, cells) == 4);
static_assert(offsetof(FUN_006e1020_shell, size) == 8);
static_assert(offsetof(FUN_006e1020_shell, capacity) == 12);
