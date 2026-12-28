"""Exercise both native HDRDownSample4 deleting slots with instrumented base cleanup."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    shader = unit('src/bsshader/imagespaceshaderhdr_h_unit.cpp')
    start = shader.index('struct FUN_00b90ca0_BaseA :')
    end = shader.index('namespace fnv_00b90e60 {', start)
    assert 'ThunkDerived' not in shader[start:end]
    code = '#include <cassert>\n#include "NiMemObject.h"\n' + shader[start:end] + r'''
using Effect = FUN_00b90ca0;
static void* expected;
static unsigned stage;
FUN_00b90ca0_Base::~FUN_00b90ca0_Base() { assert(this == expected && stage++ == 0); }
FUN_00b90ca0_BaseB::~FUN_00b90ca0_BaseB() { assert(stage++ == 1); }
FUN_00b90ca0_BaseA::~FUN_00b90ca0_BaseA() { assert(this == expected && stage++ == 2); }
void NiMemObject::operator delete(void* p, size_t bytes) {
    assert(p == expected && bytes == 0xd0 && stage++ == 3);
}
__declspec(noinline) void destroy(FUN_00b90ca0_BaseB* p) { delete p; }
__declspec(noinline) void destroy(FUN_00b90ca0_BaseA* p) { delete p; }
int main() {
    alignas(Effect) unsigned char storage[sizeof(Effect)];
    expected = storage;
    for (int i = 0; i != 3; ++i) {
        stage = 0;
        auto* effect = new (storage) Effect;
        FUN_00b90ca0_BaseB* secondary = effect;
        assert(reinterpret_cast<unsigned char*>(secondary) == storage + 0x6c);
        if (!i) destroy(secondary);
        else if (i == 1) destroy(static_cast<FUN_00b90ca0_BaseA*>(effect));
        else secondary->~FUN_00b90ca0_BaseB();
        assert(stage == (i == 2 ? 3 : 4));
    }
}
'''
    with TemporaryDirectory(prefix='hdr-downsample-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'HDR primary, secondary, non-deleting destruction passed')


if __name__ == '__main__':
    run()
