#include "fnv_win32_hk_job_storage.h"
#include "fnv_win32_hk_job_ring.h"
#include "fnv_win32_hk_job_thread.h"
#include "fnv_win32_hk_semaphore.h"
#include "fnv_win32_monitor_slot.h"
#include "hkMonitorStream.h"
#include <intrin.h>
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

namespace {
    void recordJobWait(const char* name)
    {
        auto* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_0126835c));
        auto*& cursor = stream->m_end.m_storage;
        if (cursor < stream->m_capacityMinus16.m_storage) {
            std::memcpy(cursor, &name, 4);
            _ReadWriteBarrier();
            const unsigned tick = static_cast<unsigned>(__rdtsc());
            std::memcpy(cursor + 4, &tick, 4);
            cursor += 12;
        }
    }
}

// @fnv 0x00d05840
// Consumes the caller's lock, even when no job can be returned.
int FnvJobQueueStorage::findJobInternal(int newQueue, PoolTable* data, int waitStatus, void* output)
{
    auto workerSlot = [this]() {
        return reinterpret_cast<const signed char*>(this)[0xea + reinterpret_cast<size_t>(fnvJobThread())];
    };
    const int rule = fnvJobThread() ? workerSlot() : defaultWorker;
    const auto* order = reinterpret_cast<const signed char*>(queryRules) + rule * 18;
    int selected = -1;
    for (; *order >= 0; ++order) {
        auto& ring = data->m_entries[*order];
        if (!ring.m_iNodeCount)
            continue;
        selected = *order;
        alignas(16) auto item = ring.m_data[ring.m_pFirstNode];
        if (++ring.m_pFirstNode == ring.m_pRayCursor)
            ring.m_pFirstNode = 0;
        --ring.m_iNodeCount;
        if (pop(this, data, &item, output) == 1) {
            ring.enqueueInFront(item);
            wakeOne(selected, data);
        }
        ++data->m_counts[reinterpret_cast<unsigned char*>(&item)[1]];
        break;
    }
    if (newQueue != -1 && newQueue != selected)
        wakeOne(newQueue, data);
    if (selected >= 0) {
        unlockQueue(data);
        return 0;
    }

    unsigned pending = 0;
    for (int i = firstWorker; i < workerLimit; ++i)
        pending += data->m_entries[i].m_iNodeCount;
    if (!pending) {
        unsigned mask = 0;
        for (int i = 0; i < typeCount; ++i) {
            if (static_cast<short>(data->m_counts[i]) > 0 || data->m_entries[queueBase + i].m_iNodeCount)
                mask |= 1u << i;
        }
        if (!(data->m_i18 & mask)) {
            if (!fnvJobThread()) {
                if (!mask)
                    wakeAll(data);
                unlockQueue(data);
                return 2;
            }
            if (data->waiting[master]) {
                --data->waiting[master];
                hkSemaphoreBusyWait_release(semaphores[master], 1);
            }
        }
        if (!mask && data->m_i1c != 1) {
            wakeAll(data);
            unlockQueue(data);
            return 2;
        }
    }
    if (waitStatus == 1) {
        unlockQueue(data);
        return 1;
    }
    const int index = workerSlot();
    ++data->waiting[index];
    unlockQueue(data);
    recordJobWait("TtNoJobAvailable");
    hkSemaphore_acquire_ForwardCall_00d043b0(semaphores[index]);
    recordJobWait("Et");
    return -1;
}
