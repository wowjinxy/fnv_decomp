#include "fnv_win32_hk_contact_load.h"
#include "fnv_win32_hk_ptr_lookup.h"
#include "fnv_win32_hk_sections.h"
#include "fnv_win32_hk_endian.h"
#include "fnv_win32_hk_pending.h"
#include "hkpEntity.h"
#include "hkpWorld.h"
#include "havok/hkpSerializedAgentNnEntry.h"
#include <cstring>

static_assert(offsetof(hkpWorld, m_collisionInput) == 0x78);
static_assert(offsetof(hkpWorld, m_pendingOperationsCount) == 0x8c);
static_assert(offsetof(hkpWorld, m_pendingBodyOperationsCount) == 0x90);
static_assert(offsetof(hkpWorld, m_criticalOperationsLockCount) == 0x94);
static_assert(offsetof(hkpWorld, m_blockExecutingPendingOperations) == 0x9c);
static_assert(offsetof(hkpWorld, m_pendingOperationQueueCount) == 0xa4);
static_assert(offsetof(hkpEntity, m_world) == 8 && offsetof(hkpEntity, m_kCollidable) == 0x10);
static_assert(offsetof(hkpEntity, m_simulationIsland) == 0xcc);
static_assert(offsetof(hkpEntity, m_motion) + offsetof(hkpMotion, m_type) == 0xe8);
static_assert(offsetof(hkpEntity, m_contactListeners) + offsetof(hkpEntitySmallArraySerializeOverrideType, m_iElementCount) == 0x204);

struct P5;
void* __cdecl FindEntryValue(hkpLinkedCollidable*, hkpLinkedCollidable*);
int __cdecl hkpSaveContactPointsUtil_deserializeCollisionEntry(
    ContactLoadInput*, hkpSerializedAgentNnEntry*, hkpEntity*, hkpEntity*, void*, P5*);

namespace {
struct hkEntitySelector {
    virtual ~hkEntitySelector() = default;
    virtual int accepts(hkpEntity*) = 0;
};
struct hkEntitySelectorAll final : hkEntitySelector {
    int accepts(hkpEntity*) override { return 1; }
};

// DCE840 / DCE8D0 / DCE8F0: the map owns its pairs, not the entities.
struct hkEntitySelectorListed final : hkEntitySelector {
    FUN_00cb18f0_t map{0, 0, -1};
    hkEntitySelectorListed(hkpEntity* const* entities, int count) {
        auto& heap = hkMemoryRouter::getInstance().heap();
        map.reservePairs(heap, 0);
        map.clear();
        map.reservePairs(heap, count);
        for (int i = 0; i < count; ++i)
            map.insert(heap, reinterpret_cast<int>(entities[i]), 1);
    }
    int accepts(hkpEntity* entity) override {
        FUN_00cb1930_t view{reinterpret_cast<int*>(map.m_uiStandInValue),
                            map.m_iValueAfterStandIn, map.m_iPairCount};
        return view.LookupHashEntry(reinterpret_cast<int>(entity), 0);
    }
    ~hkEntitySelectorListed() override { map.release(hkMemoryRouter::getInstance().heap()); }
};
static_assert(sizeof(hkEntitySelectorAll) == 4 && sizeof(hkEntitySelectorListed) == 16);

// DCEA10 walks backwards. A failed restore may be removed; a skipped
// record stays in the system, even if either entity could not be resolved.
void loadContacts(ContactLoadInput* input, hkpPhysicsSystemWithContacts* system,
                  hkpWorld* world, hkEntitySelector& selector)
{
    ++world->m_criticalOperationsLockCount;
    auto& entries = system->m_contacts;
    for (int i = entries.getSize() - 1; i >= 0; --i) {
        auto* saved = entries[i];
        hkpEntity* a;
        hkpEntity* b;
        if (saved->m_useEntityIds) {
            a = input->resolve(saved->m_bodyAId);
            b = input->resolve(saved->m_bodyBId);
        } else {
            a = saved->m_bodyA;
            b = saved->m_bodyB;
        }
        if (!a || !b || (!selector.accepts(a) && !selector.accepts(b))) continue;
        auto* live = static_cast<P5*>(FindEntryValue(&a->m_kCollidable, &b->m_kCollidable));
        if (!live) continue;
        unsigned int endian;
        std::memcpy(&endian, saved->m_endianCheckBuffer, sizeof(endian));
        if (endian != 0x103)
            swapContactEndian(world->m_collisionInput, saved);
        int result = hkpSaveContactPointsUtil_deserializeCollisionEntry(
            input, saved, a, b, world->m_collisionInput, live);
        if (input->removeFailed && result) {
            entries[i]->removeReference();
            int last = --entries.m_iElementCount;
            if (last != i) entries.m_data[i] = entries.m_data[last];
        }
    }
    if (--world->m_criticalOperationsLockCount || world->m_blockExecutingPendingOperations) return;
    if (world->m_pendingOperationsCount)
        FnvContactWorldDispatch::operations(world);
    if (world->m_pendingOperationQueueCount == 1 && world->m_pendingBodyOperationsCount)
        FnvContactWorldDispatch::bodies(world);
}
}

void __cdecl hkpSaveContactPointsUtil_loadContactPoints(
    ContactLoadInput* input, hkpPhysicsSystemWithContacts* system, hkpWorld* world)
{
    hkEntitySelectorAll all;
    loadContacts(input, system, world, all);
}

void __cdecl hkpSaveContactPointsUtil_loadContactPoints(
    ContactLoadInput* input, hkpPhysicsSystemWithContacts* system, hkpEntity* const* entities, int count)
{
    auto* world = static_cast<hkpWorld*>(entities[0]->m_world);
    hkEntitySelectorListed listed(entities, count);
    loadContacts(input, system, world, listed);
}
