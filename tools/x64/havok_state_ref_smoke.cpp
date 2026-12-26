#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#undef CreateProcess
#include <cassert>
#include "fnv_native_allocator.h"
#include "MemoryManagerGlobals.h"
#include "fnv_native_binary_stream.inl"
#include "fnv_native_file_streams.inl"
#include "fnv_native_havok_ref.h"
#include "fnv_native_havok_memory.h"
#include "hkMemoryRouter.h"
#include "hkpcharacterstatemanager.cpp"
#include "state_ref.inl"

static int released;
struct State final : hkReferencedObject {
    ~State() override { ++released; }
};

struct TestHeap final : bhkMemoryAllocator {
    void* expected = nullptr;
    int frees = 0;
    void blockFree(void* block, int size) override {
        if (block == expected) {
            assert(size == 0x34);
            ++frees;
        }
        bhkMemoryAllocator::blockFree(block, size);
    }
};

int main()
{
    static_assert(sizeof(RefPtr) == sizeof(void*));
    if (!FnvMemory::Initialize())
        return 1;
    TestHeap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    SetThreadLocalValue(&router);
    {
        State borrowed;
        borrowed.m_memSizeAndFlags = 0;
        RefPtr ref;
        assert(!ref.p);
        ref = &borrowed;
        assert(borrowed.getReferenceCount() == 1);
        auto* first = FnvHavok::Own(new State);
        ref = first;
        assert(!released && first->getReferenceCount() == 2);
        first->removeReference();
        ref = first;
        assert(!released && first->getReferenceCount() == 1);
        auto* second = FnvHavok::Own(new State);
        ref = second;
        assert(released == 1 && second->getReferenceCount() == 2);
        ref = nullptr;
        assert(!ref.p && second->getReferenceCount() == 1);
        ref = second;
        second->removeReference();
    }
    assert(released == 3);
    auto* manager = new hkpCharacterStateManager();
    heap.expected = manager;
    assert(manager->getReferenceCount() == 1 && manager->getAllocatedSize() == 0x34);
    for (int i = 0; i < 11; ++i)
        assert(!manager->getState(i));
    auto* shared = FnvHavok::Own(new State);
    manager->registerState(shared, 0);
    shared->removeReference();
    manager->registerState(shared, 0);
    assert(manager->getState(0) == shared && shared->getReferenceCount() == 1);
    manager->registerState(shared, 10);
    assert(manager->getState(10) == shared && shared->getReferenceCount() == 2);
    for (int i = 0; i < 10; ++i) {
        auto* state = FnvHavok::Own(new State);
        manager->registerState(state, i);
        state->removeReference();
        assert(manager->getState(i) == state && state->getReferenceCount() == 1);
    }
    assert(shared->getReferenceCount() == 1 && released == 3);
    manager->removeReference();
    assert(released == 14 && heap.frees == 1);
    hkMemoryRouter::replaceInstance(nullptr);
}
