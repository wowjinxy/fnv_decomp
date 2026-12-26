#include <cassert>
#include <cmath>
#include <xmmintrin.h>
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
class hkVisualDebugger;
#include <fnv_win32_hk_context_worlds.inl>
#include <fnv_win32_hk_inspection.inl>
using LocalM128 = __m128;
#include "world_copy.inl"
#include <fnv_win32_hk_snapshot_config.h>
#include <AutoMemContext.h>
#include <fnv_native_allocator.h>
int DAT_011afe5c = 3;
#include <fnv_win32_hk_game_config.inl>
#include "game_owner.inl"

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

// Record the inspection boundary, independently of the still-unlinked
// system snapshot and network debugger. Check order and receiver identity.
using namespace FnvPhysics;
static ContextView* active;
static hkVisualDebugger* expectedOwner;
static int changes;
static hkpWorld* seen[16];
static bool attached[16];
void ContextView::addForInspection(hkpWorld* w)
{
    assert(this == active && process.owner == expectedOwner && findWorld(w) >= 0);
    attached[changes] = true;
    seen[changes++] = w;
}
void ContextView::removeFromInspection(hkpWorld* w)
{
    assert(this == active && process.owner == expectedOwner && findWorld(w) >= 0);
    seen[changes++] = w;
}

// Test-only base of the observer fixture: no viewer or renderer is linked.
hkpPhysicsContextWorldListener::~hkpPhysicsContextWorldListener() throw() = default;
void hkpPhysicsContextWorldListener::WorldAddedCallback(hkpWorld*) { assert(false); }
void hkpPhysicsContextWorldListener::WorldRemovedCallback(hkpWorld*) { assert(false); }
struct Sink final : WorldObserver {
    Sink* extra = nullptr;
    int adds = 0, removes = 0;
    void WorldAddedCallback(hkpWorld* w) override {
        assert(active->findWorld(w) >= 0);
        assert(w->m_worldDeletionListeners[0] == &active->deletion);
        if (extra) active->addWorldAddedListener(extra);
        ++adds;
    }
    void WorldRemovedCallback(hkpWorld* w) override {
        assert(active->findWorld(w) >= 0 && !w->m_worldDeletionListeners[0]);
        ++removes;
    }
};

static void transitions()
{
    ContextView context{};
    active = &context;
    hkpWorld a, b, other;
    Sink first, second;
    first.extra = &second;
    context.addWorldAddedListener(&first);
    context.addWorldAddedListener(&first);
    context.addWorld(&a);
    context.addWorld(&a);
    context.addWorld(&b);
    context.removeWorld(&other);
    assert(changes == 2 && first.adds == 2 && second.adds == 2);
    assert(context.observers.getSize() == 2 && a.m_worldDeletionListeners.getSize() == 1);
    int token;
    expectedOwner = reinterpret_cast<hkVisualDebugger*>(&token);
    context.process.setOwner(expectedOwner);
    assert(changes == 4 && seen[2] == &a && seen[3] == &b);
    context.process.setOwner(expectedOwner);
    assert(changes == 8 && seen[4] == &a && seen[5] == &b && seen[6] == &a && seen[7] == &b);
    assert(!attached[4] && !attached[5] && attached[6] && attached[7]);
    context.process.setOwner(nullptr);
    assert(changes == 10 && seen[8] == &a && seen[9] == &b && !context.process.owner);
    assert(!attached[8] && !attached[9]);
    expectedOwner = nullptr;
    context.deletion.worldDeletedCallback(&a);
    assert(changes == 11 && context.findWorld(&b) == 0 && context.findWorld(&a) == -1);
    context.removeWorldAddedListener(&first);
    context.removeWorldAddedListener(&first);
    context.removeWorld(&b);
    assert(changes == 12 && first.removes == 1 && second.removes == 2 && !context.worlds.getSize());
    auto& heap = hkMemoryRouter::getInstance().heap();
    heap.bufFree(context.observers.m_data, context.observers.getCapacity() * sizeof(void*));
    heap.bufFree(context.worlds.m_data, context.worlds.getCapacity() * sizeof(void*));
}

// The real system constructor is tested in hk_system_smoke. Exercise traversal
// with the native allocator and reference-counted arrays, not a fake
// getWorldAsOneSystem provider.
static int events, drops;
struct Snapshot final : hkReferencedObject {
    hkArray<void*> m_rigidBodies, m_constraints, m_actions, m_phantoms;
    ~Snapshot() override { ++drops; }
};
struct Probe {
    int kind;
    virtual void record(void* item) {
        assert(*static_cast<int*>(item) / 10 == kind);
        events = events * 10 + *static_cast<int*>(item) % 10;
    }
};
static void inspection()
{
    Probe e, p, a, c;
    e.kind = 1; p.kind = 2; a.kind = 3; c.kind = 4;
    int values[] = {11,12,23,34,45};
    auto* sample = new Snapshot;
    sample->addReference();
    sample->m_rigidBodies.pushBack(&values[0]);
    sample->m_rigidBodies.pushBack(&values[1]);
    sample->m_phantoms.pushBack(&values[2]);
    sample->m_actions.pushBack(&values[3]);
    sample->m_constraints.pushBack(&values[4]);
    inspect(sample, &Probe::record, &e, &p, &a, &c);
    assert(events == 12345 && !drops && sample->getReferenceCount() == 1);
    sample->removeReference();
    assert(drops == 1);
    inspect(new Snapshot, &Probe::record, &e, &p, &a, &c);
    assert(events == 12345 && drops == 2);
}

