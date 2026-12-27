#pragma once
#include <cstddef>

// DA0F10 allocates four extra records for the padded DB06C0 radix sort.
// DB0060 writes only the first seven words. The eighth travels with the key.
struct S06c0_Quad
{
    unsigned int x, y, z, w;
};
struct S06c0_Rec
{
    S06c0_Quad first, second;
    void __thiscall hk1AxisSweep_AabbInt_set(const int* bounds, int vertex);
};
static_assert(sizeof(S06c0_Rec) == 32 && offsetof(S06c0_Rec, second) == 16);
static_assert(offsetof(S06c0_Quad, w) == 12);
void __cdecl SortRecordsByKey(S06c0_Rec* records, int count);
