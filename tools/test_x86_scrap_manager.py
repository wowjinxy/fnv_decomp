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
    check('scrap_manager', support(owner) + TEST, native_allocator=True)


def support(owner):
    return '\n'.join([
        lock_support(source(LOCK_OWNER), source(EXTRA)), PREFIX,
        owner[owner.index('// Scratch arrays in fnv_native_allocator.h'):owner.index('// @fnv 0x00aa5e90')],
        method(owner, 'void ScrapHeapManager::FreeAllBuffers()'),
        method(source(REMOVE), 'void ScrapHeapManager::RemoveEntry('), BUFFER_PREFIX,
        *(line for line in owner.splitlines() if line.startswith('const char kScrapHeapManager')),
        *(method(owner, signature) for signature in (
            'char* ScrapHeapManager::RequestBuffer(', 'void ScrapHeapManager::ReleaseBuffer(',
            'void ScrapHeapManager::ExpandBuffer(', 'void ScrapHeapManager::FreeTailOfBlock(',
            'char* ScrapHeapManager::AllocateBuffer(')),
        '',
    ])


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


BUFFER_PREFIX = r'''
#undef VirtualFree
#include <cstdlib>
// The OS allocations below must succeed without invoking memory recovery.
struct MemoryFailure {
    int ProcessMemoryProblem(int, int, bool*) { std::abort(); }
} g_memoryManager;
'''


TEST = r'''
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
static DWORD state(char* p) {
    MEMORY_BASIC_INFORMATION info{};
    assert(VirtualQuery(p, &info, sizeof(info)) == sizeof(info));
    return info.State;
}
static void reuse(ScrapHeapManager& cache) {
    constexpr unsigned page = 0x10000;
    unsigned n = page;
    char* a = cache.RequestBuffer(n);
    char* b = cache.AllocateBuffer(3 * page);
    char* c = cache.AllocateBuffer(2 * page);
    assert(n == page && state(a) == MEM_COMMIT && state(a + page) == MEM_RESERVE);
    a[0] = 9;
    cache.ReleaseBuffer(a, page);
    cache.ReleaseBuffer(b, 3 * page);
    cache.ReleaseBuffer(c, 2 * page);
    assert(cache.count == 3 && cache.totalSize == 6 * page);
    n = 2 * page;
    assert(cache.RequestBuffer(n) == b && n == 3 * page);
    assert(cache.count == 2 && cache.totalSize == 3 * page && cache.entries[1].buffer == c);
    n = 4 * page;
    assert(cache.RequestBuffer(n) == c && n == 4 * page);
    assert(state(c + 3 * page) == MEM_COMMIT && state(c + 4 * page) == MEM_RESERVE);
    cache.FreeTailOfBlock(c, 4 * page, page);
    assert(state(c + 2 * page) == MEM_COMMIT && state(c + 3 * page) == MEM_RESERVE);
    assert(cache.count == 1 && cache.totalSize == page);
    n = page;
    assert(cache.RequestBuffer(n) == a && a[0] == 9 && !cache.totalSize && !cache.count);
    assert(!cache.bufferLock.m_uiRecursionCount && !cache.bufferLock.m_uiOwningThreadID);
    releases = 0;
    expected[0] = a;
    expected[1] = b;
    expected[2] = c;
    cache.ReleaseBuffer(a, n);
    cache.ReleaseBuffer(b, 3 * page);
    cache.ReleaseBuffer(c, 3 * page);
    cache.FreeAllBuffers();
    assert(releases == 3 && !cache.count && !cache.totalSize);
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
        reuse(cache);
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
