"""Win32 866D10/AA58D0/AA5950, actual game heap and OS buffer releases."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support, OWNER as LOCK_OWNER, EXTRA
from test_x86_pair_map import check
from x86_scrap_manager import OWNER, APP, INIT, REMOVE


def run():
    owner = source(OWNER)
    assert 'ScrapHeapManager::Instance().FreeAllBuffers();' in source(APP)
    assert '::ScrapHeapManager::Init();' in source(INIT)
    assert 'FUN_00aa5860' not in owner
    check('scrap_manager', '\n'.join([
        lock_support(source(LOCK_OWNER), source(EXTRA)), PREFIX,
        owner[owner.index('// Scratch arrays in fnv_native_allocator.h'):owner.index('struct FUN_00aa5e90_dummy')],
        method(owner, 'void ScrapHeapManager::FreeAllBuffers()'),
        method(source(REMOVE), 'void ScrapHeapManager::RemoveEntry('), TEST,
    ]), native_allocator=True)


PREFIX = r'''
#include <windows.h>
#include "fnv_win32_scrap_manager.h"
#include "fnv_native_allocator.h"
static void* expected[64];
static unsigned releases;
// Observe order and lock ownership while passing through to VirtualFree.
static int release(void* address, unsigned size, unsigned flags);
#define VirtualFree release
'''


TEST = r'''
#undef VirtualFree
static int release(void* address, unsigned size, unsigned flags) {
    assert(releases < 64 && address == expected[releases++]);
    assert(!size && flags == MEM_RELEASE);
    auto& lock = DAT_011f63b4->bufferLock;
    assert(lock.m_uiOwningThreadID == gm_GetCurrentThreadId() && lock.m_uiRecursionCount == 1);
    int result = ::VirtualFree(address, size, flags);
    assert(result);
    return result;
}

static void fill(ScrapHeapManager& cache, unsigned n) {
    assert(!cache.count && !cache.totalSize);
    releases = 0;
    for (unsigned i = 0; i < n; ++i) {
        unsigned bytes = (i % 3 + 1) * 4096;
        auto* p = static_cast<char*>(VirtualAlloc(nullptr, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        assert(p);
        expected[i] = p;
        cache.entries[cache.count++] = {p, bytes};
        cache.totalSize += bytes;
    }
}
int main() {
    assert(!DAT_011f63b4);
    ScrapHeapManager_Shutdown();
    for (bool eager : {true, false}) {
        if (eager) ScrapHeapManager::Init();
        auto& cache = ScrapHeapManager::Instance();
        assert(DAT_011f63b4 == &cache && &ScrapHeapManager::Instance() == &cache);
        assert(reinterpret_cast<size_t>(&cache) % 32 == 0);
        assert(FnvMemory::Size(&cache) >= sizeof(cache));
        assert(!cache.bufferLock.m_uiOwningThreadID && !cache.bufferLock.m_uiRecursionCount);
        fill(cache, 64);
        cache.FreeAllBuffers();
        assert(releases == 64 && !cache.count && !cache.totalSize);
        cache.FreeAllBuffers();
        assert(releases == 64 && !cache.bufferLock.m_uiRecursionCount);
        fill(cache, 3);
        auto* taken = cache.entries[0].buffer;
        cache.RemoveEntry(0);
        assert(cache.count == 2 && cache.totalSize == 5 * 4096);
        assert(cache.entries[0].buffer == expected[2] && cache.entries[0].size == 3 * 4096);
        expected[0] = expected[2];
        ScrapHeapManager_Shutdown();
        assert(!DAT_011f63b4 && releases == 2);
        assert(VirtualFree(taken, 0, MEM_RELEASE));
        ScrapHeapManager_Shutdown();
        assert(releases == 2);
    }
}
'''


if __name__ == '__main__':
    run()
