#include "TES.h"
#include <cstddef>

static_assert(offsetof(TES, pWorldSpace) == 0x88);

// 004FD3E0 on TES. This is the current world, not its parent chain.
TESWorldSpace* TES::GetParentWorldSpace()
{
    return pWorldSpace;
}
