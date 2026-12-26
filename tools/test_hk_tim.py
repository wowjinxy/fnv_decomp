"""Exercise the generated Win32 agent cache invalidation routine."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree
from x64_hk_tim import TIM


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-tim-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [TIM], 'x86')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + str(src / 'include'), str(ROOT / 'tools/x64/hk_tim_smoke.cpp'),
                            str(src / TIM), '/Fe:' + str(exe)], cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'all agent commands and callback offsets passed')


if __name__ == '__main__':
    main()
