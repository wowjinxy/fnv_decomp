"""Exercise the real Win32 process array, cache reset, semaphore and clock."""
from test_x86_actor_stop import source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_process_lifetime import ARRAY, CLOCK, STAGE, PROCESS


def run():
    stage = source(STAGE)
    assert CLOCK in source(PROCESS) and 'map.Init();' not in stage
    start = stage.index('    lock.Lock(0);', stage.index('FUN_0096d020::FUN_0096d020()'))
    end = stage.index('\n}', start)
    semaphore = source('tools/x64/fnv_native_oei_io.cpp')
    check('process_lifetime', '\n'.join([
        '#define FNV64_NITARRAY_INLINE_BODIES\n#include "fnv_native_process_array.inl"',
        '#include <cassert>\n#include <cstring>\n#include "CountingSemaphore.h"', CLOCK,
        lock_support(source(OWNER), source(EXTRA)),
        next(l for l in stage.splitlines() if l.startswith('__int64 DAT_011e0e20 =')),
        next(l for l in stage.splitlines() if 'int __stdcall QueryPerformanceFrequency(' in l),
        r'''
struct Cache {
    RecursiveSpinLock lock;
    void* entries[50];
    unsigned int unk00150;
    void reset() {
''', stage[start:end], r'''
    }
};
__int64 readFrequency();
int main() {
    for (int pass = 0; pass < 3; ++pass) {
        MobileObjectProcessArray values;
        const auto& slots = values.m_kMobileObjectArray;
        assert(sizeof(values) == 0x40 && slots.m_usMaxSize == 1000 && slots.m_usSize == 1000);
        assert(slots.m_usESize == 0 && slots.m_usGrowBy == 1);
        assert(FnvMemory::Size(slots.m_pBase) >= 4000);
        for (int i = 0; i < 1000; ++i) assert(!slots.m_pBase[i]);
        for (int j = 0; j < 4; ++j)
            assert(!values.m_auiProcessHeadIndices[j] && !values.m_auiProcessTailIndices[j]
                   && !values.m_auiNextUpdateIndices[j]);
        auto* borrowed = reinterpret_cast<MobileObject*>(&values);
        values.AddActor(borrowed, 3);
        assert(values.GetItem(0) == borrowed);
        CountingSemaphore sem(0, 40);
        assert(sem.hSemaphore && !sem.Test() && sem.m_iMaximumCount == 40);
        sem.Signal();
        assert(sem.Test() && sem.iCount == 0);
    }
    Cache cache;
    memset(cache.entries, 0xcc, sizeof(cache.entries));
    cache.unk00150 = 50;
    cache.reset();
    assert(!cache.lock.m_uiOwningThreadID && !cache.lock.m_uiRecursionCount && !cache.unk00150);
    for (auto* entry : cache.entries) assert(!entry);
    __int64 hz;
    assert(QueryPerformanceFrequency(&hz) && hz > 0 && readFrequency() == hz);
}
''']), (ARRAY,), native_allocator=True, companions=[
        '#include "fnv_x64.h"\n#include <windows.h>\n#include "CountingSemaphore.h"\n' +
        semaphore[semaphore.index('CountingSemaphore::CountingSemaphore(int count, int maxCount)'):
                  semaphore.index('namespace FnvOei {')],
        CLOCK + '__int64 readFrequency() { return DAT_011e0e20; }\n',
    ])


if __name__ == '__main__':
    run()
