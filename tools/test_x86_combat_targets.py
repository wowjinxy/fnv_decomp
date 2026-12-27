"""Exercise all three Win32 levels of combat target access on owned buffers."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_combat_targets import ARRAY, ISO, MAIN, definition


def run(sources):
    code = r'''
#include "fnv_win32_combat_targets.h"
#include "fnv_combat_array.inl"
#include <cassert>
#include <initializer_list>
#include <cstring>
'''
    for path, signature in ((ARRAY, 'template<>\nCombatTarget* BSSimpleArray<CombatTarget>::GetAtPointer('),
                            (ISO, 'template<>\nCombatTarget& BSSimpleArray<CombatTarget>::GetAt('),
                            (MAIN, 'CombatTarget* FnvCombat::GroupPrefix::GetCombatTarget(')):
        code += definition(source(path), signature) + '\n'
    code += r'''
int main() {
    FnvCombat::GroupPrefix a{}, b{};
    for (auto group : {&a, &b}) {
        auto& array = group->targets;
        array.pBuffer = array._Allocate(1024);
        array.iSize = array.SimpleArrayStorage = 1024;
        memset(array.pBuffer, 0x5a, 1024 * sizeof(CombatTarget));
        for (int i = 0; i != 1024; ++i) {
            auto expected = array.pBuffer + i;
            assert(array.GetAtPointer(i) == expected);
            assert(&array.GetAt(i) == expected);
            assert(group->GetCombatTarget(i) == expected);
            group->GetCombatTarget(i)->pActor[0] = char(i);
        }
        assert(array.iSize == 1024 && array.SimpleArrayStorage == 1024);
        assert(!group->members.pBuffer && group->members.iSize == 0);
        for (int i = 0; i != 1024; ++i) {
            assert(array.pBuffer[i].pActor[0] == char(i));
            assert(array.pBuffer[i].pActor[103] == 0x5a);
        }
    }
    assert(a.targets.pBuffer != b.targets.pBuffer);
}
'''
    cl, env = find_msvc('x86')
    native = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-targets-') as tmp:
        cpp = Path(tmp) / 'targets.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/Zc:sizedDealloc-', '/I' + str(sources / 'include'), '/I' + str(native),
                            str(cpp), str(native / 'fnv_native_allocator.cpp'), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 2 groups, 1024 borrowed target records each passed')


if __name__ == '__main__':
    run(Path(sys.argv[1]).resolve())
