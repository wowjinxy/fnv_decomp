#include "fnv_win32_hk_job_storage.h"
#include "fnv_win32_hk_job_ring.h"
#include "fnv_win32_hk_semaphore.h"
#include <new>

// @fnv 0x00d04590
void FnvJobQueueStorage::updateJobQueryRules()
{
    const auto& caches = setup.lists;
    const int cacheCount = caches.count ? caches.count : 1;
    routeCount = indexed.count;
    cacheBase = setup.enabled ? 0 : typeCount;
    routeBase = cacheBase + cacheCount;
    queueBase = routeBase + routeCount;
    queueLimit = queueBase + typeCount;
    firstWorker = cacheBase;
    workerLimit = queueBase;

    for (int i = 0; i < setup.processorCount; ++i)
        workerSlot(i) = caches.count ? -1 : static_cast<signed char>(cacheBase);
    for (int i = 0; i < caches.count; ++i) {
        const auto& list = caches.data[i];
        for (int j = 0; j < list.count; ++j)
            workerSlot(list.data[j]) = static_cast<signed char>(cacheBase + i);
    }

    auto order = [this](int i) { return reinterpret_cast<signed char*>(queryRules) + i * 18; };
    for (int i = 0; i < cacheCount; ++i) {
        auto* dst = order(cacheBase + i);
        *dst++ = static_cast<signed char>(cacheBase + i);
        for (int j = 0; j < caches.count; ++j)
            if (i != j)
                *dst++ = static_cast<signed char>(cacheBase + j);
        for (int j = 0; j < typeCount; ++j)
            *dst++ = static_cast<signed char>(queueBase + j);
        if (setup.rules == 0)
            for (int j = 0; j < typeCount; ++j)
                *dst++ = static_cast<signed char>(j);
        for (int j = 0; j < routeCount; ++j)
            *dst++ = static_cast<signed char>(routeBase + j);
        *dst = -1;
    }

    for (int i = 0; i < routeCount; ++i) {
        auto& route = routes[i];
        const auto& entry = indexed.data[i];
        std::memcpy(&route, &entry.words[0], 4);
        // D04A20 stores only the low byte. Padding may be uninitialized.
        route.subtype = *reinterpret_cast<const unsigned char*>(&entry.words[1]);
        route.queue = static_cast<unsigned char>(routeBase + i);
        auto& slot = workerSlot(entry.words[2]);
        auto* src = order(slot);
        slot = static_cast<signed char>(route.queue);
        auto* dst = order(routeBase + i);
        *dst++ = slot;
        while (*src != -1) {
            if (*src != route.queue)
                *dst++ = *src;
            ++src;
        }
        *dst = -1;
    }

    // The master still searches its old row even with a dedicated wait slot.
    int count = queueBase;
    defaultWorker = master;
    for (int i = 1; i < setup.processorCount; ++i) {
        if (workerSlot(i) == master) {
            master = static_cast<signed char>(count++);
            break;
        }
    }
    releaseSemaphores();
    semaphoreCount = count;
    for (int i = 0; i < count; ++i) {
        table->waiting[i] = 0;
        void* storage = hkMemoryRouter::getInstance().heap().blockAlloc(4);
        semaphores[i] = storage ? (::new (storage) FUN_00d04370_cls)->hkSemaphore_ctor(0, 1000) : nullptr;
    }
    ownsSemaphores = 1;
}
