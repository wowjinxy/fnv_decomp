#include "MemoryManager.h"
#include "fnv_win32_memory_level.h"

static_assert(offsetof(MemoryManager, iMainThreadMemoryProblemPassSignal) == 0x134);

// @fnv 0x00878030
FnvMemoryLevelManager::FnvMemoryLevelManager()
{
    // The embedded lock is initialized before these five numeric stores.
    threshold00 = 0x01400000;
    threshold04 = 0x00f00000;
    lowBytes = 0x00a00000;
    threshold0C = 0x00200000;
    lastFreeBytes = 0xffffffff;
}

// @fnv 0x008783a0
FnvMemoryLevelManager::~FnvMemoryLevelManager() = default;

// @fnv 0x00878360
bool FnvMemoryLevelManager::WasLastCheckedMemLevelCloseToLow()
{
    return lastFreeBytes <= lowBytes || lastFreeBytes - lowBytes <= 0x00500000u;
}

// @fnv 0x00878110
unsigned MemoryManager::GetMainThreadMemoryProblemPassSignal()
{
    return iMainThreadMemoryProblemPassSignal;
}

// @fnv 0x00878130
unsigned MemoryManager::ResetMainThreadMemoryProblemPassSignal()
{
    iMainThreadMemoryProblemPassSignal = 0;
    return iMainThreadMemoryProblemPassSignal;
}

// @fnv 0x00878080
void FnvMemoryLevelManager::CheckMemoryLevel(bool /*inIdle*/)
{
    if (!lock.TryLock())
        return;
    if (MemoryManager::Instance().GetMainThreadMemoryProblemPassSignal() > 0)
    {
        bool allowSystemAllocs = true;
        // Unlike the heap allocation loop, ignore the returned retry index.
        for (unsigned pass = 0; pass <= MemoryManager::Instance().GetMainThreadMemoryProblemPassSignal(); ++pass)
            MemoryManager::Instance().ProcessMemoryProblem(nullptr, static_cast<int>(pass), &allowSystemAllocs);
        MemoryManager::Instance().ResetMainThreadMemoryProblemPassSignal();
    }
    lock.Unlock();
}
