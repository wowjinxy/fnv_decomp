#include "hkpSimulationIsland.h"
#include "hkpWorld.h"

static_assert(offsetof(hkpWorld, m_activeSimulationIslands) == 0x28);
static_assert(offsetof(hkpWorld, m_inactiveSimulationIslands) == 0x34);
static_assert(offsetof(hkpWorld, m_collisionInput) == 0x78);
static_assert(offsetof(hkpSimulationIsland, bytesUsedInLastSector) == 0x58);
static_assert(offsetof(hkpSimulationIsland, sectors) == 0x5c);
static_assert(offsetof(hkpSimulationIsland, sectors.count) == 0x60);

// DCDA40: snapshot the two lists before invoking any serialization callbacks.
void __cdecl ProcessCollisionRecords(ContactSaveInput* input, hkpWorld* world,
                                     hkpPhysicsSystemWithContacts* sys)
{
    hkArray<hkpSimulationIsland*> islands;
    auto& heap = hkMemoryRouter::getInstance().heap();
    const auto& active = world->m_activeSimulationIslands;
    if (active.getSize()) {
        int bytes = active.getSize() * sizeof(hkpSimulationIsland*);
        islands.m_data = static_cast<hkpSimulationIsland**>(heap.bufAlloc(bytes));
        islands.m_iCapacityState = bytes / int(sizeof(hkpSimulationIsland*));
        for (int i = 0; i < active.getSize(); ++i)
            islands.m_data[i] = static_cast<hkpSimulationIsland*>(active[i]);
        islands.m_iElementCount = active.getSize();
    }

    // CD1E20 -> CD1D80, insertion at the end with no removals.
    const auto& idle = world->m_inactiveSimulationIslands;
    islands.reserve(islands.getSize() + idle.getSize());
    for (int i = 0; i < idle.getSize(); ++i)
        islands.m_data[islands.m_iElementCount++] = static_cast<hkpSimulationIsland*>(idle[i]);

    for (int i = 0; i < islands.getSize(); ++i) {
        const auto* island = islands[i];
        for (int sector = 0; sector < island->sectors.count; ++sector) {
            auto* cursor = reinterpret_cast<unsigned char*>(island->sectors.data[sector]);
            const int used = sector + 1 == island->sectors.count ? island->bytesUsedInLastSector : 0x200;
            const auto* end = cursor + used;
            while (cursor < end) {
                auto* saved = new hkpSerializedAgentNnEntry;
                if (!hkpSaveContactPointsUtil_serializeCollisionEntry(input,
                        reinterpret_cast<S_00dcdd80_Item*>(cursor),
                        reinterpret_cast<int>(world->m_collisionInput), saved))
                    sys->addContact(saved);
                saved->removeReference();
                cursor += cursor[3];
            }
        }
    }
}
