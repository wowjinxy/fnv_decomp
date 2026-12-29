"""Run the actual Win32 memory-level checks against a controlled pass consumer."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_memory_level import FRAME, GLOBALS, LOADER, REF, STAGING


def run():
    assert '::MemoryLevelManager_GetSingleton()->CheckMemoryLevel(true);' in source(FRAME)
    assert '::MemoryLevelManager_GetSingleton()->CheckMemoryLevel(false);' in source(LOADER)
    assert '#include "fnv_win32_memory_level.inl"' in source(STAGING)
    assert source(GLOBALS).count('FnvMemoryLevelManager g_011deffc;') == 1
    getter = method(source(REF), 'FnvMemoryLevelManager* __cdecl MemoryLevelManager_GetSingleton()')
    check('memory_level', r'''
#include <cassert>
#include <thread>
#include <windows.h>
#include "fnv_win32_memory_level.inl"
static_assert(sizeof(CRITICAL_SECTION) == sizeof(FnvWin32CriticalSection));
static_assert(alignof(CRITICAL_SECTION) == alignof(FnvWin32CriticalSection));
FnvMemoryLevelManager g_011deffc;
''' + getter + r'''
MemoryManager::~MemoryManager() = default;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
static MemoryManager heap{};
static unsigned lookups, calls;
static bool* previous;
MemoryManager& MemoryManager::Instance() { ++lookups; return heap; }
unsigned MemoryManager::ProcessMemoryProblem(IMemoryHeap* which, int index, bool* allowed)
{
    assert(this == &heap && which == nullptr && index == static_cast<int>(calls));
    if (!index) {
        assert(*allowed);
        previous = allowed;
        *allowed = false;
        iMainThreadMemoryProblemPassSignal = 4;
    } else {
        assert(allowed == previous && !*allowed);
        if (index == 2)
            iMainThreadMemoryProblemPassSignal = 1;
    }
    ++calls;
    return 7;
}

int main()
{
    auto& m = *MemoryLevelManager_GetSingleton();
    assert(&m == &g_011deffc);
    assert(m.threshold00 == 0x1400000 && m.threshold04 == 0xf00000);
    assert(m.lowBytes == 0xa00000 && m.threshold0C == 0x200000);
    assert(m.lastFreeBytes == 0xffffffff && !m.WasLastCheckedMemLevelCloseToLow());
    for (unsigned n : {0u, 0x9fffffu, 0xa00000u, 0xf00000u, 0xf00001u, 0x80000000u}) {
        m.lastFreeBytes = n;
        assert(m.WasLastCheckedMemLevelCloseToLow() == (n <= 0xf00000u));
    }
    m.lowBytes = 0xffffff00u;
    m.lastFreeBytes = 0xffffffff;
    assert(m.WasLastCheckedMemLevelCloseToLow());
    m.CheckMemoryLevel(true);
    assert(lookups == 1 && !calls);
    heap.iMainThreadMemoryProblemPassSignal = 1;
    assert(m.lock.TryLock());
    std::thread contender([&] { m.CheckMemoryLevel(false); });
    contender.join();
    assert(lookups == 1 && !calls && heap.iMainThreadMemoryProblemPassSignal == 1);
    m.lock.Unlock();
    for (bool idle : {false, true}) {
        calls = lookups = 0;
        heap.iMainThreadMemoryProblemPassSignal = 1;
        std::thread worker([&] { m.CheckMemoryLevel(idle); });
        worker.join();
        assert(calls == 3 && lookups == 9 && !heap.iMainThreadMemoryProblemPassSignal);
        assert(m.lock.TryLock());
        m.lock.Unlock();
    }
}
''', ['include/MemoryManager.h'])


if __name__ == '__main__':
    run()
