"""Exercise scene array Add and SetAtGrow across the Win32 owner boundary."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_nitarray_owner import MAIN


COMMON = r'''
#include <cassert>
#include "NiTArray.h"
#include "fnv_win32_scene_array.h"
template<class T> class NiPointer { public: T* ptr; };
using Item = NiPointer<NiAVObject>;
using Items = NiTArray<Item, NiTNewInterface<Item>>;
static_assert(sizeof(Items)==16);
extern unsigned size, indexWritten;
extern const Item* written;
'''
OBSERVE = r'''
template<> void Items::SetSize(unsigned int n) { size=n; }
template<> void Items::SetAt(unsigned int i, const Item& item) {
    indexWritten=i;
    written=&item;
}
'''
CALLER = r'''
unsigned size, indexWritten;
const Item* written;
template<> Items::NiTArray(unsigned capacity, unsigned step)
    : m_pBase(nullptr), m_usMaxSize(capacity), m_usSize(0), m_usESize(0), m_usGrowBy(step) {}
template<> Items::~NiTArray() {}
int main() {
    Items array(4,3);
    Item item{};
    array.m_usSize=2;
    assert(array.Add(item)==2 && !size && indexWritten==2 && written==&item);
    array.m_usSize=4;
    assert(array.Add(item)==4 && size==7 && indexWritten==4);
    assert(array.SetAtGrow(8,item)==8 && size==11 && indexWritten==8);
}
'''


def run():
    src = source(MAIN + 'nitarray.inl')
    ops = src[src.index('// @fnv 0x004afc50'):src.index('// @fnv 0x00a1e680')]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='array-owner-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(COMMON + OBSERVE + ops)
        (work / 'caller.cpp').write_text(COMMON + CALLER)
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/std:c++17', '/EHsc', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            'owner.cpp', 'caller.cpp', '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(mode, 'Win32 scene array insertion and growth passed')


if __name__ == '__main__':
    run()
