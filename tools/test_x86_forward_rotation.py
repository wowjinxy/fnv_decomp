"""Check 00630BB0 with the native Havok vector operations."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run(tree):
    cl, env = find_msvc('x86')
    owner = unit('src/fallout_shared/havok/teswaterlistener_o2_variant_od_oy_noo2_variant.cpp')
    simd = unit('src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp')
    wheel = unit('src/havok/physics/vehicle/wheelcollide/linearcast/hkpvehiclelinearcastwheelcollide.cpp')
    code = r'''
#include <cassert>
#include "hkVector4.h"
using LocalM128 = __m128;
'''
    for src, tokens in ((owner, ('extern const __m128 DAT_010c71e0 =',)),
                        (simd, ('hkSimdReal::hkSimdReal(const __m128& x)', 'hkSimdReal::getQuad() const')),
                        (wheel, ('LocalM128& hkVector4::getQuad() {', 'LocalM128& hkVector4::getQuad() const {'))):
        for sig in tokens:
            code += next(line for line in src.splitlines() if sig in line) + '\n'
    for sig in ('hkSimdReal hkVector4::dot3(', 'void hkVector4::setAddMul4(',
                'void hkVector4::ComputeValues_00630df0(', 'void hkVector4::broadcast(',
                'void hkVector4::setBroadcast(', 'void hkVector4::SetRotatedDirection('):
        code += function(owner, sig)
    code += r'''
void check(const hkVector4& out, float x, float y, float z, float w) {
    auto eq = _mm_cmpeq_ps(out.m_vComponents, _mm_setr_ps(x, y, z, w));
    assert(_mm_movemask_ps(eq) == 15);
}
int main() {
    hkVector4 q, v, out;
    q.m_vComponents = _mm_setr_ps(0, 0, 0, 1);
    v.m_vComponents = _mm_setr_ps(2, 3, 5, 7);
    out.SetRotatedDirection(q, v);
    check(out, 2, 3, 5, 7);
    q.m_vComponents = _mm_set1_ps(0.5f);
    out.SetRotatedDirection(q, v);
    check(out, 5, 2, 3, 1.5f);
    hkVector4 alias(q);
    alias.SetRotatedDirection(alias, v);
    check(alias, 5, 2, 3, 1.5f);
    v.SetRotatedDirection(q, v);
    check(v, 5, 2, 3, 1.5f);
}
'''
    with TemporaryDirectory(prefix='rotation-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(tree / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'forward rotation, fourth component and both alias cases passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]).resolve())
