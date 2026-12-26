#include "fnv_win32_hk_agent_track.h"
#include <cstring>

static_assert(sizeof(hkpAgentNnTrack) == 0x14 && offsetof(hkpAgentNnTrack, m_sectors) == 4);
static_assert(offsetof(hkpAgentNnEntry, m_agentIndexOnCollidable) == 4);
static_assert(offsetof(hkpAgentNnEntry, m_collidable) == 0x10);
static_assert(sizeof(hkpCollisionDispatcher::SymmetricAgent3FunctionTable) == 0x50);
static_assert(offsetof(hkpCollisionDispatcher, m_kAgent3FunctionTable[0].m_pAgent3DestroyFuncs) == 0x16b4);

namespace FnvAgent {
static hkpAgentNnEntry* last(hkpAgentNnTrack& track)
{
    auto* sector = reinterpret_cast<unsigned char*>(track.m_sectors.back());
    return reinterpret_cast<hkpAgentNnEntry*>(sector + track.m_bytesUsedInLastSector - 0x80);
}
static void moveRecord(hkpAgentNnEntry* dest, const hkpAgentNnEntry* source)
{
    // Copy the complete record, not only the common hkpAgentNnEntry header.
    std::memcpy(dest, source, 0x80);
    for (int i = 0; i < 2; ++i) {
        auto& keys = dest->m_collidable[i]->m_collisionEntries;
        auto* entries = reinterpret_cast<hkpLinkedCollidable::CollisionKeyEntry*>(keys.m_data);
        entries[dest->m_agentIndexOnCollidable[i]].m_pAgentEntry = reinterpret_cast<NarrowPhaseAgentEntry*>(dest);
    }
}
}

// CFECA0 copies into a new slot but leaves the source track alone.
hkpAgentNnEntry* __cdecl hkAgentNnMachine_CopyAndRelinkAgentEntry(
    hkpAgentNnTrack* dest, const hkpAgentNnEntry* entry)
{
    auto* record = reinterpret_cast<hkpAgentNnEntry*>(hkAgentNnMachine_AllocateEntry(dest));
    FnvAgent::moveRecord(record, entry);
    return record;
}

// CFE020: replacing the tail itself needs no relink.
void __cdecl _hkAgentNnMachine_InternalDeallocateEntry(hkpAgentNnTrack* track, hkpAgentNnEntry* entry)
{
    auto* tail = FnvAgent::last(*track);
    if (tail != entry)
        FnvAgent::moveRecord(entry, tail);
    track->m_bytesUsedInLastSector -= 0x80;
    if (!track->m_bytesUsedInLastSector) {
        auto* sector = track->m_sectors.back();
        track->m_sectors.popBack();
        hkMemoryRouter::getInstance().heap().blockFree(sector, 0x200);
        track->m_bytesUsedInLastSector = 0x200;
    }
    track->m_sectors.optimizeCapacity(4);
}

// CFED90 walks backwards. DestroyAgent may release the last sector.
void __cdecl hkAgentNnMachine_DestroyTrack(
    hkpAgentNnTrack* track, hkpCollisionDispatcher* dispatcher, void* owner)
{
    while (track->m_sectors.getSize())
        hkAgentNnMachine_DestroyAgent(track, FnvAgent::last(*track), dispatcher, owner);
}
