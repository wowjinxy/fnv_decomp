"""Exercise the generated Gamebryo smart-pointer operations with observed ownership."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_pointer_lifetime import GRASS, MOVER, SHADER


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-pointer-') as tmp:
        out = Path(tmp)
        (out / 'NiPointer.h').write_text(source('include/NiPointer.h'), encoding='latin1')
        text = r'''
#include <cassert>
#define FNV_X86_POINTER_DTOR
#define FNV_X86_POINTER_ASSIGN
#include "NiPointer.h"
struct NiAVObject {
    NiPointer<NiAVObject>* slot;
    int refs, calls;
    void DecRefCount() { ++calls; assert(slot->m_pObject==this && refs>0); --refs; }
    void IncRefCount() { ++calls; assert(slot->m_pObject==this); ++refs; }
};
struct NiNode {
    int refs;
    void DecRefCount() { assert(refs>0); --refs; }
};
template <class T> NiPointer<T>::NiPointer() : m_pObject(nullptr) {}
static_assert(sizeof(NiPointer<NiNode>)==4 && sizeof(NiPointer<NiAVObject>)==4);
'''
        for path, start in ((MOVER, 'template NiPointer<NiNode>::~NiPointer();'),
                            (SHADER, 'template NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);')):
            assert source(path).count(start) == 1
            text += start + '\n'
        text += definition(source(GRASS), 'static void ClearGrassReference(')
        text += r'''
int main() {
    NiNode node{2};
    { NiPointer<NiNode> p; p.m_pObject = &node; }
    { NiPointer<NiNode> empty; }
    assert(node.refs==1);
    NiAVObject a{}, b{};
    {
        NiPointer<NiAVObject> p;
        a.slot = b.slot = &p;
        assert(&(p = &a)==&p && a.refs==1 && a.calls==1);
        p = &a;
        assert(a.refs==1 && a.calls==1);
        p = &b;
        assert(a.refs==0 && a.calls==2 && b.refs==1 && b.calls==1);
        p = nullptr;
        assert(!p.m_pObject && b.refs==0 && b.calls==2);
        p = &a;
        ClearGrassReference(p);
        ClearGrassReference(p);
        assert(!p.m_pObject && !a.refs && a.calls==4);
        p = &b;
    }
    assert(!b.refs && b.calls==4);
}
'''
        cpp = out / 'pointer.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: release/store/acquire, self-assignment and cleanup passed')


if __name__ == '__main__':
    run()
