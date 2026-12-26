#include <new>
#include "hkArray.h"
#include "fnv_win32_hk_job_thread.h"
#include "fnv_win32_hk_job_ring.h"

// CBF60D allocates the queue before calling D05490. Unlike the ring table,
// the outer allocation can return null and bypass the constructor.
FnvJobQueueStorage* FnvJobQueueStorage::create(const FnvJobSetup& source, int types)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(FnvJobQueueStorage));
    if (!memory)
        return nullptr;
    // @fnv 0x00d05490
    auto* queue = ::new (memory) FnvJobQueueStorage;
    queue->setup.initialize();
    queue->indexed = {nullptr, 0, static_cast<int>(0x80000000u)};
    fnvSetJobThread(nullptr);
    auto* pool = queue->table = new PoolTable;
    queue->ownsSemaphores = 0;
    pool->m_b20 = 0;
    pool->m_i1c = 0;
    queue->setup.assign(source);
    queue->typeCount = types;
    queue->state = 0;
    pool->reserveEntries();
    pool->m_i18 = 0;
    for (int i = 0; i < types; ++i) {
        queue->handlers[i] = {nullptr, 0, hkDefaultPopJobFunc, hkDefaultFinishJobFunc};
        pool->m_counts[i] = 0;
        pool->m_i18 |= 1 << i;
    }
    queue->pop = defaultPopDispatchFunc;
    queue->finish = Runtime_UpdateState_00d04570;
    queue->semaphoreCount = 0;
    queue->updateJobQueryRules();
    return queue;
}

// @fnv 0x00d044c0
void FnvJobQueueStorage::setHandler(int index, Handler handler)
{
    handlers[index] = handler;
}

// @fnv 0x00d04a20
void FnvJobQueueStorage::registerJobWithCpuThread(int type, unsigned char subtype, int threadId)
{
    auto& router = hkMemoryRouter::getInstance();
    if (indexed.count == (indexed.capacity & 0x3fffffff))
        hkArrayUtil::_reserveMore(router.heap(), &indexed, sizeof(Entry));
    auto& entry = indexed.data[indexed.count++];
    entry.words[0] = type;
    *reinterpret_cast<unsigned char*>(&entry.words[1]) = subtype;
    entry.words[2] = threadId;
    updateJobQueryRules();
}
