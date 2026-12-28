"""Test shape builder arrays across the Win32 stack/heap boundary."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_shape_builder import SHAPES


def run():
    shape = source(SHAPES)
    memory = (ROOT / 'tools/x64/fnv_native_havok_memory.cpp').read_text()
    check('builder_arrays', '\n'.join([
        '#include <algorithm>\n#include <cassert>\n#include <cstdlib>\n#include <cstring>\n#include <stdexcept>',
        '#include "hkMemoryRouter.h"\n#include "hkArray.h"',
        'static thread_local hkMemoryRouter* threadRouter = nullptr;',
        memory[memory.index('hkMemoryAllocator::~hkMemoryAllocator()'):memory.index('// 0x00C85730/50/60')],
        shape[shape.index('template <class T> __forceinline void copyRange'):shape.index('struct Mesh\n')],
        TEST,
    ]))


TEST = r'''
static unsigned char* start;
struct Heap : hkMemoryAllocator {
    int live = 0;
    void* blockAlloc(int n) override {
        assert(n > 0);
        ++live;
        return _aligned_malloc(n,16);
    }
    void blockFree(void* p,int n) override {
        assert(live && p && n > 0);
        assert(p != start && p != start+128);
        --live;
        _aligned_free(p);
    }
    void getMemoryStatistics(MemoryStatistics&) override { abort(); }
    int getAllocatedSize(const void*,int) override { abort(); }
};
struct alignas(16) Point { int fields[4]; };
int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    alignas(16) unsigned char bytes[512]{};
    start = bytes;
    auto& next = router.m_stack.m_next;
    next = start;
    {
        LocalArray<Point> outer(8);
        assert(outer.data == (Point*)start && next.val() == start+128);
        outer.SetSizeAndGrow(8);
        assert(!heap.live && outer.size == 8);
        outer[7].fields[2] = 72;
        {
            LocalArray<Point> inner(9);
            assert(inner.data == (Point*)(start+128) && next.val() == start+384);
            inner.SetSizeAndGrow(9);
            inner[8].fields[0] = 99;
            Point value{{15,1,2,3}};
            inner.AddBack(value);
            assert(heap.live == 1 && inner.data != inner.saved && inner.capacity == 18);
            assert(inner[8].fields[0] == 99 && inner[9].fields[0] == 15);
            inner.expandBy(12);
            assert(inner.size == 22 && inner.capacity == 36 && heap.live == 1);
            assert(inner[8].fields[0] == 99 && inner[9].fields[3] == 3);
        }
        assert(outer[7].fields[2] == 72 && next.val() == start+128 && !heap.live);
    }
    assert(next.val() == start && !heap.live);
    {
        LocalArray<Point> zero(0);
        assert(next.val() == start && zero.size == 0);
        zero.AddBack(Point{{1,2,3,4}});
        assert(zero.size == 1 && zero.capacity == 1 && heap.live == 1);
    }
    assert(next.val() == start && !heap.live);
    hkMemoryRouter::replaceInstance(nullptr);
}
'''

if __name__ == '__main__':
    run()
