"""Win32: exercise real AABB lookup views and point-to-box distance."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_global_new, compile_support
from x64_aabb_index import ROOT as TREE
from x64_sources import port_source, prepare_selected_tree


def unit(path):
    return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')


def function(src, marker):
    start = src.index(marker)
    return src[start:src.index('\n}', start)+2] + '\n'


def nearest_source():
    index = unit('src/staging/blk_00d80000_o2.cpp')
    distance = unit('src/staging/blk_00d00000_o2.cpp')
    tree = unit(TREE + 'hkaabbtree.cpp')
    nearest = unit(TREE + 'queryutils/hkaabbtreequeryutils_ehsc_noehsc_variant.cpp')
    return (function(index, '// @fnv 0x00d9a4c0') +
              function(distance, '// @fnv 0x00d1bad0') +
              tree[tree.index('struct __declspec(align(16)) Block32'):tree.index('struct MapD9 {')] +
              nearest[nearest.index('#include "fnv_win32_closest.h"'):nearest.index('// @fnv 0x00d1dbb0')] +
              function(nearest, '// @fnv 0x00d1dbb0'))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, help='Reuse generated Win32 headers from this build')
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    index = unit('src/staging/blk_00d80000_o2.cpp')
    distance = unit('src/staging/blk_00d00000_o2.cpp')
    source = nearest_source()
    query = unit(TREE + 'queryutils/hkaabbtreequeryutils.cpp')
    full = unit(TREE + 'queryutils/hkaabbtreequeryutils_gs_ehsc_nogs_noehsc_variant.cpp')
    # Exercise DF6850 and DF6950 without TLS profiling or job notifications.
    cpu = unit('src/staging/blk_00de0000_o2.cpp')
    closest = unit('src/havok/physics/collide/query/multithreaded/collisionquery/cpu/'
                   'hkpcpuworldgetclosestpointsjob_gs_ehsc_nogs_noehsc_variant.cpp')
    source += next(line[line.index('inline hkKdTreeCastCollector::~'):] + '\n'
                   for line in closest.splitlines() if 'inline hkKdTreeCastCollector::~' in line)
    start = cpu.index('    int count = nextJobOut->taskCount;', cpu.index('// @fnv 0x00df6950'))
    job = cpu[start:cpu.index('    trace = (ThreadProfile*)', start)]
    loop = query[query.index('    Frame* pFrame = nextJobOut;'):query.index('    pProfBuf = (hkMonitorStream*)')]
    source += (
        distance[distance.index('alignas(16) LocalM128 DAT_011b3810'):distance.index('// @fnv 0x00d1b280')] +
        distance[distance.index('extern "C" __declspec(dllimport) void* __stdcall TlsGetValue('):distance.index('// @fnv 0x00d1b850')] +
        function(distance, '// @fnv 0x00d1b850') +
        next(line for line in distance.splitlines() if line.startswith('typedef void*(__stdcall* S00d1b9b0_TlsGet)')) + '\n' +
        function(distance, '// @fnv 0x00d1b9b0') +
        distance[distance.index('static __forceinline float S00d1b4d0_decode'):distance.index('// @fnv 0x00d1b4d0')] +
        function(distance, '// @fnv 0x00d1b4d0') + function(distance, '// @fnv 0x00d1b930') +
        cpu[cpu.index('struct WorkItem\n'):cpu.index('struct ExecutionContext\n')] +
        'static void kdPasses(WorkQueue* nextJobOut) {\n' + job + '}\n')
    setter = next(line for line in query.splitlines() if line.startswith('__forceinline void hkVector4::set(float'))
    source += (
        function(index, '// @fnv 0x00d9a4d0') +
        function(query, '__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(') +
        function(query, 'struct FUN_00d1bb40_Class\n') + ';\n' +
        function(query, '// @fnv 0x00d1bb40') +
        function(query, 'struct Vector4Comparison\n') + ';\n' + setter + '\n' +
        query[query.index('class QueryTree16;'):query.index('extern "C" void* __cdecl Object_CollectOverlappingTreeLeaves')] +
        query[query.index('static __forceinline Vector4Comparison queryLessEqual'):query.index('// @fnv 0x00d1c560')] +
        function(query, '// @fnv 0x00d1c560') +
        full[full.index('static inline bool overlaps('):full.index('// @fnv 0x00d1ce50')] +
        function(full, '// @fnv 0x00d1ce50') +
        query[query.index('struct Inner\n'):query.index('class Target\n')] +
        'static void aabbPasses(Frame* nextJobOut) {\n' + loop + '}\n')
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        (temp / 'aabb_index.inl').write_text(source, encoding='latin1')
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
            image = temp / ('index-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', opt, '/I' + scratch,
                            '/I' + str(sources / 'include'), str(ROOT / 'tools/x64/aabb_index_smoke.cpp'),
                            '/Zc:sizedDealloc-', '/Fe:' + str(image), *objects], cwd=temp, env=env, check=True)
            subprocess.run([image], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'AABB and kd-tree jobs, stride, distance and traversal passed')


if __name__ == '__main__':
    main()
