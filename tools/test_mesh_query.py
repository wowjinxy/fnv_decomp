"""Run E22CA0 / E13660 / E13210 with a controlled closest-query response."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source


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
    cl, env = find_msvc('x86')
    path = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'
    src = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        (temp / 'mesh_query.inl').write_text(extract(src), encoding='latin1')
        for opt in ('/Od', '/O2'):
            exe = temp / ('query-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt, '/I' + scratch,
                            str(ROOT / 'tools/x64/mesh_query_smoke.cpp'), '/Fe:' + str(exe)],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'mesh query fixture passed')


if __name__ == '__main__':
    main()
