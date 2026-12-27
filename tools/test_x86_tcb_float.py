"""Check the native Win32 TCB float key chain with nonuniform times."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from x86_native_keys import KEYS, definition


def run(sources):
    text = (sources / (KEYS + '.cpp')).read_text(encoding='latin1')
    code = '#include "fnv_win32_tcb_float.h"\n#include <cassert>\n#include <cstring>\n'
    for name in ('CalculateDVals', 'FillDerivedVals'):
        code += definition(text, 'void __cdecl NiTCBFloatKey_' + name + '(ScalarKeyA2*') + '\n'
    code += r'''
int main() {
    ScalarKeyA2 keys[] = {{0, 2, 0, 0, 0, 40, 41},
                          {1, 6, .5f, .5f, -.5f, 42, 43},
                          {4, 14, 0, 0, 0, 44, 45}};
    ScalarKeyA2 original[] = {keys[0], keys[1], keys[2]};
    NiTCBFloatKey_FillDerivedVals(nullptr, 0, sizeof(*keys));
    NiTCBFloatKey_FillDerivedVals(keys, 1, sizeof(*keys));
    assert(!memcmp(keys, original, sizeof(keys)));
    NiTCBFloatKey_FillDerivedVals(keys, 3, sizeof(*keys));
    assert(keys[0].ds == 4 && keys[0].dd == 4);
    assert(keys[1].ds == 2.375f && keys[1].dd == 3.375f);
    assert(keys[2].ds == 8 && keys[2].dd == 8);
    for (int i = 0; i < 3; ++i)
        assert(!memcmp(keys + i, original + i, offsetof(ScalarKeyA2, ds)));
    keys[1].tension = 1;
    NiTCBFloatKey_FillDerivedVals(keys, 2, sizeof(*keys));
    assert(keys[0].ds == 4 && keys[0].dd == 4);
    assert(keys[1].ds == 0 && keys[1].dd == 0);
    assert(keys[2].ds == 8 && keys[2].dd == 8);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-tcb-') as tmp:
        cpp = Path(tmp) / 'tcb.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(sources / 'include'),
                            str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: TCB float keys, nonuniform intervals and untouched inputs passed')


if __name__ == '__main__':
    run()
