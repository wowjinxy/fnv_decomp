#pragma once
#include <stddef.h>
#include "ContactArray289.h"

static_assert(sizeof(RootContact289) == 0x70);
static_assert(offsetof(RootContact289, normal) + offsetof(Vec289, w) == 0x1c);
struct Predicate369
{
    unsigned char tag;
    int CompareBool(const RootContact289&, const RootContact289&) const;
};
static_assert(sizeof(Predicate369) == 1);
void __cdecl hkAlgorithm_quickSortRecursive_hkpRootCdPoint_hkAlgorithm_less_hkpRootCdPoint(
    RootContact289*, int, int, Predicate369);
