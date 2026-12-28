#include <cassert>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <fnv_win32_hk_byte_array.inl>
#include <fnv_win32_island_viewer.h>
#include <fnv_win32_hk_context_view.h>
#include <fnv_win32_world_viewer.inl>
#include <fnv_win32_island_viewer.inl>
struct Handler;
static int arrows;
static void hkToiContactPointViewer_displayArrow(Handler* handler, hkVector4* from, hkVector4* dir,
                                                int color, int id, int tag) {
    assert((int)handler == 31 && color == int(0xffff0000u) && tag == 1);
    assert(from + 1 == dir && id != 0);
    ++arrows;
}
#include "methods.inl"

// Test boundaries only: neither rendering nor a complete simulation is started.
int hkProcess::GetOperationType() { assert(false); return -1; }
void hkpSimulationIslandViewer::postSimulationCallback(hkpWorld*) { assert(false); }
void hkpContactPointViewer::postSimulationCallback(hkpWorld*) { assert(false); }
void hkpConstraintViewer::postSimulationCallback(hkpWorld*) { assert(false); }
// This fixture starts empty worlds. Display and entity events must not run.
void hkpEntityListener::EntityAddedCallback(hkpEntity*) { assert(false); }
void hkpEntityListener::EntityRemovedCallback(hkpEntity*) { assert(false); }
void hkpEntityListener::EntityShapeSetCallback(hkpEntity*) { assert(false); }
void hkpEntityListener::entitySetMotionTypeCallback(hkpEntity*) { assert(false); }
void hkpEntityListener::EntityDeletionCallback(hkpEntity*) { assert(false); }
void hkpShapeDisplayViewer::EntityAddedCallback(hkpEntity*) { assert(false); }
void hkpShapeDisplayViewer::EntityRemovedCallback(hkpEntity*) { assert(false); }
void hkpShapeDisplayViewer::EntityRemovalCallback(hkpEntity*) { assert(false); }
void hkpShapeDisplayViewer::postSimulationCallback(hkpWorld*) { assert(false); }
void hkpShapeDisplayViewer::synchronizeTransforms(hkpWorld*) { assert(false); }
void hkpShapeDisplayViewer::synchronizeDisplay(int, hkpWorld*) { assert(false); }

struct TestContact : hkpContactPointViewer {
    explicit TestContact(void* contexts) : hkpContactPointViewer(contexts, nullptr) {}
    void vf03() override { assert(false); }
};
static_assert(sizeof(TestContact) == 0x34);

using namespace FnvPhysics;
struct WorldFixture {
    alignas(16) unsigned char storage[sizeof(hkpWorld)]{};
    hkArray<void*>* list;
    hkArray<void*>* entities;
    WorldFixture() {
        list = ::new (storage + offsetof(hkpWorld, m_worldPostSimulationListeners)) hkArray<void*>;
        entities = ::new (storage + offsetof(hkpWorld, m_entityListeners)) hkArray<void*>;
    }
    ~WorldFixture() { entities->~hkArray(); list->~hkArray(); }
    hkpWorld* get() { return reinterpret_cast<hkpWorld*>(storage); }
};

struct ContextFixture : hkReferencedObject {
    ProcessView process{};
    DeletionView deletion{};
    void* listeners[4]{};
    hkArray<hkpWorld*> worlds;
    char configs[12]{};
    hkArray<WorldObserver*> observers;
    static const char* __fastcall physics(void*) { return "Physics"; }
    static const char* __fastcall other(void*) { return "Other"; }
    using Query = const char* (__fastcall*)(void*);
    Query slot[2]{};
    ContextFixture(Query get) {
        slot[1] = get;
        process.table = slot;
        m_memSizeAndFlags = sizeof(*this);
    }
    hkProcessContext* entry() { return reinterpret_cast<hkProcessContext*>(&process); }
};
static_assert(offsetof(ContextFixture, observers) == 0x84);

