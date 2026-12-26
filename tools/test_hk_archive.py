"""Read binary archives and display geometry with the Win32 reader and allocator."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_archive import ARCHIVE, COMMON, DISPLAY, ISTREAM, MEMORY_READER
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-archive-') as folder:
        temp = Path(folder)
        router = COMMON + 'base/memory/router/hkmemoryrouter.cpp'
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [ARCHIVE, DISPLAY, ISTREAM, MEMORY_READER, router], 'x86')
        assert '#include "fnv_win32_hk_display_read.inl"' in (src / DISPLAY).read_text(encoding='latin1')
        alloc = (src / router).read_text(encoding='latin1')
        (temp / 'easy.inl').write_text('\n'.join(function(alloc, '// @fnv 0x00' + a)
                                                  for a in ('c85690', 'c856c0')), encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_archive_smoke.cpp'),
                            *[str(src / unit) for unit in (ARCHIVE, MEMORY_READER, ISTREAM)],
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'file/memory streams, seek, ownership, swap and display geometry passed')


if __name__ == '__main__':
    main()
