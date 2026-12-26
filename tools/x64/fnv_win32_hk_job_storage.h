#pragma once
#include "fnv_win32_hk_lock.h"
#include "hkMemoryRouter.h"

struct PoolTable;
struct FUN_00d04370_cls;

// Plain storage: the owning path explicitly tears down the nested arrays.
// This must not run an implicit second hkArray destructor.
template<class T> struct FnvJobBuffer {
    T* data;
    int count;
    int capacity;

    void release(hkMemoryAllocator& heap) {
        const int flags = capacity;
        count = 0;
        if (flags >= 0)
            heap.bufFree(data, (flags & 0x3fffffff) * sizeof(T));
        data = nullptr;
        capacity = static_cast<int>(0x80000000u);
    }
};

struct FnvJobSetup {
    int settings[3];
    FnvJobBuffer<FnvJobBuffer<int>> lists;
    void clearLists();
};

struct FnvJobQueueStorage {
    FnvHkLock lock;
    PoolTable* table;
    unsigned char dispatch[0x58 - 0x1c];
    FnvJobSetup setup;
    int state;
    unsigned char ownsSemaphores;
    FUN_00d04370_cls* semaphores[5];
    int semaphoreCount;
    unsigned char handlers[0x1a0 - 0x90];
    struct Entry { int words[3]; };
    FnvJobBuffer<Entry> indexed;
    unsigned char trailing[0x14];
    void shutdown();
};
static_assert(sizeof(FnvJobBuffer<int>) == 12 && sizeof(FnvJobQueueStorage::Entry) == 12);
static_assert(sizeof(FnvJobSetup) == 0x18 && offsetof(FnvJobSetup, lists) == 0xc);
static_assert(offsetof(FnvJobQueueStorage, table) == 0x18 && offsetof(FnvJobQueueStorage, setup) == 0x58);
static_assert(offsetof(FnvJobQueueStorage, ownsSemaphores) == 0x74);
static_assert(offsetof(FnvJobQueueStorage, semaphores) == 0x78 && offsetof(FnvJobQueueStorage, semaphoreCount) == 0x8c);
static_assert(offsetof(FnvJobQueueStorage, indexed) == 0x1a0 && sizeof(FnvJobQueueStorage) == 0x1c0);