struct Heap : bhkMemoryAllocator {
    void* shape = nullptr;
    void* expected[5]{};
    int released = 0;
    void* toi = nullptr;
    void* constraint = nullptr;
    void* array = nullptr;
    void* owner = nullptr;
    void* blocks[2]{};
    int releases = 0;
    void* contact = nullptr;
    int contactFrees = 0;
    void blockFree(void* p, int bytes) override {
        if (shape && p) {
            if (p == shape) {
                assert(bytes == 0x74 && released == 5);
                shape = nullptr;
            } else if (released < 5 && p == expected[released]) {
                assert(bytes == (released < 2 ? 16 : 64));
                ++released;
            }
        }
        if (p && p == constraint) {
            assert(bytes == 0x38 && !array);
            constraint = nullptr;
        }
        if (p && p == toi) {
            assert(bytes == 0x2c);
            toi = nullptr;
        }
        if (p && p == contact) {
            assert(bytes == sizeof(TestContact));
            ++contactFrees;
            contact = nullptr;
        }
        if (p && p == owner) {
            assert(bytes == 0x48 && releases == 2);
            owner = nullptr;
        }
        bhkMemoryAllocator::blockFree(p, bytes);
    }
    void bufFree(void* p, int bytes) override {
        if (p && p == array) {
            assert(bytes == 16 && constraint);
            array = nullptr;
        }
        if (p && (p == blocks[0] || p == blocks[1])) {
            assert(releases < 2 && blocks[releases] == p && bytes == 128);
            blocks[releases++] = nullptr;
        }
        bhkMemoryAllocator::bufFree(p, bytes);
    }
};

static void check(Heap& heap) {
    hkProcessFactory factory;
    DAT_01269cd0 = &factory;
    factory.RegisterProcess("Other", hkpSimulationIslandViewer_create);
    hkpSimulationIslandViewer_registerViewer();
    assert(DAT_01268fdc == 1);
    ContextFixture other(ContextFixture::other), physics(ContextFixture::physics), second(ContextFixture::physics);
    WorldFixture world, later;
    physics.worlds.pushBack(world.get());
    hkProcessContext* entries[] = {other.entry(), physics.entry(), second.entry()};
    hkProcessFactory::Contexts contexts(entries, 1, 3);
    auto* none = factory.CreateProcess(1, contexts);
    assert(none && other.getReferenceCount() == 1 && !other.observers.getSize());
    delete none;
    contexts.m_iElementCount = 3;
    hkProcess* process = factory.CreateProcess("Simulation Islands", contexts);
    auto* viewer = static_cast<hkpSimulationIslandViewer*>(process);
    assert(viewer && process->GetOperationType() == 1);
    assert(viewer->m_04 && viewer->m_05 && viewer->m_memSizeAndFlags == 0x48);
    assert(physics.getReferenceCount() == 2 && second.getReferenceCount() == 1);
    auto* observer = static_cast<WorldObserver*>(viewer);
    auto* listener = static_cast<hkpWorldPostSimulationListener*>(viewer);
    assert(physics.observers.getSize() == 1 && physics.observers[0] == observer);
    assert(world.list->getSize() == 1 && (*world.list)[0] == listener);
    observer->WorldAddedCallback(later.get());
    assert(later.list->getSize() == 1 && (*later.list)[0] == listener);
    observer->WorldRemovedCallback(later.get());
    assert(later.list->getSize() == 1 && !(*later.list)[0]);
    auto* remaining = static_cast<hkpSimulationIslandViewer*>(factory.CreateProcess(1, contexts));
    assert(physics.observers.getSize() == 2 && physics.getReferenceCount() == 3);
    assert(world.list->getSize() == 2);
    unsigned char byte, *commands = &byte;
    int count = 20;
    process->CollectProcessCommands(commands, count);
    assert(!commands && !count);
    process->m_outStream = 0;
    assert(!process->isActive());
    heap.owner = viewer;
    heap.blocks[0] = viewer->m_contA.m_pData = static_cast<Elem*>(heap.blockAlloc(128));
    heap.blocks[1] = viewer->m_contB.m_pData = static_cast<Elem*>(heap.blockAlloc(128));
    viewer->m_contA.m_iCapacity = 1;
    viewer->m_contB.m_iCapacity = 0x40000001;
    delete listener;
    assert(!heap.owner && heap.releases == 2);
    assert(physics.observers.getSize() == 1 && physics.observers[0] == remaining);
    assert(!(*world.list)[0] && (*world.list)[1] == static_cast<hkpWorldPostSimulationListener*>(remaining));
    assert(physics.getReferenceCount() == 2);
    delete static_cast<WorldObserver*>(remaining);
    assert(!physics.observers.getSize() && !(*world.list)[1] && physics.getReferenceCount() == 1);
    DAT_01269cd0 = nullptr;
}

