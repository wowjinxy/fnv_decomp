"""Check 00C66320 quaternion order and destination aliasing on Win32."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    text = source('src/havok/animation/animation/animation/interleaved/'
                  'hkainterleaveduncompressedanimation_gs_ehsc_nogs_noehsc_variant.cpp')
    code = r'''
#include "hkVector4.h"
#include "hkQuaternion.h"
#include <cassert>
#include <cstring>
static_assert(sizeof(hkQuaternion) == 16);
''' + definition(text, '__forceinline hkQuaternion::hkQuaternion()') + '\n' + definition(
        text, 'inline __declspec(noinline) void hkQuaternion::setMul(') + r'''
void check(const float* a, const float* b) {
    float expected[] = {
        a[3]*b[0]+a[0]*b[3]+a[1]*b[2]-a[2]*b[1],
        a[3]*b[1]+a[1]*b[3]+a[2]*b[0]-a[0]*b[2],
        a[3]*b[2]+a[2]*b[3]+a[0]*b[1]-a[1]*b[0],
        a[3]*b[3]-a[0]*b[0]-a[1]*b[1]-a[2]*b[2]
    };
    for (int test = 0; test < 3; ++test) {
        alignas(16) hkQuaternion x, y, z;
        memcpy(&x, a, 16);
        memcpy(&y, b, 16);
        hkQuaternion& result = test == 1 ? x : test == 2 ? y : z;
        result.setMul(x, y);
        float data[4];
        memcpy(data, &result, 16);
        for (int i = 0; i < 4; ++i) assert(data[i] == expected[i]);
        if (test != 1) assert(!memcmp(&x, a, 16));
        if (test != 2) assert(!memcmp(&y, b, 16));
    }
}
int main() {
    float choices[][4] = {{1,0,0,0}, {0,1,0,0}, {0,0,1,0}, {0,0,0,1},
                            {1,-3,5,2}, {2,1,-4,3}, {0,0,0,0}};
    for (auto& a : choices) for (auto& b : choices) check(a,b);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-quaternion-') as tmp:
        cpp = Path(tmp) / 'quaternion.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 147 quaternion products passed')


if __name__ == '__main__':
    run()
