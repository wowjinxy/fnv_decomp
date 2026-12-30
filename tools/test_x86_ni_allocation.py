"""Win32 Gamebryo raw storage with real skin index and native allocator code."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_ni_allocation import CORE


def run():
    skin = source(CORE + 'nimain/niskinpartition.cpp')
    start = skin.index('struct IndexList\n', skin.index('namespace SkinWeights {'))
    indices = skin[start:skin.index('struct Geometry\n', start)]
    assert '::_NiMalloc_00aa1070(4 * size)' in indices
    shader = source(CORE + 'niconsolerenderer/nid3dshaderfactory.cpp')
    first = shader.index('if (m_bCopy)', shader.index('> >::~NiTStringTemplateMap()'))
    release = shader[first:shader.index('\n}', first)]
    check('ni_raw_storage', '\n'.join((r'''
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <cstring>
#include "fnv_native_allocator.h"
''', indices, r'''
struct EntryType { EntryType* m_pkNext; const char* m_key; };
void ReleaseKeys(bool m_bCopy, EntryType** m_ppkHashTable, unsigned m_uiHashSize) {
''', release, r'''
}
int main()
{
    _NiFree_00aa10f0(nullptr);
    for (unsigned n : {0u, 1u, 4u, 0x94u, 0xecu, 8193u}) {
        void* p = _NiMalloc_00aa1070(n);
        assert(p && !(reinterpret_cast<uintptr_t>(p) & 3));
        assert(FnvMemory::Size(p) >= (n ? n : 1));
        memset(p, 0x42, n ? n : 1);
        _NiFree_00aa10f0(p);
    }
    IndexList a;
    for (unsigned i = 0; i < 129; ++i) {
        a.Add(i * 3, a.capacity);
        assert(a.count == i + 1 && a.capacity >= a.count);
        for (unsigned j = 0; j <= i; ++j)
            assert(a.data[j] == 3 * j);
    }
    auto* buffer = a.data;
    a.Resize(a.capacity, a.capacity);
    assert(a.data == buffer && a.capacity == 256);
    a.count = 0;
    a.Resize(0, a.capacity);
    assert(!a.data && !a.capacity);
    EntryType last = {nullptr, "borrowed"};
    EntryType first = {&last, "also borrowed"};
    EntryType* buckets[] = {nullptr, &first};
    ReleaseKeys(false, buckets, 2);
    assert(!strcmp(last.m_key, "borrowed") && first.m_pkNext == &last);
    first.m_key = static_cast<char*>(_NiMalloc_00aa1070(12));
    last.m_key = static_cast<char*>(_NiMalloc_00aa1070(7));
    ReleaseKeys(true, buckets, 2);
}
''')), native_allocator=True)


if __name__ == '__main__':
    run()
