"""Compile and exercise the Win32 plane, normal and offset initialization path."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit, function
from test_vector_checks import release_image
from x64_clamped_acos import OWNER as ANGLE
from x64_mesh_normals import EDGES, MESH, VALUES
from x64_quaternion_matrix import QUATERNION_MESH, ROTATION
from x64_axis_angle import OWNER as AXIS
from x64_quat_normalize import BASE, VECTOR as INVERSE, QUAT
from x64_sources import prepare_selected_tree
from x64_vector_checks import OWNER, VECTOR, NORMAL


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    owner, mesh = unit(OWNER), unit(MESH)
    edges = unit(EDGES)
    rotation = unit(ROTATION)
    axis = unit(AXIS)
    checks = (owner[owner.index('// @fnv 0x00c7f4a0'):owner.index('extern int DAT_01267b70;', owner.index('// @fnv 0x00c7f500'))] +
              function(unit(VECTOR), '// @fnv 0x00c7f4e0') +
              function(unit(NORMAL), '// @fnv 0x00c7f520'))
    methods = (next(line for line in mesh.splitlines() if line.startswith('inline __m128& hkVector4::q()')) + '\n' +
               mesh[mesh.index('static __forceinline float meshVectorSquaredLength'):mesh.index('struct ByteFlag {')] +
               function(unit(VALUES), '// @fnv 0x00e11d80') +
               function(unit(VECTOR), '// @fnv 0x00c7f640') +
               function(edges, '// @fnv 0x00e11b40') +
               function(edges, '// @fnv 0x00e11ca0') +
               function(unit(QUATERNION_MESH), '// @fnv 0x00e11ba0') +
               next(line for line in mesh.splitlines() if line.startswith('static __forceinline void setXYZ(')) + '\n' +
               next(line for line in mesh.splitlines() if 'float meshMaxExtent(' in line) + '\n' +
               mesh[mesh.index('struct BoundsMesh :'):mesh.index('// Computes min/max of the node vectors;')] +
               function(mesh, '// @fnv 0x00e13fa0'))
    with TemporaryDirectory(prefix='mesh-normals-') as scratch:
        temp = Path(scratch)
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [], 'x86')
        (temp / 'normals.inl').write_text(methods, encoding='latin1')
        constructors = (
            ('src/havok/common/visualize/shape/hkdisplaybox.cpp', 'hkRotation::hkRotation()'),
            ('src/havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe_gs_nogs_variant.cpp',
             'hkQuaternion::hkQuaternion()'),
        )
        (temp / 'rotation_constructors.inl').write_text('\n'.join(
            next(line for line in unit(path).splitlines() if signature + ' {}' in line)
            for path, signature in constructors), encoding='latin1')
        (temp / 'axis.cpp').write_text(
            '#include <math.h>\n#include <xmmintrin.h>\n#include "fnv_win32_axis_angle.h"\n' +
            axis[axis.index('__declspec(align(16)) struct FUN_00cb2450_cls'):], encoding='latin1')
        (temp / 'rotation.cpp').write_text(
            '#include "fnv_win32_quat_normalize.h"\n' +
            '#include "fnv_win32_axis_angle.h"\n' +
            '#include "fnv_win32_quaternion_matrix.h"\n#include "hkRotation.h"\n#include <xmmintrin.h>\n' +
            function(rotation, '// @fnv 0x00cb2fc0') +
            function(rotation, '// @fnv 0x00cb2e30') +
            function(rotation, 'struct FUN_00cd4d90_cls\n').rstrip() + ';\n' +
            rotation[rotation.index('static const __m128 DAT_010c7180'):], encoding='latin1')
        inverse = unit(INVERSE)
        quaternion = unit(QUAT)
        simd = unit('src/havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.cpp')
        (temp / 'normalize.cpp').write_text(
            '#define FNV64_HKVECTOR4_LENGTHINVERSE4\n#include "hkVector4.h"\n'
            '#include <cstring>\n#include <math.h>\n#include "fnv_win32_quat_normalize.h"\n' +
            '\n'.join(next(line for line in simd.splitlines() if sig in line)
                      for sig in ('hkSimdReal::hkSimdReal(const __m128& x)', 'hkSimdReal::getQuad() const')) + '\n' +
            function(unit(BASE), 'void hkVector4::hkQuaternion_normalize()') +
            inverse[inverse.index('#include "fnv_win32_scalar_packet.h"'):inverse.index('// @fnv 0x00561440')] +
            function(inverse, '// @fnv 0x00561440') +
            quaternion[quaternion.index('struct S00cb2550_V4\n'):], encoding='latin1')
        (temp / 'checks.cpp').write_text(
            '#include <math.h>\n#include "fnv_win32_normalized.h"\n' + checks, encoding='latin1')
        (temp / 'angle.cpp').write_text(
            '#include <math.h>\n#include "fnv_win32_clamped_acos.h"\n' +
            function(unit(ANGLE), '// @fnv 0x00c74a70'), encoding='latin1')
        for opt in ('/Od', '/O2'):
            exe = temp / ('normals-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', opt,
                            '/I' + scratch, '/I' + str(src / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            'angle.cpp', 'checks.cpp', 'rotation.cpp', 'axis.cpp', 'normalize.cpp',
                            str(ROOT / 'tools/x64/mesh_normals_smoke.cpp'),
                            '/Fe:' + str(exe)], cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            release_image(exe)
            print('Win32', opt, 'mesh plane, normal and position transform fixture passed')


if __name__ == '__main__':
    main()
