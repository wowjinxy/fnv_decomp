#include <cassert>
#include <cstring>
#include <fnv_win32_hk_pending.h>

// Observe the queue entry points in isolation. The test must not run
// arbitrary physics operations or construct a live world.
struct Pending {
    void DrainPendingPhysicsOperations();
};
namespace fnv_00cf7ae0 {
struct S_00cf7ae0 {
    void hkpWorldOperationQueue_executeAllPendingBodyOperations();
};
}
#include <fnv_win32_hk_pending.inl>

static hkpWorld* world;
static int calls;

void Pending::DrainPendingPhysicsOperations()
{
    assert(world->m_pendingOperations == this);
    assert(world->m_pendingOperationsCount == 0);
    assert(world->m_pendingBodyOperationsCount == 17);
    world->m_pendingOperationsCount = 33;
    calls = calls * 10 + 1;
}

void fnv_00cf7ae0::S_00cf7ae0::hkpWorldOperationQueue_executeAllPendingBodyOperations()
{
    assert(world->m_pendingOperations == this);
    assert(world->m_pendingOperationsCount == 33);
    assert(world->m_pendingBodyOperationsCount == 0);
    world->m_pendingBodyOperationsCount = 42;
    calls = calls * 10 + 2;
}

int main()
{
    alignas(hkpWorld) unsigned char bytes[sizeof(hkpWorld)];
    unsigned char expected[sizeof(bytes)];
    world = reinterpret_cast<hkpWorld*>(bytes);
    for (int publicCalls = 0; publicCalls <= 1; ++publicCalls) {
        memset(bytes, 0xa5, sizeof(bytes));
        Pending queue;
        fnv_00cf7ae0::S_00cf7ae0 bodyQueue;
        calls = 0;
        world->m_pendingOperations = &queue;
        world->m_pendingOperationsCount = 5;
        world->m_pendingBodyOperationsCount = 17;
        memcpy(expected, bytes, sizeof(bytes));
        if (publicCalls) world->FUN_00c91120();
        else FnvContactWorldDispatch::operations(world);
        assert(calls == 1 && world->m_pendingOperationsCount == 33);
        world->m_pendingOperations = &bodyQueue;
        if (publicCalls) world->UpdateFields_00c91140();
        else FnvContactWorldDispatch::bodies(world);
        assert(calls == 12 && world->m_pendingBodyOperationsCount == 42);
        assert(world->m_pendingOperations == &bodyQueue && world->m_pendingOperationsCount == 33);
        assert(!memcmp(expected, bytes, 0x88));
        assert(!memcmp(expected + 0x94, bytes + 0x94, sizeof(bytes) - 0x94));
    }
}
