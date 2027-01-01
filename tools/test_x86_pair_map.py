"""Win32 production 64-bit pair map: storage, collisions and erase order."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_pair_map import INSERT, LOOKUP, MAP


def bodies():
    insert, lookup, table = map(source, (INSERT, LOOKUP, MAP))
    return '\n'.join([
        insert[insert.index('struct CB1BC0MapOperations'):insert.index('#include "hkMemoryRouter.h"', insert.index('    return isNewKey;'))],
        lookup[lookup.index('template <typename KEY> struct MapOps'):lookup.index('namespace fnv_00ca2140')],
        table[table.index('// @fnv 0x00cb1e40'):table.index('struct HashEntryTable')],
        table[table.index('// @fnv 0x00cb1e00'):table.index('struct hkMapPairCB18')],
        table[table.index('typedef unsigned __int64 hkUint64CB1C'):table.index('struct hkMemoryAllocatorCB1F;')],
    ])


def check(name, code, headers=(), *, native_allocator=False, companions=()):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-pair-') as folder:
        work = Path(folder)
        cpp = work / (name + '.cpp')
        for header in headers:
            (work / Path(header).name).write_text(source(header), encoding='latin1')
        cpp.write_text(code, encoding='ascii')
        sources = [cpp.name]
        for i, body in enumerate(companions):
            unit = work / f'{name}_{i}.cpp'
            unit.write_text(body, encoding='ascii')
            sources.append(unit.name)
        extra = []
        if native_allocator:
            from link_x64 import compile_allocator
            from x64_sources import prepare_selected_tree
            generated = work / 'generated'
            prepare_selected_tree(ROOT, generated, [], 'x86')
            extra = ['/Zc:sizedDealloc-', compile_allocator(cl, env, work, generated)]
        images = []
        try:
            for mode in ('Od', 'O2'):
                exe = work / (mode + '.exe')
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                                '/I' + str(work), '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                                *extra, *sources, '/Fe:' + str(exe)], cwd=work, env=env, check=True)
                images.append(exe)
                subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
                print('Win32', mode, name, 'passed', flush=True)
        finally:
            # Both modes have distinct paths. Let the first image finish
            # scanning while the second runs. A scanner can hold an image
            # for over three minutes; share one deadline across both.
            deadline = time.monotonic() + 240
            for exe in images:
                release_image(exe, timeout=max(0, deadline - time.monotonic()))


def run():
    check('pair_map', r'''
#include <cassert>
#include "fnv_win32_pair_map.h"

struct HeapData {
    CB1BC0Pair a[8], b[16];
    int allocs, frees, empty;
};
class hkMemoryAllocator : public HeapData {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int size) {
        if (++allocs == 1) { assert(size==128); return a; }
        assert(size==256 && allocs==2);
        return b;
    }
    virtual void blockFree(void* block, int size) {
        if (!block) { assert(size==0); ++empty; return; }
        if (block==a) assert(size==128);
        else {
            assert(block==b && size==256);
            for (auto& entry:b) assert(entry.key==CB1BC0Key(-1));
        }
        ++frees;
    }
};
''' + bodies() + r'''
int main() {
    hkMemoryAllocator heap{};
    CB1BC0Map m{nullptr, 0, -1};
    assert(m.RemoveKey(12)==1 && m.FindValueForKey(8,9)==9);
    m.ClearAndDeallocate(heap);
    assert(heap.empty==1);
    m.ResizeToFit(heap,0);
    assert(heap.empty==2 && m.m_iPairCount==7 && !m.m_iCapacityFlags);
    // Same low word: probe indices 7,0,1. Remove across the wrap.
    CB1BC0Key keys[6];
    for (unsigned i=0;i<6;++i) keys[i]=(CB1BC0Key(i)<<32) | 0x70;
    for (unsigned i=0;i<3;++i) {
        assert(m.InsertKeyValue(heap, keys[i], i+12)==1);
        assert(m.FindKey(keys[i])==int((i+7)&7));
    }
    assert(m.InsertKeyValue(heap,keys[2],keys[5])==0 && m.m_iCapacityFlags==3);
    assert(m.RemoveKey(keys[0])==0 && m.RemoveKey(keys[0])==1);
    assert(m.FindValueForKey(keys[2],0)==keys[5] && m.FindValueForKey(keys[1],0)==13);
    for (unsigned i=3;i<6;++i) assert(m.InsertKeyValue(heap,keys[i],i)==1);
    assert(heap.frees==1 && m.m_iPairCount==15 && m.m_iCapacityFlags==5);
    assert(m.FindValueForKey(keys[2],0)==keys[5]);
    int slot=m.FindKey(keys[2]);
    m.ClearAndDeallocate(heap);
    assert(heap.frees==2 && !m.m_iCapacityFlags && heap.b[slot].val==keys[5]);

    CB1BC0Pair ext[8]{};
    for (auto& e:ext) e.key=-1;
    CB1BC0Map borrowed{ext,int(0x80000000u),7};
    assert(borrowed.InsertKeyValue(heap,keys[0],117));
    borrowed.ClearAndDeallocate(heap);
    assert(ext[7].key==CB1BC0Key(-1) && ext[7].val==117);
    assert(unsigned(borrowed.m_iCapacityFlags)==0x80000000u && heap.frees==2);
    hkMemoryAllocator second{};
    borrowed.ResizeToFit(second,2);
    assert(!second.frees && !second.empty && !borrowed.m_iCapacityFlags);
    borrowed.ClearAndDeallocate(second);
    assert(second.frees==1);
}
''')


if __name__ == '__main__':
    run()
