#include <cstring>

// The game passes its cdecl worker to CreateThread. Use the actual Windows
// entry convention at that boundary, without changing the worker's own ABI.
static DWORD WINAPI poolEntry(void* arg)
{
    return reinterpret_cast<DWORD>(hkWorkerThreadFunc(arg));
}

static void prepareWorker(FnvPoolWorker& worker, FnvPoolShared& shared, int number)
{
    worker.shared = &shared;
    worker.number = number;
    worker.begin = worker.end = nullptr;
    worker.stop = worker.reset = 0;
}

// @fnv 0x00d2d110
hkCpuJobThreadPool::hkCpuJobThreadPool(const hkCpuJobThreadPoolCinfo& info)
{
    for (auto& worker : workers)
        worker.initialize();
    shared.initialize();
    shared.running = false;
    threadName = info.m_threadName;
    threadStack = info.m_timerBufferPerThreadAllocation;
    shared.stackBytes = info.m_havokStackSize;
    shared.monitorBytes = info.m_threadPriority;
    // D2D17B differs from setNumThreads when the request exceeds six.
    shared.count = info.m_numThreads > 6 ? 5 : info.m_numThreads;
    SYSTEM_INFO cpu;
    GetSystemInfo(&cpu);
    for (int i = 0; i < shared.count; ++i) {
        auto& worker = workers[i];
        prepareWorker(worker, shared, i + 1);
        worker.processor = info.m_numHardwareThreadIds > 0 ? info.m_hardwareThreadIds[i]
                                                          : worker.number % cpu.dwNumberOfProcessors;
        worker.thread.start(poolEntry, &worker, threadName, threadStack);
    }
    hkReferencedObject_setLockMode(1);
}

// @fnv 0x00d2d240
void hkCpuJobThreadPool::addThread()
{
    auto& worker = workers[shared.count];
    prepareWorker(worker, shared, shared.count + 1);
    SYSTEM_INFO cpu;
    GetSystemInfo(&cpu);
    worker.processor = worker.number % cpu.dwNumberOfProcessors;
    worker.thread.start(poolEntry, &worker, threadName, threadStack);
    ++shared.count;
}

// @fnv 0x00d2ce50
void hkCpuJobThreadPool::removeThread()
{
    auto& worker = workers[--shared.count];
    worker.stop = 1;
    worker.wake.release(1);
    hkSemaphore_acquire(&shared.completion);
    worker.thread.handle.hkThread_stopThread();
}

// @fnv 0x00d2d330
void hkCpuJobThreadPool::setNumThreads(int count)
{
    if (count > 6)
        count = 6;
    while (shared.count < count)
        addThread();
    while (shared.count > count)
        removeThread();
}

// @fnv 0x00d2cde0
void hkCpuJobThreadPool::processAllJobs(FnvJobQueueStorage* queue, int)
{
    shared.queue = queue;
    shared.running = true;
    for (int i = shared.count; i > 0; --i)
        workers[i - 1].wake.release(1);
}

// @fnv 0x00d2ce30
bool hkCpuJobThreadPool::isProcessing() const { return shared.running; }

// @fnv 0x00d2ce40
int hkCpuJobThreadPool::getNumThreads() const { return shared.count; }

// @fnv 0x00d2ce90
void hkCpuJobThreadPool::waitForCompletion()
{
    if (shared.running) {
        for (int i = 0; i < shared.count; ++i)
            hkSemaphore_acquire(&shared.completion);
        shared.running = false;
    }
}

// @fnv 0x00d2ced0
void hkCpuJobThreadPool::clearTimerData()
{
    for (int i = 0; i < shared.count; ++i) {
        workers[i].end = workers[i].begin;
        workers[i].reset = 1;
    }
}

// @fnv 0x00d2d2c0
void hkCpuJobThreadPool::appendTimerData(hkArrayBase<FnvTimerRange>& out, hkMemoryAllocator& allocator)
{
    for (int i = 0; i < shared.count; ++i) {
        if (out.m_iElementCount == (out.m_iCapacityState & 0x3fffffff))
            hkArrayUtil::_reserveMore(allocator, &out, sizeof(FnvTimerRange));
        out.m_data[out.m_iElementCount++] = {workers[i].begin, workers[i].end};
    }
}

// @fnv 0x00d2cf00
hkCpuJobThreadPool::~hkCpuJobThreadPool()
{
    waitForCompletion();
    for (int i = 0; i < shared.count; ++i) {
        workers[i].stop = 1;
        workers[i].wake.release(1);
    }
    for (int i = 0; i < shared.count; ++i)
        hkSemaphore_acquire(&shared.completion);
    hkReferencedObject_setLockMode(0);
    shared.completion.ForwardCall_00d04370();
    for (int i = 5; i >= 0; --i) {
        workers[i].wake.ForwardCall_00d04370();
        workers[i].thread.handle.hkThread_stopThread_ForwardCall_00d87a70();
    }
}

// @fnv 0x00d2d3b0
void hkCpuJobThreadPool::operator delete(void* p) noexcept
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(p) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(p, bytes);
}
