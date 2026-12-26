"""Win32 test of the generated CB22F0 relative pose and CF1510 time interpolation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_hk_relative import SWEEP, TRANSFORM
from x64_hk_flip_input import FLIP, MATRIX
from x64_hk_process_agent import MACHINE, CONTINUOUS
from x64_hk_interpolate import INIT
from x64_hk_transformed import PROVIDER
from x64_quaternion_matrix import ROTATION
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-relative-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        quat = 'src/staging/blk_00c60000_od_o2_gf_nood_variant.cpp'
        prepare_selected_tree(ROOT, src, [ROTATION, TRANSFORM, SWEEP, MACHINE, PROVIDER, quat, INIT, CONTINUOUS,
                                          FLIP, MATRIX], 'x86')
        r, m, s = [(src / path).read_text(encoding='latin1') for path in (ROTATION, TRANSFORM, SWEEP)]
        # Isolate the production functions and their SIMD dependencies.
        code = r[r.index('struct FUN_00cd4d90_cls'):r.index('\n};', r.index('struct FUN_00cd4d90_cls'))+3]
        code += '\n' + r[r.index('static const __m128 DAT_010c7180'):r.index('void hkRotation::setAxisAngle')]
        code += m[m.index('class hkMatrix3;'):m.index('\n}', m.index('void hkTransform::hkTransform_setMulInverseMul'))+2]
        matrix = (src / MATRIX).read_text(encoding='latin1')
        transpose = matrix.index('__declspec(noinline) void hkMatrix3::_setTranspose')
        code += '\n' + matrix[transpose:matrix.index('\n}', transpose) + 2]
        code += '\n' + m[m.index('alignas(16) static const unsigned inverseSigns'):m.index('void FUN_00cb21e0_shell::')]
        flip = (src / FLIP).read_text(encoding='latin1')
        code += '\n' + flip[flip.index('#include "fnv_win32_hk_flip_input.h"'):] + '\n'
        code += '\n' + s[s.index('inline void hkVector4::set('):s.index('\n}', s.index('inline void hkVector4::sub4('))+2]
        code += '\n' + s[s.index('struct __declspec(align(16)) hkQuaternionL'):s.index('\n}', s.index('void __cdecl hkSweptTransformUtil_lerp2('))+2]
        (temp / 'relative.inl').write_text(code.replace('../../../../../../include/', ''), encoding='latin1')
        proc = (src / MACHINE).read_text(encoding='latin1')
        proc = proc[:proc.index('enum\n{\n    STREAM_CALL_CFE3')] + proc[proc.index('namespace ProcessAgentCFEDD0 {'):]
        (temp / 'processor.inl').write_text(proc.replace('../../../../../../../include/', ''), encoding='latin1')
        continuous = (src / CONTINUOUS).read_text(encoding='latin1')
        init = (src / INIT).read_text(encoding='latin1')
        (temp / 'previous.inl').write_text(
            continuous[continuous.index('struct Se4b0_Body {'):continuous.index('__forceinline void Se4b0_visit')] +
            init[init.index('extern "C" void _ReadWriteBarrier();'):init.index('DaDest* volatile daDest')],
            encoding='latin1')
        q = (src / quat).read_text(encoding='latin1')
        first = q.index('static __forceinline __m128 cross3(')
        last = q.index('\n}', q.index('inline void hkVector4::setMul(', first))
        (temp / 'walker.cpp').write_text(f'#include "{PROVIDER}"\n' + q[first:last+2], encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src), '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_relative_smoke.cpp'), str(temp / 'walker.cpp'),
                            str(ROOT / 'tools/x64/hk_processor_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/OPT:REF'], cwd=temp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'relative transforms, interpolation, processor, previous bodies and cleanup passed')


if __name__ == '__main__':
    main()
