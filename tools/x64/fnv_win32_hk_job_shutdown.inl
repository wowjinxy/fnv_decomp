// @fnv 0x00d055c0
void FnvJobQueueStorage::shutdown()
{
    PoolTable* pool = table;
    if (pool) {
        for (int i = 15; i >= 0; --i)
            pool->m_entries[i].releaseStorage();
        hkMemoryRouter::getInstance().heap().blockFree(pool, sizeof(PoolTable));
    }
    releaseSemaphores();
    indexed.release(hkMemoryRouter::getInstance().heap());
    setup.clearLists();
    lock.close();
}

void FnvJobQueueStorage::releaseSemaphores()
{
    if (ownsSemaphores) {
        for (int i = 0; i < semaphoreCount; ++i) {
            auto* semaphore = semaphores[i];
            if (semaphore) {
                semaphore->ForwardCall_00d04370();
                hkMemoryRouter::getInstance().heap().blockFree(semaphore, sizeof(*semaphore));
            }
        }
    }
}
