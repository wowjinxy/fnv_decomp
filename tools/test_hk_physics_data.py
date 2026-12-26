"""Check Win32 physics snapshot lifecycle using the production allocator."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_snapshot import AGGREGATES, PHYSICS_CLASS
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-data-') as folder:
        temp = Path(folder)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [PHYSICS_CLASS, AGGREGATES], 'x86')
        assert 'fnv_win32_hk_physics_info.inl' in (src / AGGREGATES).read_text(encoding='latin1')
        assert 'fnv_win32_hk_physics_data.inl' in (src / PHYSICS_CLASS).read_text(encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_physics_data_smoke.cpp'),
                            str(src / PHYSICS_CLASS),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'physics data, configuration, system references and buffer ownership passed')


if __name__ == '__main__':
    main()
