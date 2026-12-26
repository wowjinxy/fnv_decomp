#pragma once
#include "fnv_win32_hk_lock.h"
#include "hkMemoryRouter.h"

struct PoolTable;
struct S_00d056a0_Elem;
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

using FnvJobFinish = int (__cdecl*)(void*, void*, const void*, void*);
using FnvJobRun = int (__cdecl*)(void*, void*);
using FnvJobPop = int (__cdecl*)(void*, void*, void*, void*);
int __cdecl hkDefaultPopJobFunc(void*, void*, void*, void*);
int __cdecl hkDefaultFinishJobFunc(void*, void*, const void*, void*);
int __cdecl defaultPopDispatchFunc(void*, void*, void*, void*);
int __cdecl Runtime_UpdateState_00d04570(void*, void*, const void*, void*);

struct FnvJobQueueStorage {
    FnvHkLock lock{0};
    PoolTable* table;
    FnvJobPop pop;
    FnvJobFinish finish;
    int typeCount;
    int cacheBase;
    int routeBase;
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
    signed char workerSlots[5];
    signed char& workerSlot(size_t index) {
        return index == 0 ? master : workerSlots[index - 1];
    }
    struct Handler {
        FnvJobRun* run;
        int count;
        FnvJobPop pop;
        FnvJobFinish finish;
    } handlers[11];
    struct Entry { int words[3]; };
    FnvJobBuffer<Entry> indexed;
    unsigned char trailing[0x14];
    static FnvJobQueueStorage* create(const FnvJobSetup& source, int types);
    void registerJobWithCpuThread(int type, unsigned char subtype, int threadId);
    void setHandler(int index, Handler handler);
    int selectQueue(const void* job) const;
    void addJobLocked(PoolTable* data, const S_00d056a0_Elem& job, int priority);
    void addJob(const S_00d056a0_Elem& job, int priority);
    void addJobCopy(const void* job, int priority);
    void setQueueCapacityForJobType(int type, int capacity);
    void finishJob(const void* oldJob, int keepCount);
    int finishAddAndGetNextJob(int oldType, int priority, void* slot, int waitStatus);
    void updateJobQueryRules();
    void releaseSemaphores();
    int findJobInternal(int newQueue, PoolTable* data, int waitStatus, void* output);
    int finishJobAndGetNextJob(const void* oldJob, void* output, int waitStatus);
    int getNextJob(void* output, int waitStatus);
    int processAllJobs();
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
static_assert(offsetof(FnvJobQueueStorage, setup) == 0x58 && offsetof(FnvJobSetup, processorCount) == 8);
static_assert(offsetof(FnvJobQueueStorage, state) == 0x70 && offsetof(FnvJobQueueStorage, semaphoreCount) == 0x8c);
static_assert(offsetof(FnvJobQueueStorage, queueBase) == 0x30);
static_assert(offsetof(FnvJobQueueStorage, routes) == 0x38 && sizeof(FnvJobQueueStorage::Route) == 8);
static_assert(offsetof(FnvJobQueueStorage::Route, subtype) == 4 && offsetof(FnvJobQueueStorage::Route, queue) == 5);
static_assert(offsetof(FnvJobQueueStorage, routeCount) == 0x48);
static_assert(offsetof(FnvJobQueueStorage, queueLimit) == 0x34);
static_assert(offsetof(FnvJobQueueStorage, firstWorker) == 0x4c && offsetof(FnvJobQueueStorage, workerLimit) == 0x50);
static_assert(offsetof(FnvJobQueueStorage, table) == 0x18 && offsetof(FnvJobQueueStorage, setup) == 0x58);
static_assert(offsetof(FnvJobQueueStorage, ownsSemaphores) == 0x74);
static_assert(offsetof(FnvJobQueueStorage, master) == 0xea);
static_assert(offsetof(FnvJobQueueStorage, workerSlots) == 0xeb);
static_assert(offsetof(FnvJobQueueStorage, cacheBase) == 0x28 && offsetof(FnvJobQueueStorage, routeBase) == 0x2c);
static_assert(offsetof(FnvJobQueueStorage, queryRules) == 0x90 && offsetof(FnvJobQueueStorage, defaultWorker) == 0x54);
static_assert(offsetof(FnvJobQueueStorage, pop) == 0x1c && offsetof(FnvJobQueueStorage, typeCount) == 0x24);
static_assert(offsetof(FnvJobQueueStorage, handlers) == 0xf0 && sizeof(FnvJobQueueStorage::Handler) == 16);
static_assert(offsetof(FnvJobQueueStorage::Handler, pop) == 8);
static_assert(offsetof(FnvJobQueueStorage::Handler, finish) == 12 && offsetof(FnvJobQueueStorage, finish) == 0x20);
static_assert(offsetof(FnvJobQueueStorage, semaphores) == 0x78 && offsetof(FnvJobQueueStorage, semaphoreCount) == 0x8c);
static_assert(offsetof(FnvJobQueueStorage, indexed) == 0x1a0 && sizeof(FnvJobQueueStorage) == 0x1c0);
