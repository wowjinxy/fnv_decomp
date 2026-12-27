"""Use the native three-vector method across translation units, including aliases."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_vector_owner import OWNER, VECTOR


MAIN = r'''
#include "hkVector4.h"
#include <cassert>
static_assert(sizeof(hkVector4)==16);
int main() {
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
    body, = VECTOR.finditer(source(path.relative_to(ROOT).as_posix()))
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-vector-op-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text('#include "hkVector4.h"\n' + body.group())
        (work / 'caller.cpp').write_text(MAIN)
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'owner.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 vector add-multiply lanes and output aliasing passed')


if __name__ == '__main__':
    run()
