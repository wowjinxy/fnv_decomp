"""Win32 agent track: use production allocation, destruction, reduction and pair repair."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_constraint_array import BACKWARD
from x64_hk_feature_cache import TREE
from x64_hk_owner import STATE
from x64_hk_pair import MACHINE
from x64_hk_transformed import PROCESS
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    array = 'src/havok/common/base/container/array/hkarrayutil.cpp'
    with TemporaryDirectory(prefix='hk-nntrack-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [MACHINE, array, PROCESS, BACKWARD, STATE, TREE], 'x86')
        p = (src / PROCESS).read_text(encoding='latin1')
        sector = p[p.index('__forceinline void* __cdecl hkpAgent1nSector::operator new'):
                   p.index('__forceinline FourByteState* hkpAgent1nSector::getBegin')]
        sector += p[p.index('template <bool N> struct Q153'):p.index('template <typename T, typename Allocator = Q99>')]
        sector += p[p.index('template <typename T> __forceinline int Q25<T>::getCapacity'):
                    p.index('template <typename T> __forceinline void Q25<T>::_setSize')]
        start = p.index('template <typename T> __forceinline T* Q25<T>::_expandAt')
        sector += p[start:p.index('\n}', start) + 2] + '\n'
        back = (src / BACKWARD).read_text(encoding='latin1')
        moves = back[:back.index('void __cdecl FUN_00ec61c0();')]
        state = (src / STATE).read_text(encoding='latin1') + '\n'
        assert p.count('::hkSimulationOutOfMemory()') == 2
        tree = (src / TREE).read_text(encoding='latin1')
        start = tree.index('void FnvHkFeatureCache::flip()')
        feature = '#include <fnv_win32_hk_feature_cache.h>\n' + tree[start:tree.index('\n}', start) + 2]
        assert p.count('m_kGskCache.flip();') == 2
        (temp / 'child_heap.inl').write_text(moves + state + sector + feature, encoding='latin1')
        s = (src / MACHINE).read_text(encoding='latin1')
        owner = (src / array).read_text(encoding='latin1')
        end = '}  // namespace fnv_00c909d0'
        code = owner[owner.index('namespace fnv_00c909d0 {'):owner.index(end) + len(end)]
        code += '\n' + s[s.index('static __forceinline void ConstructSectorPointers'):s.index('char* CFE820Allocate')]
        code += s[s.index('__forceinline hkAgent3::DestroyFunc'):s.index('__forceinline hkMemoryAllocator& hkContainerHeapAllocator')]
        assert 'fnv_win32_hk_agent_track.inl' in code
        (temp / 'machine.inl').write_text(code, encoding='latin1')
        # Keep nested includes on the generated header tree, not tools/x64.
        smoke = temp / 'hk_agent_track_smoke.cpp'
        smoke.write_bytes((ROOT / 'tools/x64' / smoke.name).read_bytes())
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(smoke), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'agent transfer, compaction, destroy and sparse/dense split passed')


if __name__ == '__main__':
    main()
