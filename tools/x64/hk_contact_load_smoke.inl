#include <fnv_win32_hk_contact_load.inl>
#include <contact_lookup.inl>

// Observe the queue and contact callbacks, not a running collision world.
namespace loadTest {
using Entry = hkpSerializedAgentNnEntry;
struct Entity : hkReferencedObject {
    hkpWorld* owner;
    char pad[4];
    char prefix[0x50];
    hkpLinkedCollidable::CollisionKeyEntry* keys;
    int count;
    int flags;
    hkpEntity* body() { return reinterpret_cast<hkpEntity*>(this); }
};
static_assert(offsetof(Entity, owner) == 8 && offsetof(Entity, keys) == 0x60);
static Entity members[3];
static int restored, swapped, resolutions, drains, liveMarker;
static hkpEntity* __cdecl resolve(unsigned long key) {
    ++resolutions;
    return key < 3 ? members[key].body() : nullptr;
}
}

void hkpWorld::ExecutePendingOperations() {
    assert(!m_criticalOperationsLockCount && !m_blockExecutingPendingOperations);
    loadTest::drains = 10 * loadTest::drains + 1;
    m_pendingOperationsCount = 0;
}
void hkpWorld::ExecutePendingOperationQueues() {
    assert(!m_criticalOperationsLockCount && !m_blockExecutingPendingOperations && !m_pendingOperationsCount);
    loadTest::drains = 10 * loadTest::drains + 2;
    m_pendingBodyOperationsCount = 0;
}
void swapContactEndian(void* context, loadTest::Entry* saved) {
    assert(context == &loadTest::liveMarker && !saved->m_endianCheckBuffer[0]);
    saved->m_endianCheckBuffer[0] = 3;
    ++loadTest::swapped;
}
int __cdecl hkpSaveContactPointsUtil_deserializeCollisionEntry(
    ContactLoadInput*, loadTest::Entry* saved, hkpEntity* a, hkpEntity* b, void* input, P5* live)
{
    using namespace loadTest;
    assert(a == members[0].body() && b == members[1].body());
    assert(input == &liveMarker && live == reinterpret_cast<P5*>(&liveMarker));
    assert(members[0].owner->m_criticalOperationsLockCount > 0 && saved->m_endianCheckBuffer[0] == 3);
    restored = 10 * restored + saved->m_agentType;
    return saved->m_agentType == 2;
}

static void contactLoad()
{
    using namespace loadTest;
    alignas(hkpWorld) unsigned char data[sizeof(hkpWorld)]{};
    auto* w = reinterpret_cast<hkpWorld*>(data);
    w->m_collisionInput = &liveMarker;
    hkpLinkedCollidable::CollisionKeyEntry keys[2]{};
    for (auto& member : members) {
        member.owner = w;
        member.m_memSizeAndFlags = sizeof(Entity);
        member.keys = keys;
        member.count = 1;
    }
    members[0].count = 2;
    keys[0].m_pCollidable = &members[0].body()->m_kCollidable;
    keys[0].m_pAgentEntry = reinterpret_cast<NarrowPhaseAgentEntry*>(&liveMarker);
    Entry* entries[4];
    hkpEntity* listed[] = {members[1].body(), members[1].body(), members[1].body()};
    ContactLoadInput options{};
    options.resolve = resolve;
    options.removeFailed = 1;
    {
        hkpPhysicsSystemWithContacts sys;
        for (int i = 0; i < 4; ++i) {
            auto* e = entries[i] = new Entry;
            e->m_agentType = i + 1;
            if (!i) {
                e->m_bodyA = members[0].body();
                e->m_bodyB = members[1].body();
                members[0].addReference();
                members[1].addReference();
            } else {
                e->m_useEntityIds = true;
                e->m_bodyAId = i == 3 ? 9 : 0;
                e->m_bodyBId = 1;
            }
            sys.addContact(e);
            assert(e->getReferenceCount() == 2);
        }
        entries[2]->m_endianCheckBuffer[0] = 0;
        hkpEntity* other = members[2].body();
        w->m_pendingOperationsCount = w->m_pendingBodyOperationsCount = w->m_pendingOperationQueueCount = 1;
        w->m_criticalOperationsLockCount = 1;
        hkpSaveContactPointsUtil_loadContactPoints(&options, &sys, &other, 1);
        assert(!restored && !swapped && resolutions == 6 && !drains && w->m_criticalOperationsLockCount == 1);
        w->m_criticalOperationsLockCount = 0;
        w->m_blockExecutingPendingOperations = true;
        hkpSaveContactPointsUtil_loadContactPoints(&options, &sys, listed, 3);
        assert(restored == 321 && resolutions == 12 && swapped == 1 && !drains);
        assert(!w->m_criticalOperationsLockCount && sys.m_contacts.getSize() == 3);
        assert(sys.m_contacts[1] == entries[3] && entries[1]->getReferenceCount() == 1);
        restored = 0;
        options.removeFailed = 0;
        sys.addContact(entries[1]);
        w->m_blockExecutingPendingOperations = false;
        hkpSaveContactPointsUtil_loadContactPoints(&options, &sys, w);
        assert(restored == 231 && drains == 12 && swapped == 1 && sys.m_contacts.getSize() == 4);
        keys[0].m_pCollidable = nullptr;
        restored = 0;
        w->m_pendingBodyOperationsCount = 1;
        w->m_pendingOperationQueueCount = 2;
        hkpSaveContactPointsUtil_loadContactPoints(&options, &sys, w);
        assert(!restored && drains == 12 && !w->m_criticalOperationsLockCount);
    }
    for (auto* e : entries) {
        assert(e->getReferenceCount() == 1);
        e->removeReference();
    }
    for (auto& member : members) assert(member.getReferenceCount() == 1);
}
