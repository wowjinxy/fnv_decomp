"""Win32 test of the generated CB22F0 relative pose and CF1510 time interpolation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_hk_relative import SWEEP, TRANSFORM
from x64_quaternion_matrix import ROTATION
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-relative-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [ROTATION, TRANSFORM, SWEEP], 'x86')
        r, m, s = [(src / path).read_text(encoding='latin1') for path in (ROTATION, TRANSFORM, SWEEP)]
        # Isolate the production functions and their SIMD dependencies.
        code = r[r.index('struct FUN_00cd4d90_cls'):r.index('\n};', r.index('struct FUN_00cd4d90_cls'))+3]
        code += '\n' + r[r.index('static const __m128 DAT_010c7180'):r.index('void hkRotation::setAxisAngle')]
        code += m[m.index('class hkMatrix3;'):m.index('\n}', m.index('void hkTransform::hkTransform_setMulInverseMul'))+2]
        code = code.replace('../../../../../../include/', '')
        code += '\n' + s[s.index('inline void hkVector4::set('):s.index('\n}', s.index('inline void hkVector4::sub4('))+2]
        code += '\n' + s[s.index('struct __declspec(align(16)) hkQuaternionL'):s.index('\n}', s.index('void __cdecl hkSweptTransformUtil_lerp2('))+2]
        (temp / 'relative.inl').write_text(code.replace('../../../../../../include/', ''), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src), '/I' + str(src / 'include'),
                            str(ROOT / 'tools/x64/hk_relative_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/OPT:REF'], cwd=temp, env=env, check=True)
            try:
                subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            finally:
                release_image(exe)
            print('Win32', mode, 'inverse composition, pose interpolation and local offset passed')


if __name__ == '__main__':
    main()
