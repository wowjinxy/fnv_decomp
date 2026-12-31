"""PC 0043A080, 00A8A200, 00A8A240: distinct lists and block ownership."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_scene_defaults import SDM


def run():
    main = source(SDM)
    cleanup = main[main.index('// @fnv 0x00a8a200'):main.index('#include "fnv_win32_material_registry.h"')]
    check('pointer_pool_shutdown', r'''
#include <cassert>
#include <cstdlib>
#include "fnv_native_pointer_pool.inl"

static void* expected[4];
static int released;
void __cdecl operator delete(void* p) noexcept {
    if (released < 4 && p == expected[released]) ++released;
    else for (auto* ptr : expected) assert(!ptr || ptr != p);
    free(p);
}
void* __cdecl operator new(size_t n) {
    if (auto* p = malloc(n)) return p;
    throw std::bad_alloc();
}
void __cdecl operator delete(void* p, size_t) noexcept { ::operator delete(p); }
''' + cleanup + r'''
int main() {
    auto& pool = FormPointerPool();
    NiTPointerAllocator<unsigned> a;
    auto* first = static_cast<char*>(a.Allocate());
    auto* old = pool.blocks;
    assert(first == reinterpret_cast<char*>(old) + 12 && !old->previous);
    for (unsigned i = 1; i < 2047; ++i)
        assert(a.Allocate() == first + i * 12);
    assert(!pool.free && pool.blocks == old);
    void* second = a.Allocate();
    assert(pool.blocks->previous == old);
    a.Deallocate(first);
    a.Deallocate(second);
    using namespace fnv_single_thread_pool;
    Node* tail = new Node{};
    blocks = new Node{tail};
    freeHead = tail;
    expected[0] = pool.blocks;
    expected[1] = old;
    expected[2] = blocks;
    expected[3] = tail;
    NiTAbstractPoolAllocator_unsigned_int__SDMShutdown();
    NiTAbstractPoolAllocator_unsigned_int__SDMShutdown();
    assert(released == 2 && blocks == expected[2] && freeHead == tail);
    assert(!pool.free && !pool.blocks);
    expected[0] = expected[1] = nullptr;
    a.Allocate();
    assert(pool.blocks && !pool.blocks->previous && pool.free);
    NiTAbstractPoolAllocatorSingleThread_unsigned_int__SDMShutdown();
    NiTAbstractPoolAllocatorSingleThread_unsigned_int__SDMShutdown();
    assert(released == 4 && !blocks && !freeHead && pool.blocks && pool.free);
    NiTAbstractPoolAllocator_unsigned_int__SDMShutdown();
    assert(!pool.blocks && !pool.free);
}
''')


if __name__ == '__main__':
    run()
