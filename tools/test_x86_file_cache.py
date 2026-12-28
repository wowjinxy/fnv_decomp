"""Exercise the Win32 cache tables with ordinary virtual calls and the game heap."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_file_cache import AUTO, CACHE, WINDOWS


def run():
    owner, platform, auto = map(source, (CACHE, WINDOWS, AUTO))
    getter = source('src/bssystem/console/bsfilecache_console.cpp')
    constructor = source('src/bssystem/console/bsconsolefilecache.cpp')
    check('file_cache', '\n'.join([
        '#include "BSWin32FileCache.h"',
        '#include "MemoryManager.h"',
        '#include "fnv_native_allocator.h"',
        '#include <cassert>\n#include <cstring>\n#include <initializer_list>\n#include <new>',
        method(owner, 'BSFileCache::BSFileCache()'),
        constructor[constructor.index('BSWin32FileCache::BSWin32FileCache()'):],
        method(getter, 'BSFileCache& BSFileCache::GetRandomGenerator()'),
        owner[owner.index('// 00B01020,'):owner.index('extern "C" __declspec(dllimport) void __stdcall Sleep')],
        platform[platform.index('// 00B01C20,'):platform.index('int __cdecl FUN_00ec65a6(')],
        auto[auto.index('inline bool IsCacheFinished('):],
        TEST,
    ]), headers=['include/BSFileCache.h', 'include/BSWin32FileCache.h'], native_allocator=True)


TEST = r'''
__declspec(noinline) void CheckTable(BSFileCache& cache, bool windows)
{
    unsigned char expected[sizeof cache];
    cache.hFileCachingThreadHandle = &cache;
    assert(cache.bCacheDriveAvailable == 0);
    std::memcpy(expected, &cache, sizeof cache);
    for (int i = 0; i < 256; ++i) {
        cache.vf01(0x123400 | i);
        if (windows) expected[0x45] = static_cast<unsigned char>(i);
        assert(!std::memcmp(expected, &cache, sizeof cache));
    }
    cache.vf02();
    assert(!cache.vf03("ignored", 3));
    cache.vf04(5);
    assert(!cache.vf05(-1));
    cache.vf06(&cache, 7);
    assert(!cache.vf07(&cache));
    cache.vf08(4);
    cache.vf09();
    cache.vf10(5);
    cache.vf11(1, 2, 3, 4);
    cache.vf12();
    assert(!cache.vf13(&cache));
    cache.vf14();
    assert(!std::memcmp(expected, &cache, sizeof cache));
    cache.ClearPointerAt60();
    std::memset(expected + 0x60, 0, 4);
    assert(!std::memcmp(expected, &cache, sizeof cache));
}

int main()
{
    BSFileCache local;
    CheckTable(local, false);
    auto& cache = BSFileCache::GetRandomGenerator();
    assert(&cache == &BSFileCache::GetRandomGenerator());
    CheckTable(cache, true);
    for (int state = 0; state <= 4; ++state) {
        cache.eFileCacheState = FILE_CACHE_STATE(state);
        Cls00b01220 begin{77};
        assert(begin.AutoPauseFileCaching_AutoPauseFileCaching(1) == &begin);
        assert(begin.unk00 == (state == 4 ? 77 : (state == 2 || state == 3)));
        assert(cache.eFileCacheState == (state == 1 ? 2 : state));
        FUN_00b012a0_cls end{begin.unk00};
        end.AutoPauseFileCaching_dtor();
        assert(cache.eFileCacheState == state);
    }
    for (bool derived : {false, true}) {
        void* storage = FnvMemory::Allocate(sizeof(BSWin32FileCache));
        assert(storage && FnvMemory::Size(storage) >= sizeof(BSWin32FileCache));
        BSFileCache* item = derived ? ::new(storage) BSWin32FileCache : ::new(storage) BSFileCache;
        CheckTable(*item, derived);
        delete item;
    }
}
'''


if __name__ == '__main__':
    run()
