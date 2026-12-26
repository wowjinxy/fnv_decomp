"""Run the generated Win32 large-block allocator with a controlled page provider."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_vector_checks import release_image
from test_hk_free_lists import list_methods
from x64_hk_free_lists import FREELIST, LARGE, STAGE
from x64_hk_pages import BASE, THREAD, PAGES
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    stats = STAGE[:-4] + '_rtm_variant.cpp'
    with TemporaryDirectory(prefix='hk-large-') as tmp:
        scratch = Path(tmp)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = scratch / 'sources'
            prepare_selected_tree(ROOT, src, [FREELIST, LARGE, STAGE, stats, BASE, THREAD, PAGES], 'x86')
        (scratch / 'methods.inl').write_text(list_methods(src), encoding='latin1')
        block = (src / LARGE).read_text(encoding='latin1')
        # Exclude unrelated hkIArchive cleanup, not any allocator code.
        block = block[block.index('inline unsigned int hkLargeBlockAllocator::Chunk::'):]
        block = block[:block.index('extern int DAT_0102e388')] + block[block.index('// @fnv 0x00dd8a90'):]
        for path, address in ((BASE, 'd60540'), (THREAD, 'd60500'), (STAGE, 'dd8d40'), (STAGE, 'dd8c20'),
                              (stats, 'dd8d70'), (FREELIST, 'dd8b60')):
            block += '\n' + function((src / path).read_text(encoding='latin1'), '// @fnv 0x00' + address)
        (scratch / 'large.inl').write_text('#include <fnv_win32_hk_pages.inl>\n' + block, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = scratch / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + tmp, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_large_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=scratch, env=env, check=True)
            subprocess.run([exe], cwd=scratch, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'large-block tree, page lifetime and allocation boundaries passed')


if __name__ == '__main__':
    main()
