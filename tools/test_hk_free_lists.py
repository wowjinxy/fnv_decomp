"""Run the generated Win32 free list and embedded size table in isolation."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from x64_hk_free_lists import FREELIST, FREE_ALLOC
from x64_sources import prepare_selected_tree


def list_methods(src):
    fl = (src / FREELIST).read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_freelist.inl"' in fl
    parts = [fl[fl.index('struct FreeAllocator\n'):fl.index('// Walks the free list, checking')]]
    for name in ('dd73d0', 'dd74b0', 'dd71c0', 'dd7200', 'dd7360', 'dd73f0',
                 'dd7540', 'dd7480', 'dd7140', 'dd72a0', 'dd7430'):
        parts.append(function(fl, '// @fnv 0x00' + name))
    return '\n'.join(parts)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-free-list-') as tmp:
        scratch = Path(tmp)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = scratch / 'sources'
            prepare_selected_tree(ROOT, src, [FREELIST, FREE_ALLOC], 'x86')
        pool = (src / FREE_ALLOC).read_text(encoding='latin1')
        assert 'pools.populate(' in pool and 'pools.reset();' in pool
        (scratch / 'methods.inl').write_text(list_methods(src), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = scratch / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + tmp, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_free_lists_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=scratch, env=env, check=True)
            subprocess.run([exe], cwd=scratch, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'free-list table, block reuse and release passed')


if __name__ == '__main__':
    main()
