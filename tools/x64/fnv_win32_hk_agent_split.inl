#include "fnv_win32_hk_agent_track.h"
#include "hkpAgentNnTrack.h"
#include "hkpAgentNnEntry.h"
#include "hkpEntity.h"
#include "hkpSimulationIsland.h"

static_assert(offsetof(hkpAgentNnEntry, m_iElementCount) == 3);
static_assert(offsetof(hkpLinkedCollidable, m_ownerOffset) == 0x10);
static_assert(offsetof(hkpEntity, m_simulationIsland) == 0xcc);
static_assert(offsetof(hkpSimulationIsland, storageIndex) == 0x20);
static_assert(offsetof(hkpSimulationIsland, bytesUsedInLastSector) == 0x58);
static_assert(offsetof(hkpSimulationIsland, sectors) == 0x5c);
static_assert(offsetof(hkpSimulationIsland, inlineSector) == 0x68);

namespace FnvAgent {
static hkpAgentNnTrack* trackOf(hkpSimulationIsland& island)
{
    return reinterpret_cast<hkpAgentNnTrack*>(&island.bytesUsedInLastSector);
}

static hkpSimulationIsland* destination(const hkpAgentNnEntry& entry)
{
    auto islandOf = [](hkpLinkedCollidable* col) {
        auto* owner = reinterpret_cast<char*>(col) + col->m_ownerOffset;
        return reinterpret_cast<hkpEntity*>(owner)->m_simulationIsland;
    };
    auto* first = islandOf(entry.m_collidable[0]);
    return first->storageIndex == 0xffff ? islandOf(entry.m_collidable[1]) : first;
}
}

// CB6060, CB6B52-CB6D6D. Only sparse splits compact the source in place.
void SplitIslandAgents(hkpSimulationIsland& island, bool sparse)
{
    using namespace FnvAgent;
    auto& list = island.sectors;
    if (sparse) {
        for (int i = 0; i < list.count; ++i) {
            unsigned offset = 0;
            // A removal can replace this slot and shrink the pointer array.
            while (i < list.count &&
                   offset < (i + 1 == list.count ? island.bytesUsedInLastSector : 512u)) {
                auto* entry = reinterpret_cast<hkpAgentNnEntry*>(
                    reinterpret_cast<char*>(list.data[i]) + offset);
                auto* dest = destination(*entry);
                if (dest == &island) {
                    offset += entry->m_iElementCount;
                } else {
                    hkAgentNnMachine_CopyAndRelinkAgentEntry(trackOf(*dest), entry);
                    _hkAgentNnMachine_InternalDeallocateEntry(trackOf(island), entry);
                }
            }
        }
        return;
    }

    // The original island can receive records too. Detach the old sectors
    // before appending, retaining the original pointer buffer for one sector.
    auto& heap = hkMemoryRouter::getInstance().heap();
    hkpAgentNnSector* first;
    hkArrayNative<hkpAgentNnSector*> old{&first, 0, 0x80000001u};
    if (list.count == 1) {
        first = list.data[0];
        old.count = 1;
        list.count = 0;
    } else if (list.count > 1) {
        hkArrayUtil::_reserve(heap, &old, 2, sizeof(first));
        swapStorage(old, list);
    }
    const unsigned lastBytes = island.bytesUsedInLastSector;
    island.bytesUsedInLastSector = 512;
    for (int i = 0; i < old.count; ++i) {
        auto* sector = reinterpret_cast<char*>(old.data[i]);
        const unsigned used = i + 1 == old.count ? lastBytes : 512;
        for (unsigned offset = 0; offset < used; ) {
            auto* entry = reinterpret_cast<hkpAgentNnEntry*>(sector + offset);
            hkAgentNnMachine_CopyAndRelinkAgentEntry(trackOf(*destination(*entry)), entry);
            offset += entry->m_iElementCount;
        }
        heap.blockFree(sector, 512);
    }
    if (!(old.capRaw & 0x80000000u))
        heap.bufFree(old.data, int((old.capRaw & 0x3fffffffu) * sizeof(first)));
}
