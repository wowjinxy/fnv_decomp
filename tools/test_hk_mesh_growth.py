"""Win32 growth paths shared by MakeConvex and weldVertices."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_support, is_native_image
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_hk_tracer import ARRAY
from x64_sources import prepare_selected_tree
from x86_hk_mesh_growth import AGENT, RADIX32, WELD


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    s = unit(ARRAY)
    types = (s[s.index('struct __declspec(align(16)) ArrayVectorLocal_00c70de0'):s.index('int __cdecl CreateFromSource(')]
             + s[s.index('struct S00c70de0_ArrayLocalForm'):s.index('// Builds 18 vertices')]
             + s[s.index('#include "fnv_win32_hk_weld.h"'):])
    records = unit(RADIX32)
    types += unit(WELD) + function(records, '// @fnv 0x00db0060')
    types += records[records.index('struct RadixRecord'):records.index('// Sorts RadixRecord')]
    types += function(records, '// @fnv 0x00da0010')
    types += records[records.index('template <class T> __forceinline T* hkMemoryAllocator::_bufAlloc'):
                     records.index('struct MaskArg')]
    agent = unit(AGENT)
    vertex = unit('src/havok/common/scenedata/mesh/hkxvertexbuffer.cpp')
    reader = unit('src/havok/common/serialize/tagfile/binary/hkbinarytagfilereader.cpp')
    types += ('hkMemoryRouter* getTagRouter();\n'
              + reader[reader.index('template <class T> struct TagArray\n'):
                       reader.index('template <class T> struct TagLocalArray')])
    types += vertex[vertex.index('template <typename T> __forceinline void hkArrayBase<T>::GrowArrayCapacity'):
                    vertex.index('__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get')]
    types += ('struct AgentS; struct CollisionAgent;\n'
              + agent[agent.index('struct CollisionAgentMapRecord\n'):agent.index('struct RefObjS\n')]
              + agent[agent.index('__forceinline hkMemoryRouter* getRouter()'):agent.index('class ShapeCollectionAgentA\n')])
    with TemporaryDirectory(prefix='hk-mesh-growth-') as folder:
        tmp = Path(folder)
        (tmp / 'arrays.inl').write_text(types, encoding='latin1')
        if args.build:
            src = args.build.resolve() / 'sources'
        else:
            src = tmp / 'sources'
            prepare_selected_tree(ROOT, src, [], 'x86')
        objects = [compile_allocator(cl, env, tmp, src), compile_global_new(cl, env, tmp, src)]
        for name in ('fnv_native_oei_io', 'fnv_native_havok_memory', 'fnv_native_havok_monitor'):
            objects.append(compile_support(cl, env, tmp, name, (src / 'include',),
                                           cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/O2')))
        for opt in ('Od', 'O2'):
            image = tmp / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt, '/I' + folder,
                            '/I' + str(src / 'include'), '/I' + str(ROOT / 'tools/x64'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_mesh_growth_smoke.cpp'), '/Fe:' + str(image), *objects],
                           cwd=tmp, env=env, check=True)
            assert is_native_image(image, 'x86')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=15)
            release_image(image)
            print('Win32 /' + opt, 'convex vectors, mesh welding, agents, vertex and tag arrays passed')


if __name__ == '__main__':
    main()
