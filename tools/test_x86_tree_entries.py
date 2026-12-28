"""Win32 segment initialization and capsule-display heap writes."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_tree_entries import BRANCH, DISPLAY, RTM, STAGE
from x86_display_capsule import CTOR


def run():
    branch, display = unit(BRANCH), unit(DISPLAY)
    assert 'FUN_00b130a0' not in unit(STAGE)
    assert 'FUN_00d22dc0' not in unit(RTM)
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
#include <xmmintrin.h>
#include "fnv_win32_capsule_layout.h"
alignas(16) unsigned char storage[176];
int calls;
struct TestRouter {
    static TestRouter& getInstance() { static TestRouter r; return r; }
    TestRouter& heap() { return *this; }
    void* blockAlloc(int bytes) {
        assert(bytes==144 && !calls);
        ++calls;
        return storage+16;
    }
};
'''
    assert 'FnvPhysics::createCapsule(&a, &b, out.unk04, 6, 1)' in display
    assert 'FnvPhysics::capsuleMesh(sub)' in display
    # Check the allocation write in isolation; test_x86_display_capsule checks
    # the actual layout, constructor, dispatch, and sized deletion together.
    allocation = definition(unit(CTOR), 'void* FUN_00d22dc0::operator new(')
    code += allocation.replace('hkMemoryRouter::getInstance()', 'TestRouter::getInstance()') + '\n'
    # Only the constructors used below: omit unrelated transform operations.
    code += branch[branch.index('struct BranchPoint\n'):branch.index('    void Normalize_00b12790(')] + '};\n'
    start = branch.index('struct CRotTransform //')
    code += branch[start:branch.index('    CRotTransform(float', start)] + '};\n'
    code += branch[branch.index('struct FUN_00b130a0\n'):branch.index('struct BranchRandom\n')]
    code += r'''
int main() {
    static_assert(sizeof(FUN_00d22dc0)==144);
    memset(storage,0x71,sizeof storage);
    assert(FUN_00d22dc0::operator new(sizeof(FUN_00d22dc0))==storage+16);
    assert(calls==1);
    for (int i=0;i<176;++i)
        assert(storage[i]==(i==20 ? 144 : i==21 ? 0 : 0x71));
    memset(storage,0x71,sizeof storage);
    for (int j=0;j<2;++j) {
        auto p = ::new(storage+16+72*j) FUN_00b130a0;
        assert(p->direction.x==0 && p->direction.y==0 && p->direction.z==0);
        assert(p->position.x==0 && p->position.y==0 && p->position.z==0);
        float m[9];
        memcpy(m, &p->matrix, sizeof m);
        for (int i=0;i<9;++i) assert(m[i]==(i%4==0 ? 1.f : 0.f));
    }
    for (int i=0;i<176;++i) {
        int k=(i-16)%72;
        if (i<16 || i>=160 || (k>=24 && k<28) || k>=64)
            assert(storage[i]==0x71);
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='tree-entry-') as folder:
        work = Path(folder)
        (work / 'entry.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            'entry.cpp', '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'segment and display allocation passed')


if __name__ == '__main__':
    run()
