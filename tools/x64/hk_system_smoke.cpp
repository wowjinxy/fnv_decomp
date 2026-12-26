#include <cassert>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkMemoryRouter.h>
#include <hkpAction.h>
#include <hkpConstraintInstance.h>
#include <hkpPhysicsSystem.h>
#include <system_arrays.inl>
#include <fnv_win32_hk_system.inl>
#include <system_contacts.inl>
#include <fnv_win32_hk_collection.inl>
#include <fnv_win32_hk_inspection.inl>

struct Heap : bhkMemoryAllocator {
    int systems = 0, contacts = 0;
    void blockFree(void* p, int bytes) override {
        if (bytes == 0x44) ++systems;
        if (bytes == 0x50) ++contacts;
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

int main()
{
    hkMemoryRouter router;
    Heap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    auto* sys = new hkpPhysicsSystem;
    lifecycle(sys);
    duplicate(sys);
    sys->removeReference();
    hkpPhysicsSystem* withContacts = new hkpPhysicsSystemWithContacts;
    assert(withContacts->hasContacts() && !withContacts->clone());
    withContacts->removeReference();
    assert(heap.systems == 2 && heap.contacts == 1);
    collection();
    hkMemoryRouter::replaceInstance(nullptr);
}
