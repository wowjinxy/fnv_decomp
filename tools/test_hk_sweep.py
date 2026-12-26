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
from x64_hk_stats import STATS
from x64_hk_text import STRINGS
from x64_sources import prepare_selected_tree

ROUTER = 'src/havok/common/base/memory/router/hkmemoryrouter.cpp'
STRING_BUF = 'src/havok/common/base/container/string/hkstringbuf.cpp'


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
            prepare_selected_tree(ROOT, src, [BROAD, CHECK, DISABLE, LOCK, ROUTER, SWEEP, RADIX16, RADIX32,
                                              STATS + 'hkstatisticscollector.cpp', STRINGS, STRING_BUF], 'x86')

        def read(unit):
            return (src / unit).read_text(encoding='latin1')

        assert '#include "fnv_win32_hk_sweep.inl"' in read(SWEEP)
        impl = function(read(CHECK), '// @fnv 0x00cf6d30')
        world = ROOT / 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
        impl += next(line for line in world.read_text(encoding='latin1').splitlines()
                     if line.startswith('inline hkpBroadPhaseCastCollector::~')) + '\n'
        sweep = read(SWEEP)
        impl += function(sweep, '// @fnv 0x00d19d10')
        linear = ROOT / 'src/havok/physics/collide/query/multithreaded/collisionquery/cpu' / (
            'hkpcpuworldlinearcastjob_ehsc_noehsc_variant_rtm_variant.cpp')
        impl += next(line for line in linear.read_text(encoding='latin1').splitlines()
                     if line.startswith('__forceinline hkpBroadPhase::AabbSweepInput::')) + '\n'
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
        # Include the real statistics slot too: no test-only virtual methods.
        impl += '#include <hkStatisticsCollector.h>\n'
        impl += sweep[sweep.index('typedef hkp3AxisSweep::Node SweepEdgeNode;'):
                      sweep.index('template <typename T>\nstatic void constructWithCopy', sweep.index('// @fnv 0x00d119e0'))]
        impl += function(read(STATS + 'hkstatisticscollector.cpp'), '// @fnv 0x00d06f80')
        impl += function(read('include/fnv_win32_hk_stat_base.inl'), '// @fnv 0x00d06fb0')
        impl += '#include <Pair.h>\n#include <cstdio>\n#include <cstdarg>\n'
        impl += sweep[sweep.index('struct U16 {'):sweep.index('#include <xmmintrin.h>', sweep.index('// @fnv 0x00d14a60'))]
        impl += function(read(STRINGS), '// @fnv 0x00cb0f50')
        buffer = read(STRING_BUF)
        impl += buffer[buffer.index('class BufferOwner'):] + '\n'
        impl += next(line for line in read('include/fnv_win32_proxy_position.inl').splitlines()
                     if line.startswith('alignas(16) __m128 DAT_01267e30')) + '\n'
        for address in ('00c85690', '00c856c0'):
            impl += function(read(ROUTER), '// @fnv 0x' + address)
        (temp / 'support.inl').write_text(impl, encoding='latin1')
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
            print('Win32', mode, 'sweep lifecycle, mutations, merges, remaps, queries, caches, casts and ownership passed')


if __name__ == '__main__':
    main()
