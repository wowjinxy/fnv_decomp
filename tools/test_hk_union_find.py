"""Build the Win32 island grouping routines with the production memory router."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_union_find import GROUPS, ISLAND, OPS, SPLIT
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-islands-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [GROUPS, ISLAND, OPS, SPLIT], 'x86')

        def read(unit):
            return (src / unit).read_text(encoding='latin1')

        assert '#include "fnv_win32_hk_union_find.inl"' in read(GROUPS)
        assert '#include "fnv_win32_hk_byte_array.inl"' in read(ISLAND)
        assert '#include "fnv_win32_hk_connectivity.inl"' in read(SPLIT)
        assert 'currentIsland->isFullyConnected(sel)' in read(SPLIT)
        ops = read(OPS)
        code = function(ops, 'template <class T> __forceinline T* hkMemoryAllocator::_bufAlloc')
        code += ops[ops.index('namespace fnv_00d282c0 {'):ops.index('inline void* operator new', ops.index('namespace fnv_00d282c0 {'))]
        (temp / 'reindex.inl').write_text(code, encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_union_find_smoke.cpp'), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=20, check=True)
            release_image(exe)
            print('Win32', mode, 'island connectivity, group remap and storage passed')


if __name__ == '__main__':
    main()
