"""Read binary archives and display geometry with the Win32 reader and allocator."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_archive import ARCHIVE, DISPLAY
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-archive-') as folder:
        temp = Path(folder)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [ARCHIVE, DISPLAY], 'x86')
        assert '#include "fnv_win32_hk_display_read.inl"' in (src / DISPLAY).read_text(encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_archive_smoke.cpp'), str(src / ARCHIVE),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'archive reads, swap, ownership and display geometry passed')


if __name__ == '__main__':
    main()