static void configCopy()
{
    Src_00c91c50 src{};
    Dst_00c91c50 dst{};
    Sub_08 step{};
    Sub_78 collision{};
    Sub_78_70 properties{};
    Sub_80 dispatcher{};
    src.p08 = &step;
    src.p78 = &collision;
    collision.p70 = &properties;
    src.p80 = &dispatcher;
    src.f_cc = 11;
    src.f_d0 = 22;
    src.f_308 = 9;
    src.b_340 = 5;
    dst.pad94[0] = 77;
    auto* token = new Snapshot;
    src.p7c.m_p = src.p84.m_p = src.p50.m_p = token;
    alignas(16) unsigned char storage[sizeof(SnapshotConfig) + 16]{};
    storage[4] = 37;
    storage[sizeof(SnapshotConfig)] = 0x72;
    auto* cfg = ::new (storage) SnapshotConfig;
    assert(cfg->m_memSizeAndFlags == 37 && cfg->getReferenceCount() == 1);
    assert(cfg->m_gravity.y == -9.8f && cfg->m_collisionFilter == nullptr);
    FnvWorld::copyConfiguration(reinterpret_cast<hkpWorld*>(&src), cfg);
    assert(token->getReferenceCount() == 4);
    cfg->~SnapshotConfig();
    assert(token->getReferenceCount() == 1 && storage[sizeof(SnapshotConfig)] == 0x72);
    auto copy = [&] {
        FnvWorld::copyConfiguration(reinterpret_cast<hkpWorld*>(&src), reinterpret_cast<hkpWorldCinfo*>(&dst));
    };
    copy();
    assert(dst.b_28 == 3 && !dst.b_29 && dst.b_74 == 5);
    assert(dst.f_90 == 22 && dst.pad94[0] == 77 && dst.f_88 == 3);
    assert(token->getReferenceCount() == 4);
    int border[14]{};
    border[12] = 2;
    border[13] = 1;
    src.p_1bc = border;
    copy();
    assert(dst.b_28 == 2 && dst.b_29 == 1 && token->getReferenceCount() == 4);
    src.p7c.m_p = src.p84.m_p = src.p50.m_p = nullptr;
    copy();
    assert(!dst.p58.m_p && !dst.p5c.m_p && !dst.p6c.m_p && token->getReferenceCount() == 1);
    token->removeReference();
}

static int queries;
static hkpWorld* testWorld;
hkpWorld* C687B0Owner::GetWorld()
{
    assert(FnvMemory::Context() == 0x10 && m_pkListener);
    ++queries;
    return testWorld;
}

static void gameConfig()
{
    static_assert(offsetof(C687B0Owner, m_pkListener) == 12);
    // Exercise the inactive path, which must never dispatch through the vtable.
    C687B0Owner instance{};
    auto* owner = &instance;
    bool created = false;
    int before = FnvMemory::Context();
    g_01267b34.uValue.f = .0125f;
    DAT_011afe5c = 2;
    auto* handle = owner->GetOrCreateListener(&created);
    assert(created && handle && FnvMemory::Context() == before && queries == 0);
    auto* info = reinterpret_cast<GameWorldConfig*>(reinterpret_cast<char*>(handle) - 0xf0);
    assert(info->m_memSizeAndFlags == 0xf0 && info->getReferenceCount() == 1);
    assert(info->m_gravity.y == 0 && info->m_gravity.z == -98.10000610351562f);
    assert(info->m_expectedMinPsiDeltaTime == .0125f && info->m_simulationType == 2);
    assert(info->m_collisionTolerance == .1f && info->m_broadPhaseBorderBehaviour == 3);
    g_01267b34.uValue.f = .05f;
    assert(owner->GetOrCreateListener(&created) == handle && !created);
    assert(info->m_expectedMinPsiDeltaTime == .0125f && FnvMemory::Context() == before);
    info->removeReference();
    owner->m_pkActive = owner;
    owner->m_pkListener = nullptr;
    handle = owner->GetOrCreateListener(&created);
    assert(created && queries == 1 && FnvMemory::Context() == before);
    info = reinterpret_cast<GameWorldConfig*>(reinterpret_cast<char*>(handle) - 0xf0);
    assert(info->m_expectedMinPsiDeltaTime == .05f);
    info->removeReference();
    owner->m_pkListener = nullptr;
    Src_00c91c50 src{};
    Sub_08 step{};
    Sub_78 collision{};
    Sub_78_70 properties{};
    Sub_80 dispatcher{};
    src.p08 = &step;
    src.p78 = &collision;
    collision.p70 = &properties;
    src.p80 = &dispatcher;
    dispatcher.f1e44 = .075f;
    testWorld = reinterpret_cast<hkpWorld*>(&src);
    handle = owner->GetOrCreateListener(&created);
    info = reinterpret_cast<GameWorldConfig*>(reinterpret_cast<char*>(handle) - 0xf0);
    assert(created && queries == 2 && info->m_expectedMinPsiDeltaTime == .075f);
    assert(owner->GetOrCreateListener(&created) == handle && !created && queries == 2);
    info->removeReference();
    testWorld = nullptr;
}

int main()
{
    hkMemoryRouter router;
    bhkMemoryAllocator heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    transitions();
    inspection();
    configCopy();
    gameConfig();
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
