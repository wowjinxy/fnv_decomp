static_assert(offsetof(PoolTable, m_i18) == 0x18 && offsetof(PoolTable, m_i1c) == 0x1c);

// @fnv 0x00d04400
PoolTable* FnvJobQueueStorage::lockQueue(void*)
{
    lock.enter();
    return table;
}

// @fnv 0x00d04420
void FnvJobQueueStorage::unlockQueue(void*)
{
    lock.leave();
}

// @fnv 0x00d04440
int FnvJobQueueStorage::finishingFlags() const
{
    return table->m_i18;
}

// @fnv 0x00d04450
void FnvJobQueueStorage::setFinishingFlags(int flags)
{
    alignas(16) unsigned char scratch[0x170];
    PoolTable* data = lockQueue(scratch);
    table->m_i18 = flags;
    // Unlike D04990, an idle master never triggers a fallback scan.
    if (data->waiting[master] != 0) {
        --data->waiting[master];
        hkSemaphoreBusyWait_release(semaphores[master], 1);
    }
    unlockQueue(data);
}

// @fnv 0x00d049d0
void FnvJobQueueStorage::setWaitPolicy(int policy)
{
    alignas(16) unsigned char scratch[0x170];
    PoolTable* data = lockQueue(scratch);
    table->m_i1c = policy;
    if (!policy)
        wakeAll(data);
    unlockQueue(data);
}
