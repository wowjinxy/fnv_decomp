"""Win32 placement and clearing rules for two 006D5320 callers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_position_entries import ARRAY, DOORS, HEADER, LINK, PLAN


def run():
    door, link, array, plan = (unit(path) for path in (DOORS, LINK, ARRAY, PLAN))
    assert all(HEADER in text for text in (door, link, array))
    assert 'FUN_006d5320' not in plan
    code = r'''
#include <cassert>
#include <cstring>
#include <new>
#include "fnv_win32_teleport_entry.h"
class CombatController;
'''
    code += definition(link, 'FUN_006d5320::FUN_006d5320()') + '\n'
    code += definition(array, 'struct FUN_006dbcf0_Class') + ';\n'
    code += definition(array, 'void FUN_006dbcf0_Class::BSSimpleArray_TeleportLink_1024_ConstructItems(') + '\n'
    code += plan[plan.index('struct CombatAngleEntry'):plan.index('extern Glob* DAT_011f1958;')]
    code += '\nint main() {\n'
    start = plan.index('        CombatAngleEntry holder[64];')
    code += plan[start:plan.index('    {', start)]
    code += r'''
    static_assert(sizeof(holder) == 0x600);
    for (unsigned i=0; i<sizeof(holder); ++i)
        assert(reinterpret_cast<unsigned char*>(holder)[i]==0);
    alignas(FUN_006d5320) unsigned char space[16*5];
    memset(space,0xa5,sizeof(space));
    FUN_006dbcf0_Class owner;
    auto entries = reinterpret_cast<FUN_006d5320*>(space+16);
    owner.BSSimpleArray_TeleportLink_1024_ConstructItems(entries,0);
    owner.BSSimpleArray_TeleportLink_1024_ConstructItems(entries,3);
    for (auto c:space) assert(c==0xa5);
    entries[1].unk04.x=1;
    entries[1].unk04.y=2;
    entries[1].unk04.z=3;
    for (unsigned i=0; i<sizeof(space); ++i)
        if (i<36 || i>=48) assert(space[i]==0xa5);
    assert(holder[0].flag==0 && holder[63].flag==0);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='position-entries-') as folder:
        work = Path(folder)
        (work / 'positions.cpp').write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            'positions.cpp', '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'combat record clear and teleport entry placement passed')


if __name__ == '__main__':
    run()
