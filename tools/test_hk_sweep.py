"""Run the native Win32 16-bit sweep factory, marker initialization and destruction."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_locks import BROAD, CHECK, DISABLE, LOCK
from x64_hk_sweep import RADIX16, RADIX32, SWEEP
from x64_sources import prepare_selected_tree

ROUTER = 'src/havok/common/base/memory/router/hkmemoryrouter.cpp'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path)
    opts = parser.parse_args()
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='hk-sweep-') as folder:
        temp = Path(folder)
        if opts.build:
            src = opts.build.resolve() / 'sources'
        else:
            src = temp / 'sources'
            prepare_selected_tree(ROOT, src, [BROAD, CHECK, DISABLE, LOCK, ROUTER, SWEEP, RADIX16, RADIX32], 'x86')

        def read(unit):
            return (src / unit).read_text(encoding='latin1')

        assert '#include "fnv_win32_hk_sweep.inl"' in read(SWEEP)
        impl = function(read(CHECK), '// @fnv 0x00cf6d30')
        world = ROOT / 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
        impl += next(line for line in world.read_text(encoding='latin1').splitlines()
                     if line.startswith('inline hkpBroadPhaseCastCollector::~')) + '\n'
        sweep = read(SWEEP)
        impl += function(sweep, '// @fnv 0x00d19fa0')
        impl += function(sweep, '// @fnv 0x00d1a220')
        records = read(RADIX32)
        impl += records[records.index('struct RadixRecord'):records.index('// Sorts RadixRecord')]
        impl += function(records, '// @fnv 0x00da0010')
        impl += records[records.index('template <class T> __forceinline T* hkMemoryAllocator::_bufAlloc'):
                        records.index('struct MaskArg')]
        bounds = read('include/fnv_native_world_bounds.inl')
        impl += bounds[bounds.index('hkpCollidableBoundingVolumeData::hkpCollidableBoundingVolumeData()'):
                       bounds.index('inline hkpLinkedCollidable::hkpLinkedCollidable(')]
        impl += sweep[sweep.index('typedef hkp3AxisSweep::Node SweepEdgeNode;'):
                      sweep.index('extern "C" int __cdecl hkStatisticsCollector_getAllocatedSize')]
        impl += next(line for line in read('include/fnv_win32_proxy_position.inl').splitlines()
                     if line.startswith('alignas(16) __m128 DAT_01267e30')) + '\n'
        for address in ('00c85690', '00c856c0'):
            impl += function(read(ROUTER), '// @fnv 0x' + address)
        (temp / 'support.inl').write_text(impl, encoding='latin1')
        # No other collision entry point should be reached by this test.
        traps = []
        tested = {'getType', 'GetBroadphaseType', 'ClearBroadPhase', 'GetAabbCacheSize',
                  'GetOffsetLowHigh32Bit', 'Set32BitOffsetAndScale', 'GetWorldExtents',
                  'getAabb', 'GetAllAabbs', 'AreAabbsOverlapping', 'ReQuerySingleObject',
                  'addObject', 'RemoveBroadPhaseObject', 'FindOverlappingPairs', 'CollectAabbCastResults',
                  'CalcAabbCache', 'UpdatePairs', 'RemoveObjectBatch', 'Defragment',
                  'UpdateAabbs', 'UpdateAabbsUint32', 'ShiftAllObjects', 'ShiftBroadPhase'}
        for line in read('include/hkp3AxisSweep.h').splitlines():
            if not line.strip().startswith('virtual ') or '~' in line:
                continue
            _, result, call = line.strip().rstrip(';').split(' ', 2)
            if call.split('(')[0] in tested:
                continue
            traps.append(f'{result} hkp3AxisSweep::{call} {{ std::abort(); }}')
        assert len(traps) == 28 - len(tested) - 2  # addObject and CalcAabbCache overloads
        (temp / 'collision_traps.inl').write_text('\n'.join(traps), encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_sweep_smoke.cpp'),
                            *[str(src / unit) for unit in (LOCK, DISABLE, BROAD, RADIX16)],
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'radix16/32, sweep lifecycle, mutations, merges, remaps, queries, caches and ownership passed')


if __name__ == '__main__':
    main()
