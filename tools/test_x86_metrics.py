"""Win32 NiMetricsLayer: shutdown, re-entrant reference release and array freeing."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_metrics import MAIN


def run():
    assert '#include "fnv_win32_metrics.inl"' in source(MAIN)
    check('metrics', TEST, headers=('include/NiPointer.h', 'include/NiTArray.h',
                                    'include/NiTObjectArray.h', 'include/NiRefObject.h'))


TEST = r'''
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <windows.h>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "fnv_native_nirefobject.inl"
#include "fnv_win32_metrics.inl"
using namespace FnvMetrics;

static int allocations, releases, trace[16], count;
static bool locked;
void* FnvMemory::Allocate(size_t n, size_t alignment) noexcept {
    assert(!alignment && n >= 4 && n % 4 == 0);
    ++allocations;
    return std::memset(std::malloc(n), 0xab, n);
}
void FnvMemory::Free(void* storage) noexcept {
    assert(storage && releases < allocations);
    ++releases;
    std::free(storage);
}
void NiMemObject::operator delete(void*, size_t) { std::abort(); }

struct Probe : NiMetricsOutputModule {
    int id;
    Slot* replacement = nullptr;
    Probe* redirect = nullptr;
    explicit Probe(int i) : id(i) {}
    void DeleteThis() override {
        assert(!m_uiRefCount);
        if (locked) {
            assert(lock.section.RecursionCount == 1);
            assert(HandleToUlong(lock.section.OwningThread) == GetCurrentThreadId());
        }
        trace[count++] = id;
        if (replacement)
            *replacement = redirect;
    }
};

int main() {
    NiMetricsLayer__SDMShutdown();
    assert(!allocations && outputs.m_usGrowBy == 5);
    Probe a(1), b(2), c(3);
    outputs.SetSize(5);
    assert(reinterpret_cast<unsigned*>(outputs.m_pBase)[-1] == 5);
    outputs.SetAt(1, Slot(&a));
    outputs.SetAt(1, outputs.m_pBase[1]);
    outputs.SetAt(3, Slot(&a));
    outputs.SetAt(4, Slot(&b));
    assert(a.m_uiRefCount == 2 && b.m_uiRefCount == 1);
    assert(outputs.m_usSize == 5 && outputs.m_usESize == 3);
    outputs.SetSize(8);
    assert(outputs.m_usSize == 5 && outputs.m_usESize == 3 && a.m_uiRefCount == 2);
    outputs.SetSize(4);
    assert(count == 1 && trace[0] == 2 && outputs.m_usESize == 2);
    outputs.SetAt(2, Slot(&c));
    locked = true;
    NiMetricsLayer__SDMShutdown();
    NiMetricsLayer__SDMShutdown();
    locked = false;
    assert(!lock.section.RecursionCount && !outputs.m_pBase && !outputs.m_usMaxSize);
    assert(!outputs.m_usSize && !outputs.m_usESize && outputs.m_usGrowBy == 5);
    assert(count == 3 && trace[1] == 3 && trace[2] == 1);
    {
        Outputs local(4, 1);
        local.SetAt(0, Slot(&a));
        local.SetAt(3, Slot(&b));
    }
    assert(count == 5 && trace[3] == 2 && trace[4] == 1);
    {
        Outputs local(2, 1);
        Slot incoming(&b);
        a.replacement = &incoming;
        a.redirect = &c;
        local.SetAt(0, Slot(&a));
        local.SetAt(0, incoming);
        assert(local.m_pBase[0].m_pObject == &c && c.m_uiRefCount == 2);
        assert(!b.m_uiRefCount && local.m_usESize == 1);
    }
    assert(count == 8 && trace[5] == 1 && trace[6] == 2 && trace[7] == 3);
    assert(allocations == releases);
}
'''


if __name__ == '__main__':
    run()
