// PC ModelLoader 00442650: the +0C queued-reference map and the +1C
// attachment queue are separate. The native ModelLoader holds only Cache*.
#include "LockFreeMap.h"
#include "LockFreeQueue.h"
#include "NiPointer.h"
#include "fnv_native_allocator.h"
#include <new>
class QueuedReference;
class AttachDistant3DTask;
class TESObjectREFR;

struct ModelLoader::Secondary {
    LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference>> references{10, 5039, 12};
    LockFreeQueue<NiPointer<AttachDistant3DTask>> attachments{10, 8};

    // Matching units use the pre-C++17 new expression. The two spinlocks
    // require 32-byte alignment even when aligned new is not enabled.
    static void* operator new(size_t bytes)
    {
        if (void* p = FnvMemory::Allocate(bytes, alignof(Secondary)))
            return p;
        throw std::bad_alloc();
    }
    static void operator delete(void* p) noexcept { FnvMemory::Free(p); }
    static Secondary* Create() { return new Secondary; }
    static void Destroy(Secondary* p) { delete p; }
    static Secondary& Get(ModelLoader* loader)
    {
        return loader->SecondaryTasks(Create, Destroy);
    }
    FnvTaskMap::Map& Tasks() { return reinterpret_cast<FnvTaskMap::Map&>(references); }
    FnvReferenceQueue::Queue& Queue() { return reinterpret_cast<FnvReferenceQueue::Queue&>(attachments); }
};
static_assert(alignof(ModelLoader::Secondary) == 32);
