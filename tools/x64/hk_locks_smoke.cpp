#include <cassert>
#include <cstdlib>
#include <cstring>
#include <new>
#include <thread>
#include <fnv_win32_hk_lock.h>
#include <fnv_native_havok_memory.h>
#include "hkMemoryRouter.h"
#include "hkCriticalSectionLock.h"
#include "hkMultiThreadCheck.h"
#include "hkpBroadPhase.h"
#include "hkpWorld.h"
#include "fnv_native_havok_ref.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall TryEnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
#include "checks.inl"

struct RecordingHeap : bhkMemoryAllocator {
    unsigned before = 0x12345678;
    alignas(4) unsigned char storage[24];
    unsigned after = 0x87654321;
    bool fail = false, live = false;
    int requests = 0, frees = 0;
    void* blockAlloc(int bytes) override {
        assert(!live && bytes == 24);
        ++requests;
        if (fail) return nullptr;
        live = true;
        return storage;
    }
    void blockFree(void* p, int bytes) override {
        assert(live && p == storage && bytes == 24);
        assert(before == 0x12345678 && after == 0x87654321);
        ++frees;
        live = false;
    }
};

static bool fromOtherThread(void* lock) {
    bool acquired = false;
    std::thread other([&] {
        acquired = TryEnterCriticalSection(lock) != 0;
        if (acquired) LeaveCriticalSection(lock);
    });
    other.join();
    return acquired;
}

static void testWorldLock() {
    alignas(hkpWorld) unsigned char bytes[sizeof(hkpWorld)]{};
    auto* world = reinterpret_cast<hkpWorld*>(bytes);
    world->lockIslandConstraints(nullptr);
    world->unlockIslandConstraints(nullptr);
    world->lockIslandForConstraintUpdate(nullptr);
    world->unlockIslandForConstraintUpdate(nullptr);
    auto* cs = FnvHavok::CreateWorldLock(4000);
    world->m_modifyConstraintCriticalSection = cs;
    world->lockIslandConstraints(nullptr);
    assert(!fromOtherThread(cs));
    world->lockIslandForConstraintUpdate(nullptr);
    world->unlockIslandConstraints(nullptr);
    assert(!fromOtherThread(cs));
    world->unlockIslandForConstraintUpdate(nullptr);
    assert(fromOtherThread(cs));
    world->lockIslandForConstraintUpdate(nullptr);
    assert(!fromOtherThread(cs));
    world->unlockIslandForConstraintUpdate(nullptr);
    assert(fromOtherThread(cs));
    FnvHavok::DestroyWorldLock(cs);
}

static void testLock(unsigned spin) {
    FnvHkLock lock(spin);
    lock.enter();
    lock.enter();
    assert(!fromOtherThread(&lock));
    lock.leave();
    assert(!fromOtherThread(&lock));
    lock.leave();
    assert(fromOtherThread(&lock));
    lock.close();
}

struct TestBroadPhase final : hkpBroadPhase {
#include "collision_traps.inl"
    unsigned guard = 0xa1b2c3d4;
};

static void testBroadPhase() {
    RecordingHeap heap;
    hkMemoryRouter::getInstance().setHeap(&heap);
    {
        TestBroadPhase phase;
        auto& check = phase.m_kMultiThreadCheck;
        check.marks = 0xa55a;
        assert(!phase.m_lock && check.count == 0x8000);
        heap.fail = true;
        phase.enableMultiThreading(10000);
        assert(!phase.m_lock && !check.count && check.marks == 0xa55a);
        heap.fail = false;
        phase.enableMultiThreading(10000);
        assert(phase.m_lock && heap.live);
        check.count = 3;
        phase.enableMultiThreading(1);
        assert(heap.requests == 2 && check.count == 3 && phase.guard == 0xa1b2c3d4);
        phase.lockImplementation();
        assert(!fromOtherThread(phase.m_lock));
        phase.unlockImplementation();
        assert(fromOtherThread(phase.m_lock));
    }
    assert(!heap.live && heap.frees == 1);
    hkMemoryRouter::getInstance().setHeap(nullptr);
}

int main() {
    testWorldLock();
    for (unsigned spin : {0u, 1000u, 4000u, 10000u}) testLock(spin);
    FnvHkCheck check;
    check.marks = 0x53ab;
    check.reset();
    assert(check.threadId == 0xfffffff1u && !check.count && check.marks == 0x53ab);
    check.threadId = 24;
    check.count = 2;
    check.reset();
    assert(check.count == 2 && check.threadId == 24);
    check.disable();
    assert(check.count == 0x8002 && check.threadId == 24);
    check.reset();
    assert(!check.count && check.threadId == 0xfffffff1u && check.marks == 0x53ab);

    hkMemoryRouter router;
    RecordingHeap heap;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    testBroadPhase();
    router.setHeap(&heap);
    using namespace fnv_00cf6b10;
    using namespace fnv_00cf6d60;
    hkMultiThreadCheck_staticQuit();
    heap.fail = true;
    hkMultiThreadCheck_staticInit();
    assert(!checkLock && heap.requests == 1 && !heap.live);
    hkMultiThreadCheck_staticQuit();
    heap.fail = false;
    hkMultiThreadCheck_staticInit();
    assert(checkLock && heap.requests == 2 && heap.live);

    S_00cf6b50_Foo read{-15, 0, 3};
    read.UpdateState(1);
    assert(read.m_iWordAt00 == -31 && read.m_iWordAt04 == 1 && read.m_6 == 6);
    read.UpdateState(0);
    assert(read.m_iWordAt00 == -63 && read.m_iWordAt04 == 2 && read.m_6 == 12);
    hkMultiThreadCheck state;
    state.m_markBitStack = 0;
    ThreadCheckMarkForWrite(&state);
    assert(state.m_markCount == 0x8000 && ThreadCheckIsCurrentThreadOwner(&state));
    state.m_markCount = 0;
    ThreadCheckMarkForWrite(&state);
    assert(state.m_threadId == GetCurrentThreadId() && ThreadCheckIsCurrentThreadOwner(&state));
    std::thread other([&] { assert(!ThreadCheckIsCurrentThreadOwner(&state)); });
    other.join();
    ThreadCheckMarkForWrite(&state);
    assert(state.m_markCount == 2 && state.m_markBitStack == 3);
    ThreadCheckUnmarkForWrite(&state);
    assert(state.m_markCount == 1 && state.m_markBitStack == 1);
    ThreadCheckUnmarkForWrite(&state);
    assert(state.m_threadId == hkMultiThreadCheck::UNMARKED && !state.m_markCount && !state.m_markBitStack);
    hkMultiThreadCheck_staticQuit();
    hkMultiThreadCheck_staticQuit();
    assert(!checkLock && !heap.live && heap.frees == 1);
    hkMemoryRouter::replaceInstance(nullptr);
}
