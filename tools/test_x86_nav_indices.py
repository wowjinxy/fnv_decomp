"""Win32 navigation index arrays: exercise the generated destructor and SetSize."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_nav_indices import GRID, NAV, SIGNED
from x86_trivial_arrays import SIMPLE


def run():
    simple, nav, grid, signed = map(source, (SIMPLE, NAV, GRID, SIGNED))
    short_init = method(simple, 'template <>\nvoid BSSimpleArray<unsigned short, 1024>::InitializeItems')
    set_size = method(simple, 'template <>\nvoid BSSimpleArray<unsigned short, 1024>::SetSize')
    destroy = method(nav, 'template <> BSSimpleArray<unsigned short, 1024>::~BSSimpleArray()')
    ctor = grid[grid.index('struct alignas(4) FUN_0069ada0_class'):grid.index('struct FUN_0069b640_class')]
    other = signed[signed.index('struct FUN_005eee30_class'):signed.index('struct GlobalObject_00869f00_Deleting')]
    check('nav_indices', r'''
#include <cassert>
#include <cstring>
#include <new>
#include "BSSimpleArray.h"
int DAT_010472e4;
''' + short_init + r'''
#include "fnv_win32_nav_indices.inl"
''' + destroy + set_size + ctor + other + r'''
using Indices = BSSimpleArray<unsigned short>;
static unsigned short slots[8][64];
static unsigned allocated, resized, released;
static void* lastReleased;
static unsigned bytes;
void* __cdecl FormHeap_Allocate(unsigned n) {
    assert(n <= sizeof(slots[0]) && allocated < 8);
    bytes = n;
    return slots[allocated++];
}
void* __cdecl Reallocate(void* p, unsigned n) {
    assert(p == slots[0] && n == 24);
    ++resized;
    auto* q = FormHeap_Allocate(n);
    memcpy(q, p, 8);
    return q;
}
void __cdecl FormHeapFreeAndLog_00401030(void* p) {
    assert(p && p != lastReleased);
    lastReleased = p;
    ++released;
}
int main() {
    std::memset(slots, 0x73, sizeof slots);
    {
        Indices a[2];
        assert(!a[0].pBuffer && !a[1].pBuffer && !a[0].SimpleArrayStorage && !a[1].iSize);
        a[0].SetSize(4, false);
        assert(bytes == 8 && a[0].pBuffer == slots[0]);
        a[0].pBuffer[1] = 128;
        a[0].SetSize(12, true);
        assert(resized == 1 && a[0].pBuffer == slots[1] && slots[1][1] == 128);
        a[0].pBuffer[2] = 42;
        a[0].SetSize(2, true);
        assert(a[0].pBuffer == slots[2] && slots[2][1] == 128 && slots[2][2] == 0x7373);
        assert(released == 1 && bytes == 4 && lastReleased == slots[1]);
        a[0].Clear(false);
        assert(!a[0].iSize && a[0].SimpleArrayStorage == 2 && a[0].pBuffer == slots[2]);
    }
    assert(released == 2 && lastReleased == slots[2]);
    FUN_0069ada0_class area;
    auto* arr = area.Initialize(2, 5);
    assert(arr->iSize == 5 && arr->SimpleArrayStorage == 5 && bytes == 10);
    arr->Clear(true);
    assert(!arr->pBuffer && !arr->iSize && !arr->SimpleArrayStorage);
    arr->~Indices();
    assert(released == 3);
    FUN_005eee30_class other;
    other.BSSimpleArray_short_1024_BSSimpleArray_short_1024();
    assert(other.vtbl == &DAT_010472e4 && !other.buffer && !other.used && !other.capacity);
}
''', ['include/BSSimpleArray.h'])


if __name__ == '__main__':
    run()
