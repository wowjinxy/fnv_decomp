"""Exercise Win32 mesh bounds, random draws and empty edge storage."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source


def main():
    cl, env = find_msvc('x86')
    path = 'src/staging/blk_00e00000_od_o2_nood_variant.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('#include "fnv_win32_mesh_bounds.h"')
    end = source.index('\n}', source.index('// @fnv 0x00e11530', start)) + 2
    path = 'src/staging/blk_00d40000_o2.cpp'
    rand = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    begin = rand.index('#include "fnv_win32_mesh_random.h"')
    stop = rand.index('\n}', rand.index('// @fnv 0x00d5d660', begin)) + 2
    path = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'
    mesh = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    owner = 'FnvHavok::meshEdgeStorage{};'
    edge = mesh[mesh.index('#include "fnv_win32_mesh_edge.h"'):mesh.index(owner) + len(owner)]
    node_end = source.index('\n};', source.index('struct EdgeNode')) + 3
    edge += '\nstruct Vertex;\n' + source[source.index('struct VertexTriple'):node_end]
    edge += '\n' + source[source.index('inline void registerEdge('):source.index('struct EdgeProcessor')]
    edge += mesh[mesh.index('struct MeshLocation {'):mesh.index('struct MeshResult {')]
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        (temp / 'bounds_provider.inl').write_text(source[start:end], encoding='latin1')
        (temp / 'random_provider.inl').write_text(rand[begin:stop], encoding='latin1')
        (temp / 'edge_provider.inl').write_text(edge, encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = temp / ('bounds-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt, '/I' + scratch,
                            str(ROOT / 'tools/x64/mesh_bounds_smoke.cpp'), '/Fe:' + str(image)],
                           cwd=temp, env=env, check=True)
            subprocess.run([image], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'mesh bounds, random samples and edge binding passed')


if __name__ == '__main__':
    main()
