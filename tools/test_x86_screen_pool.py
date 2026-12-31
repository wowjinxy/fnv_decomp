"""Win32 screen pool with real array growth, return, and deletion paths."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_screen_pool import TEXTURE, ALLOCATE, GROW, RETURN, SCREEN


def run():
    grow, allocate, release = map(source, (GROW, ALLOCATE, RETURN))
    check('screen_pool', '\n'.join([
        '#include <cassert>\n#include <new>\n#include "fnv_win32_screen_pool.inl"',
        source('src/unmapped/nitset.cpp'),
        method(source('src/gamebryo2.2/corelibs/nianimation/nicontrollersequence.cpp'),
               'unsigned int ActiveArray::FindOrAdd('),
        method(source(TEXTURE), 'void __cdecl NiScreenGeometryData__SDMInit()'),
        method(allocate, 'void* Element91950::operator new[]('),
        method(allocate, 'Element91950* AllocateScreenElements('),
        grow[grow.index('Element91950::Element91950() noexcept'):grow.index('void __cdecl NiFreeAlias(void*);', grow.index('Element91950::'))],
        method(grow, 'void ScreenElementPool::AppendItems('),
        '#include "NiTArray.h"',
        release[release.index('template <class T, class A> inline NiTArray<T,A>::~NiTArray()'):
                release.index('class S911d0_Base')],
        r'''
template<class T, class A> NiTArray<T,A>::NiTArray(unsigned n, unsigned step)
    : m_pBase(static_cast<T*>(_NiMalloc_00aa1070(n*sizeof(T)))), m_usMaxSize(n),
      m_usSize(0), m_usESize(0), m_usGrowBy(step) {}
struct FUN_00a911d0 {
    NiTArray<Element91950*, NiTMallocInterface<Element91950*>> m_kEntries{3,1};
    ~FUN_00a911d0();
};
''',
        method(source(SCREEN), 'template <> __declspec(noinline) void NiTArray<Element91950*'),
        method(release, 'FUN_00a911d0::~FUN_00a911d0()'),
        TEST,
    ]), headers=('include/NiTArray.h',), native_allocator=True)


TEST = r'''
int main() {
    assert(!g_screenElementPool);
    DestroyGlobalPool();
    NiScreenGeometryData__SDMInit();
    auto* pool = g_screenElementPool;
    auto& list = pool->available;
    assert(!pool->blocks && !list.items && !list.size && !list.capacity);
    assert(pool->initialBatch == 8 && pool->nextBatch == 8);
    auto* first = pool->Get();
    auto* a = pool->blocks;
    assert(a->elements == first && a->count == 8 && !a->next);
    assert(list.size == 7 && list.capacity == 8 && pool->nextBatch == 16);
    assert(reinterpret_cast<unsigned*>(first)[-1] == 8);
    for (int i = 7; i; --i) {
        auto* e = pool->Get();
        assert(e == first + i && !e->vertices && !e->sets);
        assert(!e->points && !e->colors && !e->textures);
    }
    auto* second = pool->Get();
    assert(pool->blocks->next == a && pool->blocks->elements == second);
    assert(pool->blocks->count == 16 && pool->nextBatch == 32 && pool->initialBatch == 8);
    assert(list.size == 15 && list.capacity == 16);
    first->vertices = 12;
    first->sets = 2;
    first->points = static_cast<NiPoint2*>(FnvMemory::Allocate(96));
    first->colors = static_cast<NiColorA*>(FnvMemory::Allocate(192));
    first->textures = static_cast<NiPoint2*>(FnvMemory::Allocate(192));
    second->points = static_cast<NiPoint2*>(FnvMemory::Allocate(8));
    auto* old = first->points;
    {
        FUN_00a911d0 geometry;
        geometry.m_kEntries.SetAt(0, first);
        geometry.m_kEntries.SetAt(1, nullptr);
        geometry.m_kEntries.SetAt(2, second);
    }
    assert(list.size == 17 && list.capacity == 32);
    assert(list.items[15] == first && list.items[16] == second);
    assert(list.FindOrAdd(first) == 15 && list.size == 17);
    assert(first->points == old && first->vertices == 12 && first->sets == 2);
    // Isolate the two PC cleanup paths; do not release stale addresses twice.
    first->points = first->textures = second->points = nullptr;
    first->colors = nullptr;
    first[4].colors = static_cast<NiColorA*>(FnvMemory::Allocate(16));
    DestroyGlobalPool();
    assert(g_screenElementPool == pool);
    NiScreenGeometryData__SDMInit();
    assert(!g_screenElementPool->blocks);
    DestroyGlobalPool();
}
'''


if __name__ == '__main__':
    run()
