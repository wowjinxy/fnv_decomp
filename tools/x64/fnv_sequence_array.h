#pragma once
#include <stddef.h>

// PC A311E0 changes capacity, not the occupied length. The long name
// identifies its mapped entry in nitset.cpp, not an element insertion.
struct FUN_00a311e0_s
{
    void** items;
    unsigned int capacity;
    unsigned int size;
    void NiTSet_NiScreenGeometryData_ScreenElement_NiTMallocInterface_NiScreenGeometryData_ScreenElement_Add(unsigned int);
};

struct ActiveArray : FUN_00a311e0_s
{
    unsigned int Find(void* const& key) const
    {
        for (unsigned int i = 0; i < size; ++i)
            if (items[i] == key)
                return i;
        return (unsigned int)-1;
    }
    unsigned int FindOrAdd(void* const& key);
};

static_assert(sizeof(ActiveArray) == 12 && offsetof(ActiveArray, items) == 0);
static_assert(offsetof(ActiveArray, capacity) == 4 && offsetof(ActiveArray, size) == 8);
