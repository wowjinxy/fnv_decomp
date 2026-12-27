"""Exercise the Win32 rigid-body clone scale and motion classification."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import RIGID, SCALE, DYNAMIC, definition


def run():
    unit = source(RIGID + '.cpp')
    code = '#include <cassert>\n#include <cstddef>\n#include <cstring>\n'
    code += definition(unit, 'struct ScaledBody\n{') + ';\n'
    code += definition(unit, SCALE) + '\n' + definition(unit, DYNAMIC)
    code += r'''
static_assert(offsetof(ScaledBody, m70)==0x70);
static_assert(offsetof(ScaledBody, vA0)==0xa0);
static_assert(offsetof(ScaledBody, fB0)==0xb0);

// Independent reference for the PC's intermediate precision and spill point.
__declspec(noinline) float cube87(float f) {
    float value;
    __asm {
        fld f
        fmul f
        fmul f
        fstp value
    }
    return value;
}
int main() {
    for (int value=-4; value<=16; ++value) {
        int motion=value;
        bool dynamic=(value==1 || value==2 || value==3 || value==6);
        assert(bhkRigidBody_IsMotionTypeDynamic(&motion)==dynamic && motion==value);
    }
    float factors[]={0.f, -0.f, 1.f, -2.f, 3.f, 0.5f, 1.07f, 0.33f};
    for (float f : factors) {
        alignas(16) ScaledBody body;
        memset(&body,0x52,sizeof(body));
        for (int i=0; i<12; ++i) body.m70[i]=i-4.f;
        for (int i=0; i<4; ++i) body.vA0[i]=i+.5f;
        body.fB0=-7.f;
        ScaledBody expected;
        memcpy(&expected,&body,sizeof(body));
        for (int i=0; i<12; ++i) if ((i&3)!=3) expected.m70[i]*=cube87(f);
        for (auto& x : expected.vA0) x*=f;
        expected.fB0*=f;
        body.Scale(f);
        assert(!memcmp(&body,&expected,sizeof(body)));
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-rigid-') as tmp:
        cpp = Path(tmp) / 'rigid.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: rigid motion, cubic matrix and linear fields passed')


if __name__ == '__main__':
    run()
