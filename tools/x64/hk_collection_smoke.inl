// Only the world, island and member inputs are offset fixtures. Systems,
// arrays, collection, debugger traversal and reference counting are native.
struct MemberFixture : hkReferencedObject {
    char pad08[8]{};
    void* shape = nullptr;
    char pad14[0xac - 0x14]{};
    hkpEntitySmallArraySerializeOverrideType master{};
};
static_assert(offsetof(MemberFixture, shape) == 0x10 && offsetof(MemberFixture, master) == 0xac);

struct RecordVisit {
    int* count;
    void note(void* entry) { assert(entry != nullptr); ++*count; }
};

static void collection()
{
    alignas(hkpWorld) unsigned char data[sizeof(hkpWorld)]{};
    auto* w = reinterpret_cast<hkpWorld*>(data);
    alignas(hkpSimulationIsland) unsigned char slots[3][sizeof(hkpSimulationIsland)]{};
    auto* fixed = reinterpret_cast<hkpSimulationIsland*>(slots[0]);
    auto* idle = reinterpret_cast<hkpSimulationIsland*>(slots[1]);
    auto* active = reinterpret_cast<hkpSimulationIsland*>(slots[2]);
    hkArray<hkpPhysicsSystem*> split;
    auto clear = [&] {
        for (int i = 0; i < split.getSize(); ++i) {
            assert(split[i]->getReferenceCount() == 1);
            split[i]->removeReference();
        }
        split.m_iElementCount = 0;
    };
    auto* one = w->getWorldAsOneSystem();
    assert(!one->m_active && !one->m_rigidBodies.getSize());
    one->removeReference();
    FnvWorld::collectSystems(w, split);
    assert(split.getSize() == 1 && split[0]->m_active);
    clear();

    MemberFixture members[8];
    for (auto& m : members) m.m_memSizeAndFlags = sizeof(MemberFixture);
    hkpEntity* entities[4];
    for (int i = 0; i < 4; ++i) entities[i] = reinterpret_cast<hkpEntity*>(&members[i]);
    fixed->entities = {entities, 1, 2};
    w->m_fixedIsland = fixed;
    FnvWorld::collectSystems(w, split);
    assert(split.getSize() == 2 && !split[0]->m_active && split[1]->m_active);
    assert(!split[0]->m_rigidBodies.getSize());
    clear();

    void* island[] = {idle, active};
    auto& moving = w->m_activeSimulationIslands;
    moving.m_data = island + 1;
    moving.m_iElementCount = 1;
    one = w->getWorldAsOneSystem();
    assert(one->m_active && !one->m_rigidBodies.getSize());
    one->removeReference();
    w->m_inactiveSimulationIslands.m_data = island;
    w->m_inactiveSimulationIslands.m_iElementCount = 1;
    fixed->entities.count = 2;
    idle->entities = {entities + 2, 1, 1};
    active->entities = {entities + 3, 1, 1};
    hkpAction* actions[] = {reinterpret_cast<hkpAction*>(&members[4]),
                            reinterpret_cast<hkpAction*>(&members[5])};
    active->actions = {actions, 1, 1};
    idle->actions = {actions + 1, 1, 1};
    fixed->actions = {actions, 2, 2};
    FnvWorld::Modifier contact{22}, valid{21}, inner{23, {}, &valid}, outer{25, {}, &inner};
    auto* joint = reinterpret_cast<hkpConstraintInstance*>(&members[6]);
    FnvWorld::Master records[] = {{joint, {}, &contact}, {joint, {}, &outer}};
    members[3].master = {records, 2, 2};
    members[2].master = {records + 1, 1, 1};
    FnvWorld::Border border{};
    hkpPhantom* phantoms[7];
    for (int i = 0; i < 6; ++i)
        border.sides[i] = phantoms[i] = reinterpret_cast<hkpPhantom*>(&members[i]);
    phantoms[6] = reinterpret_cast<hkpPhantom*>(&members[7]);
    w->m_phantoms.m_data = phantoms;
    w->m_phantoms.m_iElementCount = 7;
    w->m_broadPhaseBorder = &border;

    one = w->getWorldAsOneSystem();
    assert(one->m_active && one->m_rigidBodies.getSize() == 3);
    for (int i = 0; i < 3; ++i)
        assert(one->m_rigidBodies[i] == reinterpret_cast<hkpRigidBody*>(entities[i + 1]));
    assert(one->m_constraints.getSize() == 2 && one->m_constraints[0] == joint && one->m_constraints[1] == joint);
    assert(one->m_phantoms.getSize() == 1 && one->m_phantoms[0] == phantoms[6]);
    assert(one->m_actions.getSize() == 2 && one->m_actions[0] == actions[0] && one->m_actions[1] == actions[1]);
    assert(members[6].getReferenceCount() == 3);
    int visits = 0;
    RecordVisit sink{&visits};
    FnvPhysics::inspect(one, &RecordVisit::note, &sink, &sink, &sink, &sink);
    assert(visits == 8);
    for (auto& m : members) assert(m.getReferenceCount() == 1);

    members[0].shape = data;
    w->m_broadPhaseBorder = nullptr;
    FnvWorld::collectSystems(w, split);
    assert(split.getSize() == 2 && !split[0]->m_active && split[1]->m_active);
    assert(split[0]->m_rigidBodies.getSize() == 3 && split[1]->m_rigidBodies.getSize() == 1);
    assert(!split[0]->m_actions.getSize() && !split[0]->m_constraints.getSize() && !split[0]->m_phantoms.getSize());
    assert(split[1]->m_actions.getSize() == 2 && split[1]->m_constraints.getSize() == 2);
    assert(split[1]->m_phantoms.getSize() == 7);
    clear();
    for (auto& m : members) assert(m.getReferenceCount() == 1);
}
