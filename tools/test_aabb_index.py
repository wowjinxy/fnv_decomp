"""Win32: exercise real AABB lookup views and point-to-box distance."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_aabb_index import ROOT as TREE
from x64_sources import port_source


def unit(path):
    return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')


def function(src, marker):
    start = src.index(marker)
    return src[start:src.index('\n}', start)+2] + '\n'


def main():
    cl, env = find_msvc('x86')
    index = unit('src/staging/blk_00d80000_o2.cpp')
    distance = unit('src/staging/blk_00d00000_o2.cpp')
    tree = unit(TREE + 'hkaabbtree.cpp')
    nearest = unit(TREE + 'queryutils/hkaabbtreequeryutils_ehsc_noehsc_variant.cpp')
    source = (function(index, '// @fnv 0x00d9a4c0') +
              function(distance, '// @fnv 0x00d1bad0') +
              tree[tree.index('struct __declspec(align(16)) Block32'):tree.index('struct MapD9 {')] +
              nearest[nearest.index('struct AabbQ'):nearest.index('struct ClosestCollector')] +
              nearest[nearest.index('static_assert(offsetof(AabbTree'):nearest.index('struct NodeStack')])
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        (temp / 'aabb_index.inl').write_text(source, encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = temp / ('index-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt, '/I' + scratch,
                            '/I' + str(ROOT / 'include'), str(ROOT / 'tools/x64/aabb_index_smoke.cpp'),
                            '/Fe:' + str(image)], cwd=temp, env=env, check=True)
            subprocess.run([image], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'AABB stride and distance passed')


if __name__ == '__main__':
    main()
