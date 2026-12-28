"""Exercise sorted bone views and cleanup of the extended skin-builder record."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    skin = unit('src/gamebryo2.2/corelibs/nimain/niskinpartition.cpp')
    builder = unit('src/staging/blk_00a80000_o2_noehsc_variant.cpp')
    code = r'''
#include "fnv_win32_bone_subset.h"
#include <cassert>
#include <cstring>
static void* released;
static void NiFree(void* p) { assert(!released); released = p; }
struct Pool { void Deallocate(void*); };
extern Pool g_memoryManager;
'''
    code += function(skin, 'bool Holder::ContainsSortedSubset(')
    code += function(builder, 'struct PartitionBoneSet : Holder') + ';\n'
    code += r'''
int main() {
    unsigned short source[] = {1, 4, 4, 9, 32768, 65535};
    const unsigned short saved[] = {1, 4, 4, 9, 32768, 65535};
    unsigned short wanted[] = {4, 4, 32768, 65535};
    Holder empty{};
    Holder sub{wanted, 4, 4};
    {
        PartitionBoneSet owner{};
        owner.m_pusData = source;
        owner.m_uiCount = 6;
        owner.index = 19;
        owner.flags = 3;
        assert(owner.ContainsSortedSubset(&empty));
        assert(empty.ContainsSortedSubset(&empty));
        assert(!empty.ContainsSortedSubset(&sub));
        assert(owner.ContainsSortedSubset(&sub) && owner.ContainsSortedSubset(&owner));
        assert(!memcmp(source, saved, sizeof(source)));
        assert(wanted[2] == 32768 && wanted[3] == 65535);
        wanted[2] = 4;
        assert(!owner.ContainsSortedSubset(&sub));
        wanted[2] = 10;
        assert(!owner.ContainsSortedSubset(&sub));
        assert(owner.index == 19 && owner.flags == 3 && !released);
    }
    assert(released == source);
}
'''
    with TemporaryDirectory(prefix='bone-subset-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'bone subset, multiplicity, high IDs and owner release passed')


if __name__ == '__main__':
    run()
