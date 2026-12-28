"""Exercise Win32 char* removal using the retained list bodies and a recording pool."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    main = (ROOT / 'src/gamebryo2.2/corelibs/nimain/nitpointerlistbase.inl').read_text(encoding='latin1')
    tail = unit('src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer_noehsc_variant.cpp')
    source = r'''
#include <cassert>
#include "NiTListItem.h"
#include "NiTPointerAllocator.h"
#include "NiTPointerListBase.h"
using Node = NiTListItem<char*>;
using List = NiTPointerListBase<NiTPointerAllocator<unsigned int>, char*>;
static Node* released;
static unsigned tailLocks;
template<class T> struct PoolAllocatorBase {
    struct LockState {
        void Lock(int) { ++tailLocks; }
        void Unlock() { assert(tailLocks == 1); --tailLocks; }
    };
    inline static LockState ms_kPoolState;
    inline static Node* ms_pFreeList;
};
template<> void NiTPointerAllocator<unsigned>::Deallocate(void* p) {
    assert(!released);
    released = static_cast<Node*>(p);
    assert(!released->m_element);
}
'''
    source += 'template <>\n' + function(tail, 'char* NiTPointerListBase<NiTPointerAllocator<unsigned int>, char*>::RemoveTail()')
    source += 'template <>\n' + function(main, 'inline void NiTPointerListBase<NiTPointerAllocator<unsigned int>, char*>::DeleteItem(')
    for method in ('RemoveHead', 'RemovePos'):
        source += function(main, 'template<class Allocator, class T> T NiTPointerListBase<Allocator,T>::' + method + '(')
    source += r'''
int main() {
    static_assert(sizeof(List) == 12 && sizeof(Node) == 12);
    char payload[] = "abcd";
    Node d{nullptr, nullptr, payload+3}, c{&d, nullptr, payload+2};
    Node b{&c, nullptr, payload+1}, a{&b, nullptr, payload};
    b.m_pkPrev = &a;
    c.m_pkPrev = &b;
    d.m_pkPrev = &c;
    List list{};
    list.m_pkHead = &a;
    list.m_pkTail = &d;
    list.m_kItemCount.m_uiCount = 4;
    void* pos = &b;
    assert(list.RemovePos(pos) == payload+1 && pos == &c && released == &b);
    assert(a.m_pkNext == &c && c.m_pkPrev == &a && list.m_kItemCount.m_uiCount == 3);
    released = nullptr;
    pos = &a;
    assert(list.RemovePos(pos) == payload && pos == &c && released == &a);
    assert(list.m_pkHead == &c && !c.m_pkPrev && list.m_kItemCount.m_uiCount == 2);
    released = nullptr;
    pos = &d;
    assert(list.RemovePos(pos) == payload+3 && !pos && !released);
    assert(!tailLocks && PoolAllocatorBase<unsigned>::ms_pFreeList == &d && !d.m_element);
    assert(list.m_pkTail == &c && !c.m_pkNext && list.m_kItemCount.m_uiCount == 1);
    pos = &c;
    assert(list.RemovePos(pos) == payload+2 && !pos && released == &c);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    assert(payload[0]=='a' && payload[1]=='b' && payload[2]=='c' && payload[3]=='d');
}
'''
    with TemporaryDirectory(prefix='list-removal-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(source, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'middle, head, tail and last removal passed')


if __name__ == '__main__':
    run()