static void checkContacts(Heap& heap) {
    for (int slot = 0; slot < 4; ++slot) {
        ContextFixture ctx(ContextFixture::physics);
        WorldFixture a, b;
        ctx.worlds.pushBack(a.get());
        ctx.worlds.pushBack(b.get());
        hkProcessContext* entry = ctx.entry();
        hkProcessFactory::Contexts contexts(&entry, 1, 1);
        auto* viewer = new TestContact(&contexts);
        heap.contact = viewer;
        hkProcess* process = viewer;
        WorldObserver* observer = viewer;
        hkpWorldPostSimulationListener* post = viewer;
        assert((char*)process == (char*)viewer + 8);
        assert((char*)observer == (char*)viewer + 0x20);
        assert((char*)post == (char*)viewer + 0x28);
        process->init();
        assert(ctx.getReferenceCount() == 2 && ctx.observers[0] == observer);
        assert((*a.list)[0] == post && (*b.list)[0] == post);
        switch (slot) {
        case 0: delete static_cast<hkpContactPointViewer*>(viewer); break;
        case 1: delete process; break;
        case 2: delete observer; break;
        case 3: delete post; break;
        }
        assert(!heap.contact && heap.contactFrees == slot + 1);
        assert(!(*a.list)[0] && !(*b.list)[0]);
        assert(!ctx.observers.getSize() && ctx.getReferenceCount() == 1);
    }
}

static void checkToi(Heap& heap) {
    hkProcessFactory factory;
    DAT_01269cd0 = &factory;
    factory.RegisterProcess("Other", hkpSimulationIslandViewer_create);
    hkpToiContactPointViewer_registerViewer();
    for (int slot = 0; slot < 4; ++slot) {
        ContextFixture ctx(ContextFixture::physics);
        WorldFixture a, b;
        auto contacts = [](WorldFixture& w) {
            return ::new (w.storage + offsetof(hkpWorld, m_contactListeners)) hkArray<void*>;
        };
        auto* first = contacts(a);
        auto* second = contacts(b);
        ctx.worlds.pushBack(a.get());
        ctx.worlds.pushBack(b.get());
        hkProcessContext* entry = ctx.entry();
        hkProcessFactory::Contexts contexts(&entry, 1, 1);
        auto* process = factory.CreateProcess("Contact Points (TOI)", contexts);
        assert(process && process->GetOperationType() == 1);
        auto* viewer = static_cast<hkpToiContactPointViewer*>(process);
        WorldObserver* observer = viewer;
        hkpContactListener* listener = viewer;
        assert((char*)process == (char*)viewer + 8 && (char*)observer == (char*)viewer + 0x20);
        assert((char*)listener == (char*)viewer + 0x28);
        heap.toi = viewer;
        assert(ctx.observers[0] == observer && ctx.getReferenceCount() == 2);
        assert(!first->getSize() && !second->getSize());
        process->init();
        assert((*first)[0] == listener && (*second)[0] == listener);
        process->m_displayHandler = 31;
        S00d68670_Entity entity{};
        S00d68670_ContactPoint point{};
        S00d68670_ContactPointEvent event{};
        event.m_apEntities[0] = &entity;
        event.m_vContactPoint = &point;
        arrows = 0;
        for (int kind : {-1, 0, 1}) {
            event.m_type = kind;
            listener->contact0(&event);
        }
        assert(arrows == 2);
        switch (slot) {
        case 0: delete viewer; break;
        case 1: delete process; break;
        case 2: delete observer; break;
        case 3: delete listener; break;
        }
        assert(!heap.toi && ctx.getReferenceCount() == 1 && !ctx.observers.getSize());
        assert(first->getSize() == 1 && !(*first)[0]);
        assert(second->getSize() == 1 && !(*second)[0]);
        first->~hkArray();
        second->~hkArray();
    }
    DAT_01269cd0 = nullptr;
}

static void checkConstraints(Heap& heap) {
    hkProcessFactory factory;
    DAT_01269cd0 = &factory;
    factory.RegisterProcess("Other", hkpSimulationIslandViewer_create);
    hkpConstraintViewer_registerViewer();
    for (int slot = 0; slot < 4; ++slot) {
        ContextFixture ctx(ContextFixture::physics);
        WorldFixture a, b;
        ctx.worlds.pushBack(a.get());
        hkProcessContext* entry = ctx.entry();
        hkProcessFactory::Contexts contexts(&entry, 1, 1);
        auto* process = factory.CreateProcess("Constraints", contexts);
        assert(process && process->GetOperationType() == 1);
        auto* viewer = static_cast<hkpConstraintViewer*>(process);
        WorldObserver* observer = viewer;
        hkpWorldPostSimulationListener* post = viewer;
        assert((char*)process == (char*)viewer + 8 && (char*)observer == (char*)viewer + 0x20);
        assert((char*)post == (char*)viewer + 0x28 && ctx.observers[0] == observer);
        assert(a.list->getSize() == 1 && (*a.list)[0] == post);
        process->init();
        assert(a.list->getSize() == 1);
        observer->WorldAddedCallback(b.get());
        assert((*b.list)[0] == post);
        observer->WorldRemovedCallback(b.get());
        assert(!(*b.list)[0]);
        heap.constraint = viewer;
        void* borrowed[4]{};
        auto& array = viewer->m_constraints;
        assert(!array.m_data && !array.getSize() && array.m_iCapacityState == int(0x80000000));
        int bytes = 16;
        if (slot & 1) {
            array.m_data = borrowed;
            array.m_iCapacityState = int(0x80000004);
        } else {
            heap.array = heap.bufAlloc(bytes);
            array.m_data = static_cast<void**>(heap.array);
            array.m_iCapacityState = 0x40000004;
        }
        switch (slot) {
        case 0: delete viewer; break;
        case 1: delete process; break;
        case 2: delete observer; break;
        case 3: delete post; break;
        }
        assert(!heap.constraint && !heap.array && !(*a.list)[0]);
        assert(ctx.getReferenceCount() == 1 && !ctx.observers.getSize());
    }
    DAT_01269cd0 = nullptr;
}

