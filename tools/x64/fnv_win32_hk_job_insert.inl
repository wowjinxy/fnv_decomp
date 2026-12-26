#include "fnv_win32_hk_job_insert.h"
#include "fnv_win32_hk_copy.h"

// @fnv 0x00d04a80
void FnvJobQueueStorage::setQueueCapacityForJobType(int type, int capacity)
{
    alignas(16) unsigned char scratch[sizeof(PoolTable)];
    auto* data = lockQueue(scratch);
    data->m_entries[queueBase + type].hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(capacity);
    // The PC reserves every registered worker route, not only matching types.
    for (int i = 0; i < routeCount; ++i)
        data->m_entries[routes[i].queue].hkQueue_struct_hkJobQueue_JobQueueEntry_setCapacity(capacity);
    unlockQueue(data);
}

// @fnv 0x00d04b00
void FnvJobQueueStorage::addJobLocked(PoolTable* data, const S_00d056a0_Elem& job, int priority)
{
    const int index = selectQueue(&job);
    auto& ring = data->m_entries[index];
    if (priority == 0)
        ring.enqueueInFront(job);
    else
        ring.enqueue(job);
    wakeOne(index, data);
}

// @fnv 0x00d04b50
void FnvJobQueueStorage::addJob(const S_00d056a0_Elem& job, int priority)
{
    alignas(16) unsigned char scratch[sizeof(PoolTable)];
    auto* data = lockQueue(scratch);
    addJobLocked(data, job, priority);
    unlockQueue(data);
}

// @fnv 0x00d04b90
void FnvJobQueueStorage::addJobCopy(const void* job, int priority)
{
    unsigned short size;
    std::memcpy(&size, static_cast<const unsigned char*>(job) + 4, sizeof(size));
    alignas(16) S_00d056a0_Elem slot{};
    hkString_memCpy(&slot, job, size);
    addJob(slot, priority);
}
