"""Win32: verify real functions survive removal of the VC9 emission drivers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import unit, function
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    tag = unit('src/havok/common/base/types/hkrefvariant.cpp')
    table = unit('src/staging/blk_00da0000_o2.cpp')
    assert 'int stub_caller(void)' not in tag + table
    code = '#include <cassert>\n#include <cstddef>\nint DAT_010cf9c8;\n'
    code += tag[tag.index('struct SetBlk'):]
    code += 'int DAT_010d52d0;\n'
    code += function(table, '__declspec(noinline) int* Runtime_GetMaskedValue_00db0db0(')
    code += r'''
static int calls;
static int __fastcall capture(SetBlk* p, void*, int value, int enable, int extra) {
    assert(p->f00 == &DAT_010cf9c8 && p->f06 == 1);
    assert(value == 17 && enable == 19 && extra == (calls ? 23 : 0));
    ++calls;
    return 42;
}
decltype(DAT_010cf9d4) DAT_010cf9d4 = reinterpret_cast<decltype(DAT_010cf9d4)>(&capture);
int main() {
    assert(Object_ForwardCall_00d48620(17,0,29) == 1 && !calls);
    assert(Object_ForwardCall_00d48620(17,19,29) == 42 && calls == 1);
    assert(_saveTagfile(19,23,17) == 42 && calls == 2);
    for (unsigned a=0; a<256; ++a) {
        auto addr = reinterpret_cast<unsigned>(Runtime_GetMaskedValue_00db0db0(0xffffff00u | a));
        assert(addr - reinterpret_cast<unsigned>(&DAT_010d52d0) == ((a/16)%8)*16);
    }
}
'''
    with TemporaryDirectory(prefix='private-drivers-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode, str(cpp),
                            '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'forwarding, dispatch and masked table addresses passed')


if __name__ == '__main__':
    run()
