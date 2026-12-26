#include "fnv_win32_hk_job_trace.h"
#include "fnv_win32_hk_job_insert.h"

// @fnv 0x00d04d80
void FnvJobQueueStorage::finishJob(const void* oldJob, int keepCount)
{
    recordJobMarker("TtfinishJob");
    auto* data = lockQueue(nullptr);
    alignas(16) LunaCallbackItem item;
    if (finish(this, data, oldJob, &item) == 0)
        addJobLocked(data, fnvJobSlot(item.payload), item.unk00);
    if (!keepCount)
        --data->m_counts[static_cast<const unsigned char*>(oldJob)[1]];
    unlockQueue(data);
    recordJobMarker("Et");
}

// @fnv 0x00d05020
int FnvJobQueueStorage::finishAddAndGetNextJob(int oldType, int priority, void* slot, int waitStatus)
{
    recordJobMarker("TtGetNextJob");
    auto* data = lockQueue(nullptr);
    --data->m_counts[oldType];
    const int index = selectQueue(slot);
    auto& ring = data->m_entries[index];
    S_00d056a0_Elem job;
    std::memcpy(&job, slot, sizeof(job));
    if (priority == 0)
        ring.enqueueInFront(job);
    else
        ring.enqueue(job);
    // The finder decides whether to wake another worker. A retry must
    // neither decrement the old count again nor submit another copy.
    int result = findJobInternal(index, data, waitStatus, slot);
    while (result == -1)
        result = findJobInternal(-1, lockQueue(nullptr), waitStatus, slot);
    recordJobMarker("Et");
    return result;
}

// @fnv 0x00d04e80
int FnvJobQueueStorage::finishJobAndGetNextJob(const void* oldJob, void* output, int waitStatus)
{
    recordJobMarker("TtGetNextJob");
    int result;
    do {
        // D04400 returns the queue's live table. D05840 consumes the lock.
        auto* data = lockQueue(nullptr);
        int index = -1;
        if (oldJob) {
            alignas(16) LunaCallbackItem item;
            if (finish(this, data, oldJob, &item) == 0) {
                index = selectQueue(&item.payload);
                auto& ring = data->m_entries[index];
                if (item.unk00 == 0)
                    ring.enqueueInFront(item.payload);
                else
                    ring.enqueue(item.payload);
            }
            --data->m_counts[static_cast<const unsigned char*>(oldJob)[1]];
            oldJob = nullptr; // A wake-and-retry must not finish the same job twice.
        }
        result = findJobInternal(index, data, waitStatus, output);
    } while (result == -1);
    recordJobMarker("Et");
    return result;
}

// @fnv 0x00d05190
int FnvJobQueueStorage::getNextJob(void* output, int waitStatus)
{
    return finishJobAndGetNextJob(nullptr, output, waitStatus);
}

// @fnv 0x00d051b0
int FnvJobQueueStorage::processAllJobs()
{
    // The PC jump table sends both 0 and 1 to physics and 8 to default.
    static const char* const names[] = {
        "TtPhysics", "TtPhysics", "TtCollision Query", "TtRayCast Query",
        "TtAnimation", "TtBehavior", "TtCloth", "TtPathfinding",
        "TtUnknownJobs", "TtCharacter Proxy", "TtUserJob"
    };
    alignas(16) S_00d056a0_Elem job;
    int result = getNextJob(&job, 0);
    while (result == 0) {
        const auto* bytes = reinterpret_cast<const unsigned char*>(&job);
        const auto type = bytes[1];
        recordJobMarker(type <= 10 ? names[type] : "TtUnknownJobs");
        result = handlers[type].run[bytes[0]](this, &job);
        recordJobMarker("Et");
    }
    return result;
}
