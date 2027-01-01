"""Win32: exercise the compiled room-map destruction sequence with recording policies."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    text = unit('src/bsshader/bsshaderaccumulator.cpp')
    start = text.index('#include "fnv_win32_shader_map.h"')
    end = text.index('// End accumulator room-map destruction.', start)
    code = r'''
#include <cassert>
#include "NiTPointerMap.h"
class NiAVObject {};
using Room = NiTPointerMap<NiAVObject*, bool>;
using Entry = Room::EntryType;
static Entry* buckets[3];
static Entry* order[3];
static unsigned cleared, dropped, freed;
void _NiFree_00aa10f0(void* p) {
    assert(p == buckets && !buckets[0] && !buckets[1] && !buckets[2]);
    assert(cleared == 3 && dropped == 3 && !freed);
    ++freed;
}
''' + text[start:end] + r'''
template<class A, class K, class V>
NiTMapBase<A,K,V>::NiTMapBase(unsigned n) : m_uiHashSize(n), m_ppkHashTable(buckets), m_kItemCount{} {}
template<class K, class V>
NiTPointerMap<K,V>::NiTPointerMap(unsigned n) : NiTMapBase<NiTPointerAllocator<unsigned>,K,V>(n) {}
template<class A, class K, class V>
unsigned NiTMapBase<A,K,V>::KeyToHashIndex(K) const { assert(false); return 0; }
template<class A, class K, class V>
bool NiTMapBase<A,K,V>::IsKeysEqual(K,K) const { assert(false); return false; }
template<class A, class K, class V>
void NiTMapBase<A,K,V>::SetValue(EntryType*,K,V) { assert(false); }
template<class A, class K, class V>
void NiTMapBase<A,K,V>::ClearValue(EntryType* item) {
    assert(cleared == dropped && cleared < 3 && order[cleared] == item);
    assert(m_kItemCount.m_uiCount == 3 && buckets[cleared == 2 ? 2 : 0] == item->m_pkNext);
    ++cleared;
}
template<class K, class V>
NiTMapItem<K,V>* NiTPointerMap<K,V>::NewItem() { assert(false); return nullptr; }
template<class K, class V>
void NiTPointerMap<K,V>::DeleteItem(NiTMapItem<K,V>* item) {
    assert(cleared == dropped + 1 && order[dropped] == item);
    ++dropped;
}
int main() {
    for (int direct = 0; direct < 2; ++direct) {
        cleared = dropped = freed = 0;
        Entry c{}, b{}, a{&b};
        order[0] = buckets[0] = &a;
        order[1] = &b;
        order[2] = buckets[2] = &c;
        {
            Room room(3);
            room.m_kItemCount.m_uiCount = 3;
            if (direct) {
                room.RemoveAll();
                assert(room.m_kItemCount.m_uiCount == 0 && dropped == 3 && !freed);
                room.RemoveAll();
            }
        }
        assert(freed == 1);
    }
}
'''
    with TemporaryDirectory(prefix='shader-map-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'room-map chain, virtual cleanup order and single release passed')


if __name__ == '__main__':
    run()
