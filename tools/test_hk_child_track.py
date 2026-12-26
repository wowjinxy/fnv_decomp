"""Exercise Win32 child sectors, actual lifecycle callbacks and native memory services."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_child_track import ONE, STAGE, CONVEX
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-child-track-') as folder:
        tmp = Path(folder)
        src = tmp / 'sources'
        prepare_selected_tree(ROOT, src, [ONE, STAGE, CONVEX], 'x86')
        machine, wrappers = [(src / p).read_text(encoding='latin1') for p in (ONE, STAGE)]
        code = machine[machine.index('struct BlockPoolBlock\n'):machine.index('struct S_00da40e0_Bool\n')]
        code += 'struct S_00da40e0_CdBody;\n'
        code += machine[machine.index('struct S_00da40e0_ShapeKeyPair\n'):machine.index('struct S_00da40e0_FilterHolder;')]
        destroy = machine.index('static_assert(offsetof(S_00da40e0_Dispatcher,')
        code += machine[destroy:machine.index('#include <string.h>', destroy)]
        for marker in ('// @fnv 0x00da6fa0', '// @fnv 0x00da6dc0'):
            code += function(wrappers, marker)
        code += machine[machine.index('inline void hkVector4::setZero4'):machine.index('static void* __cdecl Da35Search')]
        convex = (src / CONVEX).read_text(encoding='latin1')
        for marker in ('// @fnv 0x00d32b20', '// @fnv 0x00d32b40'):
            code += function(convex, marker)
        (tmp / 'child.inl').write_text(code, encoding='latin1')
        support = native_support(cl, env, tmp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = tmp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode, '/Zc:sizedDealloc-',
                            '/I' + folder, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_child_track_smoke.cpp'), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=tmp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'child sectors, ownership, timestamps, normals and destroy callbacks passed')


if __name__ == '__main__':
    main()
