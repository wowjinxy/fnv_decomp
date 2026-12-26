#include "fnv_win32_hk_agent_track.h"
#include "hkpSimulationIsland.h"

namespace FnvAgent {
// CB68CC. The world redistributes in place. The CPU job exchanges the
// entire descriptor, including ownership, before refilling the first group.
inline void prepareEntitySplit(hkArrayNative<hkpEntity*>& entities,
                               hkArrayNative<hkpEntity*>* old, int wanted)
{
    if (old) swapStorage(entities, *old);
    entities.count = 0;
    if (old && static_cast<int>(entities.capRaw & 0x3fffffff) < wanted)
        hkArrayUtil::_reserve(hkMemoryRouter::getInstance().heap(), &entities, wanted, sizeof(hkpEntity*));
}

// CB6D81, after unlocking. Leave four spare slots and never shrink
// a borrowed buffer. The single inline slot follows the descriptor.
inline void compactSplitSectors(hkpSimulationIsland& island)
{
    auto& list = island.sectors;
    if (list.capRaw & 0x80000000u) return;
    unsigned v = static_cast<unsigned>(list.count) + 3;
    v |= v >> 16;
    v |= v >> 8;
    v |= v >> 4;
    v |= v >> 2;
    int wanted = static_cast<int>((v | (v >> 1)) + 1);
    if (wanted < 1)
        fnv_00c909d0::hkArrayUtil__reduce(hkMemoryRouter::getInstance().heap(),
            &list, sizeof(*list.data), &island.inlineSector, 1);
    else if (wanted < static_cast<int>(list.capRaw & 0x3fffffff))
        fnv_00c909d0::hkArrayUtil__reduce(hkMemoryRouter::getInstance().heap(),
            &list, sizeof(*list.data), nullptr, wanted);
}
}
