#include "fnv_win32_hk_process_input.h"
#include "hkMemoryRouter.h"
#include <cstring>

// @fnv 0x00cfa7d0
FnvProcessInput* FnvProcessInput::copyFields(const FnvProcessInput& source)
{
    first = source.first;
    filter = source.filter;
    std::memcpy(rest, source.rest, sizeof rest);
    std::memcpy(vectors, source.vectors, sizeof vectors);
    std::memcpy(stepAndQuality, source.stepAndQuality, sizeof stepAndQuality);
    dynamics = source.dynamics;
    welding = source.welding;
    skip = source.skip;
    config = source.config;
    filter = source.filter;
    return this;
}

void FnvProcessInput::releaseSpare(void* p)
{
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x200);
}
