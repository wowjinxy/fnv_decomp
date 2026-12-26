#include <cassert>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_services.h>
#include <hkReferencedObject.h>
#include <fnv_win32_hk_byte_array.inl>

// Exercise the production methods independently of world simulation startup.
class hkpWorld {
public:
    char prefix[0xbc];
    int m_isLocked = 0;
    char gap[0x11c - 0xc0];
    hkArray<void*> m_actionListeners, m_entityListeners, m_phantomListeners;
    hkArray<void*> m_constraintListeners, m_worldDeletionListeners;
    void lock();
    void unlock();
    void hkpWorld_addWorldDeletionListener(void*);
};
#include "context_methods.inl"
#include <fnv_win32_hk_world_listeners.inl>

using namespace FnvWorld;
using Operation = void(*)(hkpWorld*, void*);
static void check(hkpWorld& world, hkArray<void*>& entries, Operation add, Operation remove)
{
    int a, b;
    assert(entries.getSize() == 0);
    add(&world, &a);
    add(&world, &a);
    remove(&world, &a);
    assert(entries.getSize() == 2 && !entries[0] && entries[1] == &a);
    add(&world, &b);
    assert(entries.getSize() == 3 && !entries[0] && entries[2] == &b);
    remove(&world, &a);
    remove(&world, &b);
    assert(entries.getSize() == 3 && !entries[1] && !entries[2]);
}

static int order;
struct Observer {
    int id;
    void deleted(hkpWorld* world) {
        order = order * 10 + id;
        if (id == 2) removeWorldDeletionListener(world, this);
    }
};

int main()
{
    hkMemoryRouter router;
    bhkMemoryAllocator heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        hkpWorld world;
        world.lock();
        world.lock();
        assert(world.m_isLocked == 2);
        world.unlock();
        assert(world.m_isLocked == 1);
        world.unlock();
        assert(world.m_isLocked == 0);
        check(world, world.m_actionListeners, addActionListener, removeActionListener);
        check(world, world.m_entityListeners, addEntityListener, removeEntityListener);
        check(world, world.m_phantomListeners, addPhantomListener, removePhantomListener);
        check(world, world.m_constraintListeners, addConstraintListener, removeConstraintListener);
        auto& entries = world.m_worldDeletionListeners;
        check(world, entries, [](hkpWorld* w, void* p) { w->hkpWorld_addWorldDeletionListener(p); },
              removeWorldDeletionListener);
        Observer a{1}, b{2}, c{3};
        world.hkpWorld_addWorldDeletionListener(&a);
        world.hkpWorld_addWorldDeletionListener(&b);
        world.hkpWorld_addWorldDeletionListener(&c);
        NotifyWorld(entries, &Observer::deleted, &world);
        assert(order == 321 && entries.getSize() == 2 && entries[0] == &a && entries[1] == &c);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
