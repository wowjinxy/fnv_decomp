#include "fnv_win32_hk_pair.h"
#include "hkpAgentNnEntry.h"
#include "hkpEntity.h"
#include "hkpSimulationIsland.h"
#include "hkpWorld.h"
#include <cstdint>

static_assert(offsetof(hkpAgentNnEntry, m_collidable) == 0x10 && offsetof(hkpAgentNnEntry, m_contactMgr) == 8);
static_assert(offsetof(hkpCollidable, m_ownerOffset) == 0x10);
static_assert(offsetof(hkpEntity, m_simulationIsland) == 0xcc);
static_assert(offsetof(hkpEntity, m_motion.m_type) == 0xe8);
static_assert(offsetof(hkpSimulationIsland, m_pOwningWorld) == 0x18);
static_assert(offsetof(hkpSimulationIsland, flags25) == 0x25);
static_assert(offsetof(hkpSimulationIsland, bytesUsedInLastSector) == 0x58);
static_assert(offsetof(hkpSimulationIsland, sectors.data) == 0x5c);
static_assert(offsetof(hkpSimulationIsland, sectors.count) == 0x60);
static_assert(offsetof(hkpWorld, m_simulation) == 8 && offsetof(hkpWorld, m_collisionDispatcher) == 0x80);

// CC0E20: search the smaller array (first on ties). A miss selects the
// other island without scanning it. The entire 512-byte sector counts.
hkpSimulationIsland* __cdecl PickIslandByValue(const void* entry, hkpSimulationIsland* a, hkpSimulationIsland* b)
{
    auto* scan = a->sectors.count <= b->sectors.count ? a : b;
    auto address = reinterpret_cast<uintptr_t>(entry);
    for (int i = 0; i < scan->sectors.count; ++i) {
        auto start = reinterpret_cast<uintptr_t>(scan->sectors.data[i]);
        if (start <= address && address < start + 0x200u)
            return scan;
    }
    return scan == a ? b : a;
}

namespace FnvAgent {
static hkpEntity* owner(hkpLinkedCollidable* part)
{
    return reinterpret_cast<hkpEntity*>(reinterpret_cast<char*>(part) + part->m_ownerOffset);
}

static void mark(hkpSimulationIsland* island)
{
    island->flags25 = (island->flags25 & ~2) | 1;
}
}

// CC10B0. Destruction can replace the entry in its sector. Keep the
// original manager, not a pointer into the entry, for the final call.
void __cdecl hkpWorldAgentUtil_removeAgent(hkpAgentNnEntry* entry)
{
    auto* a = FnvAgent::owner(entry->m_collidable[0]);
    auto* b = FnvAgent::owner(entry->m_collidable[1]);
    auto* left = a->m_simulationIsland;
    auto* right = b->m_simulationIsland;
    auto* island = left;
    if (left == right) {
        FnvAgent::mark(left);
    } else if (int(a->m_motion.m_type) == 5) {
        island = right;
    } else if (int(b->m_motion.m_type) != 5) {
        island = PickIslandByValue(entry, left, right);
        FnvAgent::mark(left);
        FnvAgent::mark(b->m_simulationIsland);
    }
    auto* manager = entry->m_contactMgr;
    auto* dispatcher = static_cast<hkpCollisionDispatcher*>(island->m_pOwningWorld->m_collisionDispatcher);
    hkAgentNnMachine_DestroyAgent(&island->bytesUsedInLastSector, entry, dispatcher, island);
    using Cleanup = void (__thiscall*)(hkpContactMgr*);
    reinterpret_cast<Cleanup>((*reinterpret_cast<void***>(manager))[9])(manager);
}

// CC1160: the simulation owning the first body removes pending time-of-impact
// events before either body loses its collision entry.
void __cdecl hkpWorldAgentUtil_removeAgentAndItsToiEvents(hkpAgentNnEntry* entry)
{
    auto* sim = FnvAgent::owner(entry->m_collidable[0])->m_simulationIsland->m_pOwningWorld->m_simulation;
    using RemoveEvents = void (__thiscall*)(hkpSimulation*, hkpAgentNnEntry*);
    reinterpret_cast<RemoveEvents>((*reinterpret_cast<void***>(sim))[10])(sim, entry);
    hkpWorldAgentUtil_removeAgent(entry);
}
