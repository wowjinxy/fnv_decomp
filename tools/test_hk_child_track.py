"""Exercise Win32 child sectors, actual lifecycle callbacks and native memory services."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from x64_hk_transformed import PROVIDER
from x64_hk_move import BACKWARD
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_child_track import ONE, STAGE, CONVEX
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-child-track-') as folder:
        tmp = Path(folder)
        src = tmp / 'sources'
        prepare_selected_tree(ROOT, src, [ONE, STAGE, CONVEX], 'x86')
        machine, wrappers = [(src / p).read_text(encoding='latin1') for p in (ONE, STAGE)]
        code = machine[machine.index('struct BlockPoolBlock\n'):machine.index('struct S_00da40e0_Bool\n')]
        code += machine[machine.index('struct S_00da40e0_Bool\n'):machine.index('// @fnv 0x00da40e0')]
        code += function(machine, '// @fnv 0x00da40e0')
        code += function(wrappers, '// @fnv 0x00da4900')
        code += machine[machine.index('struct ShapeCollectionFilter1n\n'):machine.index('inline void hkVector4::setZero4')]
        code += machine[machine.index('struct S_00da40e0_Input;'):machine.index('// @fnv 0x00da48e0')]
        code += function(machine, '// @fnv 0x00da48e0')
        code += machine[machine.index('struct StreamRecord\n'):machine.index('// @fnv 0x00da44d0')]
        code += function(machine, '// @fnv 0x00da44d0')
        moves = unit(BACKWARD)
        code += moves[:moves.index('void __cdecl hkMemUtil_memSet(')]
        walker = unit(PROVIDER)
        quaternion = unit('src/staging/blk_00c60000_od_o2_gf_nood_variant.cpp')
        for marker in ('static __forceinline __m128 cross3(', 'static __forceinline __m128 blendXYZW(',
                       'inline void hkVector4::setMul('):
            code += function(quaternion, marker)
        code += walker[walker.index('__forceinline void hkVector4::mul'):walker.index('// @fnv 0x00cfe1d0')]
        code += function(walker, '// @fnv 0x00cfe1d0')
        destroy = machine.index('static_assert(offsetof(S_00da40e0_Dispatcher,')
        code += machine[destroy:machine.index('#include <string.h>', destroy)]
        for marker in ('// @fnv 0x00da6fa0', '// @fnv 0x00da6dc0'):
            code += function(wrappers, marker)
        code += machine[machine.index('inline void hkVector4::setZero4'):machine.index('static void* __cdecl Da35Search')]
        convex = (src / CONVEX).read_text(encoding='latin1')
        for marker in ('// @fnv 0x00d32b20', '// @fnv 0x00d32b40'):
            code += function(convex, marker)
        (tmp / 'child.inl').write_text(code, encoding='latin1')
        support = native_support(cl, env, tmp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = tmp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode, '/Zc:sizedDealloc-',
                            '/I' + folder, '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_child_track_smoke.cpp'), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=tmp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'child sectors, ownership, timing, one- and two-sided filters and cleanup passed')


if __name__ == '__main__':
    main()
