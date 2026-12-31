"""Exercise the Win32 pool guards and semaphore limits without game startup."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_pool_locks import LOADING, POOLS, STREAMS


def run():
    pools, streams, menu = map(source, (POOLS, STREAMS, LOADING))
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "fnv_win32_sync.h"
#include "CountingSemaphore.h"
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
__declspec(dllimport) int __stdcall CloseHandle(void*);
}

// Forward to the real OS while observing first-use and CRT cleanup order.
static int initialized, released;
static void* seen[2];
namespace Observe {
using namespace FnvSync;
void InitializeCriticalSection(void* p) {
    assert(initialized < 2);
    seen[initialized++] = p;
    FnvSync::InitializeCriticalSection(p);
}
void DeleteCriticalSection(void* p) {
    assert(released < 2 && p == seen[1 - released]);
    ++released;
    FnvSync::DeleteCriticalSection(p);
}
}
#define FnvSync Observe
#include "fnv_win32_pool_locks.inl"
using namespace FnvPoolLocks;
static int pages, checks;
struct FUN_00aa7300_Obj {
    void MemoryPool_CheckFreeBlocks();
};
using MemoryPool = FUN_00aa7300_Obj;
static MemoryPool first, last;
static MemoryPool* DAT_011f67b8[256];
void FUN_00aa7300_Obj::MemoryPool_CheckFreeBlocks() {
    assert(this == (checks++ % 2 ? &last : &first));
    assert(checkLock.RecursionCount == 1 && pageLock.RecursionCount == 0);
}
void __fastcall MemoryPool_FreeUnusedPagesForAllPools(MemoryPool* pool) {
    assert(pool == (pages++ % 2 ? &last : &first));
    assert(pageLock.RecursionCount == 1 && checkLock.RecursionCount == 0);
}
''' + method(pools, 'void MemoryPool_CheckPools(void)\n{') + '\n' + method(
        pools, 'void MemoryPool_FreeUnusedPagesForAllPools_00aa7030()\n{') + r'''
#undef FnvSync
using FnvSync::EnterCriticalSection;
using FnvSync::LeaveCriticalSection;
CountingSemaphore::CountingSemaphore() = default;
CountingSemaphore::~CountingSemaphore() = default;
''' + method(menu, 'CountingSemaphore* __fastcall InitSemaphore(') + '\n'
    code += streams[streams.index('struct S9fcc60_RawCS\n'):streams.index('class S9fcc60_AutoLock\n')]
    code += streams[streams.index('struct S9fcc60_Head\n'):streams.index('struct S9fcc60_Sample\n{')]
    code += streams[streams.index('struct AllocatorInitView\n'):streams.index('extern int DAT_011f3298;', streams.index('struct AllocatorInitView\n'))]
    code += r'''
int* __thiscall AllocatorInitView::ProcessAndReturnValue_009fcee0(int a, int b) {
    assert(a == 7 && b == 8);
    return nullptr;
}
void verifyExit() { assert(initialized == 2 && released == 2); }
int main() {
    assert(!std::atexit(verifyExit));
    DAT_011f67b8[0] = &first;
    DAT_011f67b8[255] = &last;
    checkFlags = 4;
    pageFlags = 8;
    for (int i = 0; i < 2; ++i) {
        MemoryPool_CheckPools();
        assert(!i ? (initialized == 1 && pageFlags == 8) : initialized == 2);
        MemoryPool_FreeUnusedPagesForAllPools_00aa7030();
        assert(initialized == 2 && checkFlags == 5 && pageFlags == 9);
        assert(!checkLock.RecursionCount && !pageLock.RecursionCount);
    }
    assert(seen[0] == &checkLock && seen[1] == &pageLock && released == 0);
    assert(checks == 4 && pages == 4);
    CountingSemaphore sem;
    static_assert(offsetof(CountingSemaphore, hSemaphore) == 4);
    assert(InitSemaphore(&sem) == &sem && !sem.iCount && sem.m_iMaximumCount == 1);
    assert(WaitForSingleObject(sem.hSemaphore, 0) == 258);
    assert(ReleaseSemaphore(sem.hSemaphore, 1, nullptr));
    assert(!ReleaseSemaphore(sem.hSemaphore, 1, nullptr));
    assert(WaitForSingleObject(sem.hSemaphore, 0) == 0);
    assert(CloseHandle(sem.hSemaphore));
    for (int enabled = 0; enabled <= 1; ++enabled) {
        AllocatorShell_9fcb90 alloc{};
        int error = 99;
        unsigned char sentinel;
        alloc.m_pBuffer = &sentinel;
        alloc.m_lFreeCount = 31;
        assert(alloc.InitializeAllocatorState(7, 8, reinterpret_cast<int>(&error), enabled, 42)
               == reinterpret_cast<int>(&alloc));
        assert(!alloc.m_lFreeCount && alloc.unk5c == 42 && alloc.m_pBuffer == &sentinel);
        assert(error == 99 && !!alloc.unk30 == enabled);
        alloc.Lock();
        assert(alloc.m_CritSec.RecursionCount == 1);
        alloc.Unlock();
        FnvSync::DeleteCriticalSection(&alloc.m_CritSec);
        if (enabled) {
            void* handle = reinterpret_cast<void*>(alloc.unk30);
            assert(WaitForSingleObject(handle, 0) == 258);
            assert(ReleaseSemaphore(handle, 0x7fffffff, nullptr));
            assert(!ReleaseSemaphore(handle, 1, nullptr));
            assert(CloseHandle(handle));
        }
    }
}
'''
    check('pool_locks', code)


if __name__ == '__main__':
    run()
