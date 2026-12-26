"""Test the generated Win32 free-list owner over a recording page server."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_free_lists import FREELIST, FREE_ALLOC, LARGE, STAGE
from x64_hk_owner import STATE, SYSTEM
from x64_hk_text import PRINTF, STREAM, STRINGS
from x64_hk_pages import BASE, THREAD, PAGES
from x64_sources import prepare_selected_tree


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    stats = STAGE[:-4] + '_rtm_variant.cpp'
    with TemporaryDirectory(prefix='hk-owner-') as tmp:
        work = Path(tmp)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = work / 'sources'
            prepare_selected_tree(ROOT, src, [FREELIST, FREE_ALLOC, LARGE, STAGE, stats, BASE, THREAD, PAGES,
                                              STATE, SYSTEM, PRINTF, STREAM, STRINGS], 'x86')

        def unit(path):
            return (src / path).read_text(encoding='latin1')

        # Isolate the real allocator methods from the unrelated archive and
        # string-buffer routines attributed to their translation units.
        large = unit(LARGE)
        large = large[large.index('inline unsigned int hkLargeBlockAllocator::Chunk::'):]
        large = large[:large.index('extern int DAT_0102e388')] + large[large.index('// @fnv 0x00dd8a90'):]
        owner = unit(FREE_ALLOC)
        owner = owner[:owner.index('struct FUN_00d61f30_shell')] + owner[owner.index('// @fnv 0x00d5f850'):]
        (work / 'owner.cpp').write_text(owner.replace('../../../../../../../include/', ''), encoding='latin1')
        for path, address in ((BASE, 'd60540'), (THREAD, 'd60500'), (STAGE, 'dd8d40'), (STAGE, 'dd8c20'), (stats, 'dd8d70'),
                              (STAGE, 'dd70f0'), (STRINGS, 'cb0f50'), (STRINGS, 'cb10d0'),
                              (STREAM, 'cc0080')):
            large += '\n' + function(unit(path), '// @fnv 0x00' + address)
        system = unit(SYSTEM)
        publication = system[system.index('hkFreeListAllocator* hkPublishedFreeList ='):system.index('// @fnv 0x00cd06c0')]
        (work / 'large.inl').write_text('#include <fnv_win32_hk_pages.inl>\n' + publication + large,
                                       encoding='latin1')
        support = native_support(cl, env, work, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + tmp, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_owner_smoke.cpp'), 'owner.cpp',
                            *[str(src / path) for path in (FREELIST, STATE, PRINTF)],
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'embedded free-list owner, slots, batches, limit and release passed')


if __name__ == '__main__':
    main()
