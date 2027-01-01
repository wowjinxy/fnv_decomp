"""Win32 E754BC / E75BCA: precache buckets, collisions and shutdown ownership."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree


def run(tree=None):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='precache-map-') as folder:
        work = Path(folder)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'owner.cpp').write_text(OWNER, encoding='ascii')
        (work / 'caller.cpp').write_text(CALLER, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/std:c++17',
                                '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(ROOT / 'tools/x64'), '/I' + str(tree / 'include'),
                                '/FI' + str(tree / 'include/fnv_x64.h'),
                                'owner.cpp', 'caller.cpp', allocator, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'precache map and shutdown passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


OWNER = r'''
#include <cassert>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_precache.inl"
void check(FnvPrecache::Map&);
int main()
{
    void* buckets;
    {
        FnvPrecache::Map map{37};
        buckets = map.m_ppkHashTable;
        assert(FnvMemory::Size(buckets) >= 0x94);
        check(map);
        assert(map.m_ppkHashTable == buckets && FnvMemory::Size(buckets));
    }
    assert(!FnvMemory::Size(buckets));
}
'''

# The other renderer units see declarations only, even for the map methods.
CALLER = r'''
#include <cassert>
#include <initializer_list>
#include <new>
#include "fnv_win32_precache.h"
#include "fnv_native_allocator.h"
#include "NiMemObject.h"

namespace P = FnvPrecache;
static unsigned owner = 0x12344fff;
static P::Entry* record(unsigned stream, P::Entry* next = nullptr)
{
    auto* data = reinterpret_cast<NiGeometryData*>(&owner);
    return ::new (NiMemObject::operator new(sizeof(P::Entry))) P::Entry{
        data, nullptr, nullptr, nullptr, 0, 0, nullptr, stream, next};
}

void check(P::Map& map)
{
    assert(map.m_uiHashSize == 37 && !map.m_kItemCount.m_uiCount && !map.GetFirstPos());
    P::Purge(map);
    P::Entry* first = record(0);
    P::Entry* second = record(1, first);
    P::Entry* collision = record(2);
    P::Entry* other = record(3);
    map.SetAt(0, first);
    map.SetAt(37, collision);
    map.SetAt(0, second);
    map.SetAt(75, other);
    P::Entry* found = nullptr;
    assert(map.GetAt(0, found) && found == second && found->next == first);
    assert(!map.GetAt(74, found) && found == second);
    assert(map.m_kItemCount.m_uiCount == 3);
    assert(map.m_ppkHashTable[0]->m_key == 37 && map.m_ppkHashTable[0]->m_pkNext->m_key == 0);
    auto* last = map.m_ppkHashTable[1];
    void* pos = map.GetFirstPos();
    for (unsigned expected : {37u, 0u, 75u}) {
        unsigned key;
        assert(pos);
        map.GetNext(pos, key, found);
        assert(key == expected && found);
    }
    assert(!pos);
    P::Purge(map);
    assert(!map.GetFirstPos() && !map.m_kItemCount.m_uiCount);
    for (auto* item : {first, second, collision, other})
        assert(!FnvMemory::Size(item));
    assert(owner == 0x12344fff);

    // B601A0 recycles only map nodes. E74120 owns the separate deletion chain.
    auto* detached = record(0);
    map.SetAt(1, detached);
    assert(map.m_ppkHashTable[1] == last);
    assert(!map.RemoveAt(2));
    map.RemoveAll();
    assert(!map.GetFirstPos() && FnvMemory::Size(detached));
    P::Dispose(detached);
    assert(!FnvMemory::Size(detached));
    P::Purge(map);
}
'''


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, help='Reuse a prepared Win32 source tree read-only')
    args = parser.parse_args()
    run(args.tree.resolve() if args.tree else None)
