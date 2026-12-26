#include <cassert>
#include <initializer_list>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkMemoryRouter.h>
#include <hkpAction.h>
#include <hkpConstraintInstance.h>
#include <hkpPhysicsSystem.h>
#include <system_arrays.inl>
#include <fnv_win32_hk_system.inl>
#include <fnv_win32_hk_contacts.h>
#include <hkpPhysicsData.h>
#include <fnv_win32_hk_config_copy.h>
#include <fnv_win32_hk_collection.inl>
#include <fnv_win32_hk_inspection.inl>
#include <fnv_win32_hk_populate.inl>
#include <original_aggregate_initializers_o2.h>
#include <fnv_win32_hk_system_info.inl>
#include <contact_info.inl>

struct Heap : bhkMemoryAllocator {
    int systems = 0, contacts = 0, entries = 0;
    void blockFree(void* p, int bytes) override {
        if (bytes == 0x44) ++systems;
        if (bytes == 0x50) ++contacts;
        if (bytes == 0x140) ++entries;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

// Test doubles only for the objects referenced by the system. Each has an
// independently arranged vtable so incorrect clone dispatch hits a trap.
static int order;
struct Token : hkReferencedObject {
    int id;
    explicit Token(int n) : id(n) {}
    ~Token() override { if (id) order = order * 10 + id; }
};
struct Body : hkReferencedObject {
    int id;
    explicit Body(int n) : id(n) {}
    virtual void trap3() { assert(false); }
    virtual void trap4() { assert(false); }
    virtual void trap5() { assert(false); }
    virtual Body* duplicate() const { return new Body(id + 10); }
};
struct Phantom : hkReferencedObject {
    virtual void trap3() { assert(false); }
    virtual void trap4() { assert(false); }
    virtual void trap5() { assert(false); }
    virtual void trap6() { assert(false); }
    virtual void trap7() { assert(false); }
    virtual void trap8() { assert(false); }
    virtual void trap9() { assert(false); }
    virtual void trap10() { assert(false); }
    virtual Phantom* duplicate() const { return new Phantom; }
};
struct Action : hkReferencedObject {
    hkpEntity* entity;
    hkpPhantom* phantom;
    Action(hkpEntity* e, hkpPhantom* p) : entity(e), phantom(p) {}
    virtual void trap3() { assert(false); }
    virtual void entities(hkArray<hkpEntity*>& a) { a.setSize(1); a[0] = entity; }
    virtual void phantoms(hkArray<hkpPhantom*>& a) { a.setSize(1); a[0] = phantom; }
    virtual void trap6() { assert(false); }
    virtual Action* duplicate(const hkArray<hkpEntity*>& e, const hkArray<hkpPhantom*>& p) const {
        assert(e.getSize() == 1 && p.getSize() == 1);
        return new Action(e[0], p[0]);
    }
};

struct Joint : hkReferencedObject {
    int pad[3];
    hkpEntity* endpoints[2];
    Joint(hkpEntity* a, hkpEntity* b) : endpoints{a,b} {}
};
static_assert(offsetof(Joint, endpoints) == 0x14);
static hkpEntity* world = reinterpret_cast<hkpEntity*>(1);
hkBool hkpConstraintInstance::isConstrainedToWorld() const throw() { return hkBool(m_entities[1] == world); }
hkpConstraintInstance* hkpConstraintInstance::clone_00cf3fa0(hkpEntity* a, hkpEntity* b, int mode) const throw()
{
    assert(mode == 0 && (m_entities[1] == world) == !b);
    return reinterpret_cast<hkpConstraintInstance*>(new Joint(a, b));
}

static void lifecycle(hkpPhysicsSystem* sys)
{
    assert(!sys->hasContacts() && sys->m_active && !sys->m_userData);
    assert(sys->m_memSizeAndFlags == 0x44 && sys->getReferenceCount() == 1);
    sys->AddShape(nullptr);
    sys->hkpPhysicsSystem_addPhantom(nullptr);
    sys->hkpPhysicsSystem_addConstraint(nullptr);
    sys->hkpPhysicsSystem_addAction(nullptr);
    assert(!sys->m_rigidBodies.getSize() && !sys->m_phantoms.getSize());
    assert(!sys->m_constraints.getSize() && !sys->m_actions.getSize());
    auto* token = new Token(1);
    auto* body = reinterpret_cast<hkpRigidBody*>(token);
    sys->AddShape(body);
    sys->AddShape(reinterpret_cast<hkpRigidBody*>(new Token(0)));
    sys->AddShape(body);
    assert(token->getReferenceCount() == 3);
    auto* middle = reinterpret_cast<Token*>(sys->m_rigidBodies[1]);
    middle->removeReference();
    sys->hkpPhysicsSystem_removeRigidBody(1);
    assert(sys->m_rigidBodies[1] == body);
    sys->hkpPhysicsSystem_removeRigidBody(1);
    assert(token->getReferenceCount() == 2);
    token->removeReference();
    Token *p = new Token(2), *c = new Token(3), *a = new Token(4);
    sys->hkpPhysicsSystem_addPhantom(p);
    sys->hkpPhysicsSystem_addAction(reinterpret_cast<hkpAction*>(a));
    sys->hkpPhysicsSystem_addConstraint(reinterpret_cast<hkpConstraintInstance*>(c));
    p->removeReference();
    c->removeReference();
    a->removeReference();
    auto* buffer = sys->m_rigidBodies.m_data;
    sys->removeAll();
    sys->removeAll();
    assert(order == 1234 && sys->m_rigidBodies.m_data == buffer);
}

static void duplicate(hkpPhysicsSystem* sys)
{
    sys->m_active = false;
    sys->m_userData = 17;
    sys->m_name = "source";
    sys->m_rigidBodies.setSize(2);
    sys->m_rigidBodies[0] = reinterpret_cast<hkpRigidBody*>(new Body(1));
    sys->m_rigidBodies[1] = reinterpret_cast<hkpRigidBody*>(new Body(2));
    sys->m_phantoms.setSize(1);
    sys->m_phantoms[0] = reinterpret_cast<hkpPhantom*>(new Phantom);
    auto* a = reinterpret_cast<hkpEntity*>(sys->m_rigidBodies[1]);
    auto* b = reinterpret_cast<hkpEntity*>(sys->m_rigidBodies[0]);
    sys->m_actions.setSize(2);
    sys->m_actions[0] = nullptr;
    sys->m_actions[1] = reinterpret_cast<hkpAction*>(new Action(a, sys->m_phantoms[0]));
    sys->m_constraints.setSize(2);
    sys->m_constraints[0] = reinterpret_cast<hkpConstraintInstance*>(new Joint(a, b));
    sys->m_constraints[1] = reinterpret_cast<hkpConstraintInstance*>(new Joint(b, world));
    auto* copy = sys->clone();
    assert(copy != sys && !copy->m_active && copy->m_userData == 17);
    assert(!strcmp(copy->m_name.cString(), "source") && copy->m_name.cString() != sys->m_name.cString());
    auto* x = reinterpret_cast<hkpEntity*>(copy->m_rigidBodies[1]);
    auto* y = reinterpret_cast<hkpEntity*>(copy->m_rigidBodies[0]);
    assert(reinterpret_cast<Body*>(x)->id == 12 && reinterpret_cast<Body*>(y)->id == 11);
    assert(copy->m_constraints[0]->m_entities[0] == x && copy->m_constraints[0]->m_entities[1] == y);
    assert(copy->m_constraints[1]->m_entities[0] == y && !copy->m_constraints[1]->m_entities[1]);
    auto* action = reinterpret_cast<Action*>(copy->m_actions[1]);
    assert(!copy->m_actions[0] && action->entity == x);
    assert(action->phantom == copy->m_phantoms[0] && action->phantom != sys->m_phantoms[0]);
    copy->hkpPhysicsSystem_removePhantom(0);
    copy->hkpPhysicsSystem_removeAction(1);
    copy->hkpPhysicsSystem_removeConstraint(0);
    copy->removeReference();
}

#include "hk_collection_smoke.inl"
#include "hk_contact_load_smoke.inl"

#include "fnv_win32_hk_collision_entry.h"

// Only observe the configuration and single-record serializer boundaries.
// The latter has its own decoder and payload tests in test_hk_entry.py.
static int copied, collected;
static unsigned char* expected[7];
static void** inactiveSlot;
void FnvWorld::copyConfiguration(hkpWorld* source, hkpWorldCinfo* config)
{
    assert(source && config);
    ++copied;
}
int __cdecl hkpSaveContactPointsUtil_serializeCollisionEntry(
    void* options, S_00dcdd80_Item* entry, int input, hkpSerializedAgentNnEntry* saved)
{
    auto* opt = static_cast<ContactSaveInput*>(options);
    assert(!opt->flag && !opt->bodyId && input == 1234);
    assert(collected < 7 && reinterpret_cast<unsigned char*>(entry) == expected[collected]);
    assert(saved->m_memSizeAndFlags == 0x140 && saved->getReferenceCount() == 1);
    if (!collected) *inactiveSlot = nullptr; // the island pointers must already be copied
    saved->m_agentType = ++collected;
    return collected == 2;
}
#include "fnv_win32_hk_contact_save.inl"

static void contactSnapshot(Heap& heap)
{
    alignas(hkpWorld) unsigned char data[sizeof(hkpWorld)]{};
    auto* source = reinterpret_cast<hkpWorld*>(data);
    source->m_collisionInput = reinterpret_cast<void*>(1234);
    alignas(hkpSimulationIsland) unsigned char slots[2][sizeof(hkpSimulationIsland)]{};
    auto* active = reinterpret_cast<hkpSimulationIsland*>(slots[0]);
    auto* idle = reinterpret_cast<hkpSimulationIsland*>(slots[1]);
    void* islands[] = {active, idle};
    inactiveSlot = &islands[1];
    alignas(16) unsigned char bytes[3][512]{};
    hkpAgentNnSector* sectors[3];
    for (int i = 0; i < 3; ++i)
        sectors[i] = reinterpret_cast<hkpAgentNnSector*>(bytes[i]);
    active->sectors.data = sectors;
    active->sectors.count = 2;
    active->bytesUsedInLastSector = 96;
    idle->sectors.data = sectors + 2;
    idle->sectors.count = 1;
    idle->bytesUsedInLastSector = 64;
    for (int i = 0; i < 4; ++i) expected[i] = bytes[0] + 128*i;
    expected[4] = bytes[1];
    expected[5] = bytes[1] + 32;
    expected[6] = bytes[2];
    for (int i = 0; i < 7; ++i) expected[i][3] = i < 4 ? 128 : (i == 4 ? 32 : 64);

    int before = heap.entries;
    {
        hkpPhysicsData snapshot;
        snapshot.populateFromWorld(source, 0);
        auto* config = snapshot.m_worldCinfo;
        assert(config && copied == 1 && !collected && snapshot.m_systems.getSize() == 1);
        source->m_activeSimulationIslands.m_data = islands;
        source->m_activeSimulationIslands.m_iElementCount = 1;
        source->m_inactiveSimulationIslands.m_data = inactiveSlot;
        source->m_inactiveSimulationIslands.m_iElementCount = 1;
        snapshot.populateFromWorld(source, 1);
        assert(snapshot.m_worldCinfo == config && copied == 2 && collected == 7);
        assert(snapshot.m_systems.getSize() == 4 && !snapshot.m_systems[1]->hasContacts());
        auto* last = static_cast<hkpPhysicsSystemWithContacts*>(snapshot.m_systems[3]);
        assert(last->hasContacts() && !last->m_active && last->getReferenceCount() == 1);
        assert(last->m_memSizeAndFlags == 0x50 && heap.entries == before + 1);
        last->addContact(nullptr);
        assert(last->m_contacts.getSize() == 6);
        for (int i = 0; i < 6; ++i) {
            auto* saved = last->m_contacts[i];
            assert(saved->m_agentType == (i ? i + 2 : 1) && saved->getReferenceCount() == 1);
        }
    }
    assert(heap.entries == before + 7);
}

template<class T>
static void registration(const Agg6& info, const char* name, bool contacts)
{
    assert(!strcmp(static_cast<const char*>(info.e[0]), name));
    assert(info.e[4] == &typeid(T) && reinterpret_cast<size_t>(info.e[5]) == sizeof(T));
    auto finish = reinterpret_cast<void(__cdecl*)(void*, int)>(info.e[1]);
    auto clean = reinterpret_cast<void(__cdecl*)(void*)>(info.e[2]);
    finish(nullptr, 1);
    for (int flag : {0, 1}) {
        alignas(16) unsigned char bytes[sizeof(T)];
        memset(bytes, 0x5a, sizeof(bytes));
        finish(bytes, flag);
        auto* obj = reinterpret_cast<T*>(bytes);
        assert(*reinterpret_cast<void**>(bytes) == info.e[3] && bool(obj->hasContacts()) == contacts);
        for (size_t i = sizeof(void*); i < sizeof(bytes); ++i)
            assert(bytes[i] == 0x5a);
        // Reinitialize the raw fixture with valid non-owning array headers.
        memset(bytes, 0, sizeof(bytes));
        for (int i : {0x10, 0x1c, 0x28, 0x34, 0x4c})
            if (i < sizeof(bytes)) bytes[i+3] = 0x80;
        finish(bytes, flag);
        clean(bytes);
    }
}

int main()
{
    hkMemoryRouter router;
    Heap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    registration<hkpPhysicsSystem>(g_01269b58, "hkpPhysicsSystem", false);
    registration<hkpPhysicsSystemWithContacts>(g_0126d2e0, "hkpPhysicsSystemWithContacts", true);
    auto* sys = new hkpPhysicsSystem;
    lifecycle(sys);
    duplicate(sys);
    sys->removeReference();
    hkpPhysicsSystem* withContacts = new hkpPhysicsSystemWithContacts;
    assert(withContacts->hasContacts() && !withContacts->clone());
    withContacts->removeReference();
    assert(heap.systems == 2 && heap.contacts == 1);
    collection();
    contactSnapshot(heap);
    contactLoad();
    hkMemoryRouter::replaceInstance(nullptr);
}
