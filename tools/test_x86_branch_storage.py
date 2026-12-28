"""Exercise the Windows flare RNG and eight-byte record allocator."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_branch_storage import ALLOC, BRANCH, CAMERA, FLARES, RANGE, VECTOR
from x86_curve_owners import definition


def run():
    branch, flares, camera, vector = map(unit, (BRANCH, FLARES, CAMERA, VECTOR))
    assert RANGE in flares and flares.count('Branch_GetRandomFloatInRange(') == 6
    assert 'AllocationError' not in vector and ALLOC + ';' in vector
    code = r'''
#include <cassert>
#include <cstdlib>
#include <cmath>
#include <initializer_list>
#include <new>
'''
    code += definition(branch, 'float Branch_GetRandomFloatInRange(') + '\n'
    code += definition(camera, 'struct FUN_00b42980\n') + ';\n'
    code += definition(camera, ALLOC + '\n')
    code += r'''
int main() {
    static_assert(sizeof(FUN_00b42980)==8);
    unsigned seed = 77;
    srand(seed);
    for (int i=0; i<256; ++i) {
        seed = seed * 0x343fdu + 0x269ec3u;
        float fraction = float(((seed >> 16) & 32767) / 32767.0);
        float lo = (i & 1) ? 4.f : -4.f;
        float hi = (i & 2) ? lo : -lo;
        assert(std::fabs(Branch_GetRandomFloatInRange(lo, hi) -
                         (lo + fraction * (hi - lo))) <= 0.000001f);
    }
    for (unsigned i=0; i<10; ++i) {
        auto p = static_cast<unsigned char*>(Runtime_UpdateState_00b42df0(i,nullptr));
        assert(p);
        if (i) p[8*i-1]=123;
        ::operator delete(p);
    }
    for (unsigned n : {0x20000000u,0xffffffffu}) {
        try {
            ::operator delete(Runtime_UpdateState_00b42df0(n,nullptr));
            assert(false);
        } catch (const std::bad_alloc&) {}
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='tree-storage-') as folder:
        work = Path(folder)
        (work / 'branch.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            'branch.cpp', '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'flare sequence and record storage passed')


if __name__ == '__main__':
    run()
