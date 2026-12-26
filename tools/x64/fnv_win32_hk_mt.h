#pragma once
#include "fnv_win32_hk_cpu_pool.h"
#include "fnv_win32_hk_job_storage.h"

// PC CBF400 constructs iNumThreads:HAVOK at +0; CBF540 reads its value at +4.
struct FnvHkMtSystem {
    void* settingVtable;
    int workerCount;
    const char* settingName;
    unsigned long owner;
    int reserved;
    FnvJobQueueStorage* queue;
    hkCpuJobThreadPool* pool;
    void quit();
    void initialize(const unsigned long* id, int largerBuffer);
    void acquire(int largerBuffer);
};
static_assert(sizeof(FnvHkMtSystem) == 0x1c && offsetof(FnvHkMtSystem, workerCount) == 4);
static_assert(offsetof(FnvHkMtSystem, owner) == 0xc && offsetof(FnvHkMtSystem, queue) == 0x14);
static_assert(offsetof(FnvHkMtSystem, pool) == 0x18);

void __cdecl registerWorldJobs(FnvJobQueueStorage* queue);
