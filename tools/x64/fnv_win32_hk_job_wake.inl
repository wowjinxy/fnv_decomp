// @fnv 0x00d048e0
void FnvJobQueueStorage::wakePending(PoolTable* data)
{
    // Prefer a worker waiting for its own nonempty queue. Other work
    // permits a general wakeup, but an idle queue must not consume a wait.
    bool work = false;
    int i = firstWorker;
    for (; i < workerLimit; ++i) {
        if (data->m_entries[i].m_iNodeCount != 0) {
            work = true;
            if (data->waiting[i] != 0)
                goto wake;
        }
    }
    for (; i < queueLimit; ++i) {
        if (data->m_entries[i].m_iNodeCount != 0) {
            work = true;
            break;
        }
    }
    if (!work)
        return;
    for (i = firstWorker; i < semaphoreCount; ++i)
        if (data->waiting[i] != 0)
            goto wake;
    return;
wake:
    --data->waiting[i];
    hkSemaphoreBusyWait_release(semaphores[i], 1);
}

// @fnv 0x00d04990
void FnvJobQueueStorage::wakeOne(int index, PoolTable* data)
{
    if (index < semaphoreCount && data->waiting[index] != 0) {
        --data->waiting[index];
        hkSemaphoreBusyWait_release(semaphores[index], 1);
        return;
    }
    wakePending(data);
}

// @fnv 0x00d044f0
void FnvJobQueueStorage::wakeAll(PoolTable* data)
{
    for (int i = 0; i < semaphoreCount; ++i) {
        int pending = data->waiting[i];
        data->waiting[i] = 0;
        while (pending-- > 0)
            hkSemaphoreBusyWait_release(semaphores[i], 1);
    }
}
