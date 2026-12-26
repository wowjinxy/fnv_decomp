"""Run E13660 / E13210 through the Win32 tree, collector and distance code."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_support
from test_aabb_index import nearest_source, unit, function
from x64_clamped_acos import OWNER as ANGLE
from x64_sources import prepare_selected_tree
from x64_triangle import TRIANGLE, LINE, MESH


def extract(mesh):
    def block(start):
        at = mesh.index(start)
        return mesh[at:mesh.index('\n}', at)+2] + '\n'

    constructor = mesh[mesh.index('struct FUN_00e22ca0_cls {'):mesh.index('struct FUN_00e22f20_cls {')]
    dot = block('static inline MeshSimdQuad Dot3(')
    locate = block('void hkgpMesh::locate(')
    # The standalone test always supplies normals. Fail on this path instead of
    # linking the unrelated message-reporting runtime into the fixture.
    start = locate.index('        unsigned int buf[128];')
    stop = locate.index('    ClosestQuery q(*x);', start)
    locate = locate[:start] + '        std::abort();\n    }\n' + locate[stop:]
    result = mesh[mesh.index('struct ByteFlag {'):mesh.index('// Finds the mesh triangle closest')]
    return (constructor + mesh[mesh.index('typedef __m128 MeshSimdQuad;'):mesh.index('struct __declspec(align(16)) Vec4f {')]
            + dot + result + locate)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, help='Reuse generated Win32 headers from this build')
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    src = unit(MESH)
    face = unit(TRIANGLE)
    geometry = ('#include <xmmintrin.h>\n#include "fnv_win32_triangle.h"\n' +
                face[face.index('namespace geometry_sse {'):face.index('inline hkSimdReal::hkSimdReal()')] +
                next(s for s in face.splitlines() if 'extern const float DAT_0104da4c =' in s) + '\n' +
                face[face.index('static constexpr float geometryThird'):face.index('\n#include <float.h>', face.index('// @fnv 0x00de9f10'))])
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        (temp / 'mesh_query.inl').write_text(nearest_source() + extract(src), encoding='latin1')
        (temp / 'angle.cpp').write_text('#include <math.h>\n#include "fnv_win32_clamped_acos.h"\n' +
                                        function(unit(ANGLE), '// @fnv 0x00c74a70'), encoding='latin1')
        (temp / 'face.cpp').write_text(geometry, encoding='latin1')
        (temp / 'line.cpp').write_text('#include <xmmintrin.h>\n#include "fnv_win32_triangle.h"\n' +
                                       function(unit(LINE), '// @fnv 0x00de9e10'), encoding='latin1')
        if args.build:
            sources = args.build.resolve() / 'sources'
        else:
            sources = temp / 'sources'
            prepare_selected_tree(ROOT, sources, [], 'x86')
        objects = [compile_allocator(cl, env, temp, sources), compile_global_new(cl, env, temp, sources)]
        for name in ('fnv_native_oei_io', 'fnv_native_havok_memory', 'fnv_native_havok_monitor'):
            objects.append(compile_support(cl, env, temp, name, (sources / 'include',),
                                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/O2')))
        for opt in ('/Od', '/O2'):
            exe = temp / ('query-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt, '/I' + scratch,
                            '/I' + str(sources / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            '/Zc:sizedDealloc-', 'face.cpp', 'line.cpp', 'angle.cpp',
                            str(ROOT / 'tools/x64/mesh_query_smoke.cpp'), '/Fe:' + str(exe), *objects],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'mesh query fixture passed')


if __name__ == '__main__':
    main()
