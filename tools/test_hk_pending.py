"""Win32 C91120/C91140: verify count clear before each dispatch, including requeue."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_hk_pending import WORLD, QUEUE
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-pending-') as folder:
        tmp = Path(folder)
        src = tmp / 'sources'
        world = WORLD + 'hkpworld.cpp'
        prepare_selected_tree(ROOT, src, [world, QUEUE], 'x86')
        wrappers = (src / world).read_text(encoding='latin1')
        for operation in ('operations', 'bodies'):
            assert f'FnvContactWorldDispatch::{operation}(' in wrappers
        assert '#include "fnv_win32_hk_pending.inl"' in (src / QUEUE).read_text(encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = tmp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_pending_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=tmp, env=env, check=True)
            subprocess.run([exe], cwd=tmp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'world queue dispatch and requeue checks passed')


if __name__ == '__main__':
    main()
