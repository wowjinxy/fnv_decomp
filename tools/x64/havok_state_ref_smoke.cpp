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
#include "state_ref.inl"

static int released;
struct State final : hkReferencedObject {
    ~State() override { ++released; }
};

int main()
{
    static_assert(sizeof(RefPtr) == sizeof(void*));
    if (!FnvMemory::Initialize())
        return 1;
    bhkMemoryAllocator heap;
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
    hkMemoryRouter::replaceInstance(nullptr);
}
