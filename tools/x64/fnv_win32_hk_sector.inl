#include "fnv_win32_hk_sector.h"
#include "hkMemoryRouter.h"
#include <new>

static int sectorHeaderBytes(int tasks)
{
    // The PC narrows only the allocation size calculation, not the loop bound.
    return 12 + 4 * static_cast<short>(tasks);
}

// @fnv 0x00d96530
FnvAgentSectorHeader* __cdecl FnvAgentSectorHeader::allocate(int tasks, int entries)
{
    auto* storage = hkMemoryRouter::getInstance().heap().blockAlloc(sectorHeaderBytes(tasks));
    const unsigned capacity = static_cast<unsigned>(entries) << 4;
    const int bytes = static_cast<int>(capacity + sizeof(FnvAgentSectorResult));
    auto* header = ::new (storage) FnvAgentSectorHeader{tasks, tasks, bytes};
    for (int i = 0; i < tasks; ++i) {
        auto* p = static_cast<FnvAgentSectorResult*>(hkMemoryRouter::getInstance().heap().blockAlloc(bytes));
        std::memcpy(reinterpret_cast<char*>(header + 1) + i * sizeof p, &p, sizeof p);
        if (p) {
            ::new (p) FnvAgentSectorResult;
            p->commands = {16, 0, static_cast<int>(capacity)};
        }
    }
    return header;
}

// @fnv 0x00d965b0
void FnvAgentSectorHeader::deallocate()
{
    for (int i = 0; i < count; ++i)
        hkMemoryRouter::getInstance().heap().blockFree(result(i), blockBytes);
    hkMemoryRouter::getInstance().heap().blockFree(this, sectorHeaderBytes(count));
}
