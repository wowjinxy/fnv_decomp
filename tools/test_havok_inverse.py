"""Exercise the real Win32 inverse methods and CBE240 on an isolated atom buffer."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_havok_inverse import HINGE, SOLVER, MULTIRAY, PLANE


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    args = parser.parse_args()
    include = args.build.resolve() / 'sources/include'
    cl, env = find_msvc('x86')
    hinge = unit(HINGE)
    # The full build checks the real base and atom offsets. Here only
    # the atom storage is under test, without the game world or vtable.
    code = (hinge[hinge.index('typedef float hkReal;'):hinge.index('// No approved include/')] +
            hinge[hinge.index('namespace fnv_00cbe240 {'):hinge.index('// Builds a perpendicular basis')] +
            function(hinge, 'void hkpHingeConstraintData::SetLocalTransforms('))
    with TemporaryDirectory(prefix='inverse-') as tmp:
        work = Path(tmp)
        (work / 'hinge_body.inl').write_text(code, encoding='latin1')
        solver = unit(SOLVER)
        start = solver.index('#include "hkpVelocityAccumulator.h"\nnamespace fnv_00d6c080')
        end = solver.index('F4 g_first;', start)
        (work / 'solver_body.inl').write_text(solver[start:end] + '}\n', encoding='latin1')
        plane = unit(PLANE)
        start = plane.index('namespace fnv_00d847c0 {')
        end = plane.index('}  // namespace fnv_00d847c0', start)
        (work / 'plane_body.inl').write_text(plane[start:end] + '}\n', encoding='latin1')
        (work / 'ray_body.inl').write_text(function(unit(MULTIRAY), 'static LocalM128 point('),
                                           encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/DFNV_TEST_INVERSE_HINGE', '/I' + tmp, '/I' + str(include),
                            str(ROOT / 'tools/x64/havok_rotate_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'rotation, inverse position and hinge atom checks passed')


if __name__ == '__main__':
    main()
