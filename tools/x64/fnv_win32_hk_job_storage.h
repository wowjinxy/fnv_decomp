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
    int rules;
    unsigned char enabled;
    int processorCount;
    FnvJobBuffer<FnvJobBuffer<int>> lists;
    void initialize();
    FnvJobSetup& assign(const FnvJobSetup& source);
    void clearLists();
};
static_assert(offsetof(FnvJobSetup, enabled) == 4 && offsetof(FnvJobSetup, processorCount) == 8);

struct DispatchContext;
struct DispatchNode;
int __cdecl hkDefaultPopJobFunc();
int __cdecl hkDefaultFinishJobFunc();
int __cdecl defaultPopDispatchFunc(void*, void*, void*);
int __cdecl Runtime_UpdateState_00d04570(DispatchContext*, int, DispatchNode*);

struct FnvJobQueueStorage {
    FnvHkLock lock;
    PoolTable* table;
    unsigned char dispatch[0x30 - 0x1c];
    int queueBase;
    int queueLimit;
    struct Route {
        unsigned char type;
        unsigned char reserved[3];
        unsigned char subtype;
        unsigned char queue;
        unsigned char trailing[2];
    } routes[2];
    int routeCount;
    int firstWorker;
    int workerLimit;
    int defaultWorker;
    FnvJobSetup setup;
    int state;
    unsigned char ownsSemaphores;
    FUN_00d04370_cls* semaphores[5];
    int semaphoreCount;
    unsigned char queryRules[0xea - 0x90];
    signed char master;
    unsigned char handlers[0x1a0 - 0xeb];
    struct Entry { int words[3]; };
    FnvJobBuffer<Entry> indexed;
    unsigned char trailing[0x14];
    int selectQueue(const void* job) const;
    void wakeOne(int index, PoolTable* data);
    void wakePending(PoolTable* data);
    void wakeAll(PoolTable* data);
    PoolTable* lockQueue(void* scratch);
    void unlockQueue(void* data);
    int finishingFlags() const;
    void setFinishingFlags(int flags);
    void setWaitPolicy(int policy);
    void shutdown();
};
static_assert(sizeof(FnvJobBuffer<int>) == 12 && sizeof(FnvJobQueueStorage::Entry) == 12);
static_assert(sizeof(FnvJobSetup) == 0x18 && offsetof(FnvJobSetup, lists) == 0xc);
static_assert(offsetof(FnvJobQueueStorage, queueBase) == 0x30);
static_assert(offsetof(FnvJobQueueStorage, routes) == 0x38 && sizeof(FnvJobQueueStorage::Route) == 8);
static_assert(offsetof(FnvJobQueueStorage::Route, subtype) == 4 && offsetof(FnvJobQueueStorage::Route, queue) == 5);
static_assert(offsetof(FnvJobQueueStorage, routeCount) == 0x48);
static_assert(offsetof(FnvJobQueueStorage, queueLimit) == 0x34);
static_assert(offsetof(FnvJobQueueStorage, firstWorker) == 0x4c && offsetof(FnvJobQueueStorage, workerLimit) == 0x50);
static_assert(offsetof(FnvJobQueueStorage, table) == 0x18 && offsetof(FnvJobQueueStorage, setup) == 0x58);
static_assert(offsetof(FnvJobQueueStorage, ownsSemaphores) == 0x74);
static_assert(offsetof(FnvJobQueueStorage, master) == 0xea);
static_assert(offsetof(FnvJobQueueStorage, semaphores) == 0x78 && offsetof(FnvJobQueueStorage, semaphoreCount) == 0x8c);
static_assert(offsetof(FnvJobQueueStorage, indexed) == 0x1a0 && sizeof(FnvJobQueueStorage) == 0x1c0);
