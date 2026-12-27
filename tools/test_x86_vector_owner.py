"""Use the native three-vector method across translation units, including aliases."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_vector_owner import OWNER, VECTOR
from x86_curve_owners import definition
from x64_quat_normalize import VECTOR as PACKET


HEADER = r'''
#include "hkVector4.h"
#include "fnv_win32_scalar_packet.h"
'''
MAIN = r'''
#include <cassert>
static_assert(sizeof(hkVector4)==16);
int main() {
    hkVector4 x, y;
    x.m_vComponents=_mm_setr_ps(1,2,3,4);
    for (int lane=-1; lane<=4; ++lane) {
        y=x;
        y.setBroadcast(y,lane);
        const __m128 expected=lane<0 || lane>3 ? x.m_vComponents : _mm_set1_ps(float(lane+1));
        assert(_mm_movemask_ps(_mm_cmpeq_ps(y.m_vComponents,expected))==15);
    }
    hkSimdReal scalar(_mm_setr_ps(-2,7,8,9));
    y.setMul4(scalar,y);
    assert(y.x==-2 && y.y==-4 && y.z==-6 && y.w==-8);
    x.setMul4(y,x);
    assert(x.x==-2 && x.y==-8 && x.z==-18 && x.w==-32);
    for (int dest=0; dest<4; ++dest) {
        hkVector4 v[4];
        v[0].m_vComponents=_mm_setr_ps(1,2,3,4);
        v[1].m_vComponents=_mm_setr_ps(-4,6,0,8);
        v[2].m_vComponents=_mm_setr_ps(2,0.5f,19,-1);
        v[dest].setAddMul4(v[0],v[1],v[2]);
        assert(v[dest].x==-7 && v[dest].y==5 && v[dest].z==3 && v[dest].w==-4);
    }
}
'''


def run():
    path, = (ROOT / 'src').rglob(OWNER)
    owner = source(path.relative_to(ROOT).as_posix())
    body, = VECTOR.finditer(owner)
    ops = [definition(owner, 'void hkVector4::' + prefix) for prefix in
           ('setMul4(const hkSimdReal&', 'setBroadcast(')]
    broadcast = definition(source(PACKET), 'S00561240_Vector* S00561240_Vector::hkSimdReal_broadcast(')
    simd = source('src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp')
    ctor = next(line for line in simd.splitlines() if 'hkSimdReal::hkSimdReal(const __m128& x)' in line)
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-vector-op-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text(HEADER + '\n'.join([body.group(), *ops]))
        (work / 'packet.cpp').write_text(HEADER + broadcast)
        (work / 'caller.cpp').write_text(HEADER + ctor + MAIN)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            'owner.cpp', 'packet.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 broadcast, multipliers, add-multiply and aliasing passed')


if __name__ == '__main__':
    run()
