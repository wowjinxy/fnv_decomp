#include "fnv_win32_island.h"
#include "fnv_win32_dirty_list.h"

static_assert(offsetof(hkpWorld, m_dirtySimulationIslands) == 0x40);
static_assert(offsetof(hkpWorld, m_islandDirtyListCriticalSection) == 0xc0);
static_assert(offsetof(hkpSimulationIsland, m_pOwningWorld) == 0x18);
static_assert(offsetof(hkpSimulationIsland, dirtyIndex) == 0x22);
static_assert(offsetof(hkpSimulationIsland, flags26) == 0x26);
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);

// @fnv 0x00cb5500
void __cdecl hkpWorldOperationUtil_markIslandActive(hkpWorld* world, hkpSimulationIsland* island)
{
    FnvHavok::markActiveFlags(island->flags26);
    FnvHavok::queueDirty(world->m_dirtySimulationIslands, island->dirtyIndex, island);
}

// @fnv 0x00cb5420
void __cdecl hkpWorldOperationUtil_markIslandInactive(hkpWorld* world, hkpSimulationIsland* island)
{
    FnvHavok::markInactiveFlags(island->flags26);
    FnvHavok::queueDirty(world->m_dirtySimulationIslands, island->dirtyIndex, island);
}

// @fnv 0x00cb5480
void __cdecl hkpWorldOperationUtil_markIslandInactiveMt(hkpWorld* world, hkpSimulationIsland* island)
{
    FnvHavok::markInactiveFlags(island->flags26);
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(world->m_islandDirtyListCriticalSection));
    FnvHavok::queueDirty(world->m_dirtySimulationIslands, island->dirtyIndex, island);
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(world->m_islandDirtyListCriticalSection));
}