static const char* __fastcall optionsType(void*) { return "ShapeDisplayViewerOptions"; }
static void checkShapes(Heap& heap) {
    hkProcessFactory factory;
    DAT_01269cd0 = &factory;
    factory.RegisterProcess("First", hkpSimulationIslandViewer_create);
    hkpShapeDisplayViewer_registerViewer();
    assert(DAT_01268fe0 == 1);
    for (int slot = 0; slot < 5; ++slot) {
        WorldFixture first, second;
        ContextFixture ctx(ContextFixture::physics), options(optionsType);
        ctx.worlds.pushBack(first.get());
        hkProcessContext* entries[]{ctx.entry(), options.entry()};
        hkProcessFactory::Contexts contexts(entries, slot ? 2 : 1, 2);
        auto* proc = factory.CreateProcess("Shapes", contexts);
        assert(proc && proc->GetOperationType() == 1);
        auto* viewer = static_cast<hkpShapeDisplayViewer*>(proc);
        auto* observer = static_cast<WorldObserver*>(viewer);
        auto* entity = static_cast<hkpEntityListener*>(viewer);
        auto* post = static_cast<hkpWorldPostSimulationListener*>(viewer);
        assert((char*)proc == (char*)viewer + 8 && (char*)observer == (char*)viewer + 0x20);
        assert((char*)entity == (char*)viewer + 0x28 && (char*)post == (char*)viewer + 0x2c);
        assert(ctx.getReferenceCount() == 2 && ctx.observers[0] == observer);
        assert(viewer->getAllocatedSize() == 0x74 && viewer->getReferenceCount() == 1);
        assert(viewer->enabled == (slot == 0) && !viewer->rememberShapes && !viewer->instanceGeometry);
        assert(viewer->time == -1 && viewer->build && viewer->show && viewer->color && !viewer->overrideColor);
        assert(viewer->fixedColor == 0xff787878 && viewer->movingColor == 0xfff0f0f0);
        assert(viewer->worlds.getSize() == 0 && !first.entities->getSize());
        proc->init();
        observer->WorldAddedCallback(second.get());
        assert(viewer->worlds.getSize() == 2);
        assert((*first.entities)[0] == entity && (*second.entities)[0] == entity);
        assert((*first.list)[0] == post && (*second.list)[0] == post);
        heap.shape = viewer;
        heap.released = 0;
        heap.expected[0] = viewer->worlds[1];
        heap.expected[1] = viewer->worlds[0];
        int i = 2;
        for (auto* map : {&viewer->seen, &viewer->users, &viewer->geometry}) {
            assert(map->m_iPairCount == 7 && map->m_iValueAfterStandIn == 0);
            heap.expected[i++] = reinterpret_cast<void*>(map->m_uiStandInValue);
        }
        switch (slot) {
        case 0: delete viewer; break;
        case 1: delete proc; break;
        case 2: delete observer; break;
        case 3: delete entity; break;
        case 4: delete post; break;
        }
        assert(!heap.shape && !ctx.observers.getSize() && ctx.getReferenceCount() == 1);
        assert(!(*first.entities)[0] && !(*second.entities)[0]);
        assert(!(*first.list)[0] && !(*second.list)[0]);
    }
    DAT_01269cd0 = nullptr;
}

int main() {
    hkMemoryRouter router;
    Heap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    check(heap);
    checkContacts(heap);
    checkToi(heap);
    checkConstraints(heap);
    checkShapes(heap);
    hkMemoryRouter::replaceInstance(nullptr);
}
