#pragma once
#include <new>
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include "fnv_world_config.h"

namespace {
void freeSnapshotBlock(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstancePtr()->heap().blockFree(storage, bytes);
}

// Heap snapshots and in-place debugger copies own the same three references.
// Stack defaults used while loading a world remain plain hkpWorldCinfo.
class alignas(16) SnapshotConfig final : public hkpWorldCinfo {
    template<class T> static void drop(T*& slot)
    {
        if (slot)
            reinterpret_cast<hkReferencedObject*>(slot)->removeReference();
        slot = nullptr;
    }
public:
    SnapshotConfig() { FnvWorld::Defaults(*this); }
    // 00553540
    ~SnapshotConfig() override
    {
        drop(m_memoryWatchDog);
        drop(m_convexListFilter);
        drop(m_collisionFilter);
    }
    static void operator delete(void* p) { freeSnapshotBlock(p); }
};
static_assert(sizeof(SnapshotConfig) == 0xf0);
static_assert(offsetof(SnapshotConfig, m_collisionFilter) == 0x58);
static_assert(offsetof(SnapshotConfig, m_convexListFilter) == 0x5c);
static_assert(offsetof(SnapshotConfig, m_memoryWatchDog) == 0x6c);
}
