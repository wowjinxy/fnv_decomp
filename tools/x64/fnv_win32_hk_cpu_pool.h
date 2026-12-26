#pragma once
#include "fnv_win32_hk_worker.h"
#include "hkReferencedObject.h"
#include "hkArray.h"

// PC D2D380, D2D110. Field roles here follow their reads in the Windows build.
struct hkCpuJobThreadPoolCinfo {
    int m_numThreads, m_havokStackSize, m_timerBufferPerThreadAllocation, m_threadPriority;
    const int* m_hardwareThreadIds;
    int m_numHardwareThreadIds, m_hardwareThreadIdsCapacity;
    const char* m_threadName;
    hkCpuJobThreadPoolCinfo();
};
static_assert(sizeof(hkCpuJobThreadPoolCinfo) == 0x20);
static_assert(offsetof(hkCpuJobThreadPoolCinfo, m_hardwareThreadIds) == 0x10);
static_assert(offsetof(hkCpuJobThreadPoolCinfo, m_threadName) == 0x1c);

struct FnvTimerRange { char *begin, *end; };
static_assert(sizeof(FnvTimerRange) == 8);

// PC 010CE774: deleting destructor and two inherited entries precede dispatch.
struct hkCpuJobThreadPool : hkReferencedObject {
    explicit hkCpuJobThreadPool(const hkCpuJobThreadPoolCinfo&);
    hkCpuJobThreadPool(const hkCpuJobThreadPool&) = delete;
    hkCpuJobThreadPool& operator=(const hkCpuJobThreadPool&) = delete;
    ~hkCpuJobThreadPool() override;
    static void operator delete(void* p) noexcept;
    virtual void processAllJobs(FnvJobQueueStorage* queue, int firstJobType);
    virtual void waitForCompletion();
    virtual bool isProcessing() const;
    virtual int getNumThreads() const;
    virtual void setNumThreads(int count);
    virtual void appendTimerData(hkArrayBase<FnvTimerRange>& out, hkMemoryAllocator& allocator);
    virtual void clearTimerData();

    FnvPoolWorker workers[6];
    FnvPoolShared shared;
    const char* threadName;
    int threadStack;

private:
    void addThread();
    void removeThread();
};
static_assert(sizeof(hkCpuJobThreadPool) == 0x148);
static_assert(offsetof(hkCpuJobThreadPool, workers) == 8);
static_assert(offsetof(hkCpuJobThreadPool, shared) == 0x128);
static_assert(offsetof(hkCpuJobThreadPool, threadName) == 0x140);
static_assert(offsetof(hkCpuJobThreadPool, threadStack) == 0x144);
