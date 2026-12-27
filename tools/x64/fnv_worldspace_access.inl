#include "TES.h"
#include <cstddef>

static_assert(offsetof(TES, pWorldSpace) == 0x88);
static_assert(offsetof(TES, pInteriorCell) == 0x34);
static_assert(offsetof(TES, pSky) == 0x68);

// 005F36F0 and 008D8520 on TES, not package data or actor process reads.
TESObjectCELL* TES::GetInteriorCell()
{
    return pInteriorCell;
}

Sky* TES::GetSky()
{
    return pSky;
}

// 004FD3E0 on TES. This is the current world, not its parent chain.
TESWorldSpace* TES::GetParentWorldSpace()
{
    return pWorldSpace;
}
