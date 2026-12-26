#include "fnv_win32_hk_mt.h"
#include "AutoMemContext.h"

// @fnv 0x00cbf2f0
void FnvHkMtSystem::quit()
{
    AutoMemContext context(0x10);
    if (owner) {
        if (queue) {
            queue->shutdown();
            hkMemoryRouter::getInstance().heap().blockFree(queue, sizeof(*queue));
        }
        queue = nullptr;
        if (pool)
            pool->removeReference();
        pool = nullptr;
    }
    owner = 0;
}

// @fnv 0x00cbf540
void FnvHkMtSystem::initialize(const unsigned long* id, int)
{
    AutoMemContext context(0x10);
    quit();
    owner = *id;
    hkCpuJobThreadPoolCinfo info;
    info.m_numThreads = workerCount;
    pool = new hkCpuJobThreadPool(info);
    FnvJobSetup setup;
    setup.initialize();
    queue = FnvJobQueueStorage::create(setup, 10);
    registerWorldJobs(queue);
    setup.clearLists();
    FnvJobBuffer<int> ids{const_cast<int*>(info.m_hardwareThreadIds), info.m_numHardwareThreadIds,
                          info.m_hardwareThreadIdsCapacity};
    ids.release(hkMemoryRouter::getInstance().heap());
}

// @fnv 0x00cbf6b0
void FnvHkMtSystem::acquire(int largerBuffer)
{
    const auto id = ::GetCurrentThreadId();
    if (owner != id)
        initialize(&id, largerBuffer);
}
