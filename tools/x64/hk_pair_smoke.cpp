#include <cassert>
#include <cstring>
#include "fnv_win32_hk_pair_remove.inl"
#include "fnv_win32_hk_pair_lookup.inl"
#include "pair_lookup.inl"

template<class T>
struct Fixture {
    alignas(T) unsigned char bytes[sizeof(T)]{};
    T* ptr() { return reinterpret_cast<T*>(bytes); }
};

static int sequence;
static hkpAgentNnEntry agent{};
static hkpSimulationIsland* expected;
struct Manager {
    virtual void v0() { assert(false); }
    virtual void v1() { assert(false); }
    virtual void v2() { assert(false); }
    virtual void v3() { assert(false); }
    virtual void v4() { assert(false); }
    virtual void v5() { assert(false); }
    virtual void v6() { assert(false); }
    virtual void v7() { assert(false); }
    virtual void v8() { assert(false); }
    virtual void cleanup() { sequence = sequence * 10 + 3; }
};
struct Simulation : Manager {
    virtual void events(hkpAgentNnEntry* e) { assert(!sequence && e == &agent); sequence = 1; }
};

// Observe the destroy boundary. The real sector owner is allowed to overwrite
// the removed record, including its manager pointer.
void __cdecl hkAgentNnMachine_DestroyAgent(void* track, hkpAgentNnEntry* e,
                                           hkpCollisionDispatcher* dispatcher, void* island)
{
    assert(island == expected && track == &expected->bytesUsedInLastSector);
    assert(dispatcher == expected->m_pOwningWorld->m_collisionDispatcher && e == &agent);
    sequence = sequence * 10 + 2;
    e->m_contactMgr = nullptr;
}

int main()
{
    Fixture<hkpEntity> bodies[2];
    auto* a = &bodies[0].ptr()->m_kCollidable;
    auto* b = &bodies[1].ptr()->m_kCollidable;
    hkpLinkedCollidable::CollisionKeyEntry first[3]{}, second[3]{};
    auto* key = reinterpret_cast<NarrowPhaseAgentEntry*>(&agent);
    first[1] = { key, b };
    first[2] = { nullptr, b };
    second[0] = { key, a };
    a->m_collisionEntries.m_data = reinterpret_cast<char*>(first);
    b->m_collisionEntries.m_data = reinterpret_cast<char*>(second);
    assert(!FindEntryValue(a, b));
    auto& array = a->getCollisionEntriesDeterministicUnchecked();
    assert(static_cast<const void*>(&array) == &a->m_collisionEntries && array.m_data == first);
    a->m_collisionEntries.m_iElementCount = 3;
    b->m_collisionEntries.m_iElementCount = 3;
    assert(FindEntryValue(a, b) == &agent && array.getSize() == 3);
    first[1].m_pAgentEntry = nullptr;
    assert(!FindEntryValue(a, b) && FindEntryValue(b, a) == &agent);
    b->m_collisionEntries.m_iElementCount = 1;
    assert(FindEntryValue(a, b) == &agent);
    second[0].m_pCollidable = nullptr;
    assert(!FindEntryValue(a, b));

    Fixture<hkpSimulationIsland> islands[2];
    auto* left = islands[0].ptr();
    auto* right = islands[1].ptr();
    assert(PickIslandByValue(&agent, left, right) == right);
    alignas(16) char span[1025];
    hkpAgentNnSector* sectors[] = {reinterpret_cast<hkpAgentNnSector*>(span),
                                    reinterpret_cast<hkpAgentNnSector*>(span + 512)};
    left->sectors.data = sectors;
    left->sectors.count = 2;
    left->bytesUsedInLastSector = 1;
    right->sectors.data = sectors;
    right->sectors.count = 2;
    assert(PickIslandByValue(span, left, right) == left);
    assert(PickIslandByValue(span + 1023, left, right) == left);
    assert(PickIslandByValue(span + 1024, left, right) == right);
    right->sectors.count = 1;
    assert(PickIslandByValue(span + 511, left, right) == right);
    assert(PickIslandByValue(span + 512, left, right) == left);
    sectors[0] = reinterpret_cast<hkpAgentNnSector*>(0xffffff00u);
    assert(PickIslandByValue(reinterpret_cast<void*>(0xffffff01u), left, right) == left);

    Fixture<hkpWorld> worlds[2];
    Simulation sim;
    Manager manager;
    a->m_ownerOffset = b->m_ownerOffset = -16;
    agent.m_collidable[0] = a;
    agent.m_collidable[1] = b;
    left->m_pOwningWorld = worlds[0].ptr();
    right->m_pOwningWorld = worlds[1].ptr();
    worlds[0].ptr()->m_simulation = reinterpret_cast<hkpSimulation*>(&sim);
    worlds[0].ptr()->m_collisionDispatcher = a;
    worlds[1].ptr()->m_collisionDispatcher = b;
    sectors[0] = reinterpret_cast<hkpAgentNnSector*>(&agent);
    for (int mode = 0; mode < 4; ++mode) {
        bodies[0].ptr()->m_simulationIsland = left;
        bodies[1].ptr()->m_simulationIsland = mode ? right : left;
        bodies[0].bytes[0xe8] = mode == 1 ? 5 : 1;
        bodies[1].bytes[0xe8] = mode == 2 ? 5 : 1;
        left->flags25 = right->flags25 = 0x82;
        sequence = 0;
        expected = mode == 1 || mode == 3 ? right : left;
        agent.m_contactMgr = reinterpret_cast<hkpContactMgr*>(&manager);
        if (mode == 3) hkpWorldAgentUtil_removeAgentAndItsToiEvents(&agent);
        else hkpWorldAgentUtil_removeAgent(&agent);
        assert(sequence == (mode == 3 ? 123 : 23));
        assert(left->flags25 == (!mode || mode == 3 ? 0x81 : 0x82));
        assert(right->flags25 == (mode == 3 ? 0x81 : 0x82));
    }
}
