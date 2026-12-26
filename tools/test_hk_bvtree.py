"""Run the Win32 tree processor and full query with controlled virtual shape inputs."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_bvtree import TREE_AGENT, QUERY
from x64_hk_tree_callers import STAGE
from x64_hk_flip_input import TRANSFORM, MATRIX
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-bv-tree-') as folder:
        tmp = Path(folder)
        src = tmp / 'sources'
        paths = [TREE_AGENT, QUERY, TRANSFORM, MATRIX, STAGE]
        prepare_selected_tree(ROOT, src, paths, 'x86')
        tree, query, transform, matrix, stage = [(src / p).read_text(encoding='latin1') for p in paths]
        assert 'return finishTreeHits(hitListOut, numHits);' in query
        code = tree[:tree.index('void __cdecl Object_ForwardCall_00d2d460')]
        code += function(tree, '// @fnv 0x00d2d4b0') + function(tree, '// @fnv 0x00d2da70')
        code += tree[tree.index('struct SpawnedObject'):tree.index('struct Agent\n')]
        code += tree[tree.index('extern "C" void _ReadWriteBarrier'):tree.index('struct FUN_00cfbd60_Obj')]
        begin = stage.index('struct S00da6eb0_Entry')
        code += stage[begin:stage.index('namespace CleanSimd', begin)]
        code += '\n#include "hkMatrix3.h"\n'
        code += function(matrix, '__declspec(noinline) void hkMatrix3::_setTranspose')
        code += transform[transform.index('alignas(16) static const unsigned inverseSigns'):transform.index('void FUN_00cb21e0_shell::')]
        (tmp / 'tree.inl').write_text(code.replace('../../../../../../include/', ''), encoding='latin1')
        support = native_support(cl, env, tmp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = tmp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode, '/Zc:sizedDealloc-',
                            '/I' + folder, '/I' + str(src / 'include'), str(src / QUERY),
                            str(ROOT / 'tools/x64/hk_bvtree_smoke.cpp'), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=tmp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'BV tree and list query, capacity, keys, container, monitor and scratch passed')


if __name__ == '__main__':
    main()
