"""Win32 sentinel and colour comparisons from the retained implementations."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    cl, env = find_msvc('x86')
    transform = source('src/gamebryo2.2/corelibs/nianimation/niquattransform.inl')
    primitive = source('src/fallout_shared/bgsprimitive.cpp')
    text = r'''
#include <cassert>
#include <float.h>
#include <limits>
#include "NiQuatTransform.h"
#include "NiColorA.h"

// Test fixture; only the comparison operators are under test here.
NiColorA::NiColorA(float r, float g, float b, float a): r(r),g(g),b(b),a(a) {}
'''
    for name in ('NiQuatTransform::NiQuatTransform()', 'bool NiQuatTransform::IsInvalid('):
        text += definition(transform, name) + '\n'
    for op in ('==', '!='):
        text += definition(primitive, 'bool NiColorA::operator' + op + '(') + '\n'
    text += r'''
int main() {
    static_assert(sizeof(NiQuatTransform)==32 && sizeof(NiColorA)==16);
    for (int i=0;i<8;++i) {
        NiQuatTransform t;
        assert(t.IsInvalid());
        float* fields[]={&t.m_kTranslate,&t.y,&t.z,&t.m_kRotate,&t.qy,&t.qz,&t.qw,&t.m_fScale};
        *fields[i]=0;
        assert(t.IsInvalid()==(i!=0 && i!=4 && i!=7));
    }
    NiColorA a(1,2,3,4);
    for(int i=0;i<4;++i) {
        NiColorA b=a;
        assert(a==b && !(a!=b));
        float* fields[]={&b.r,&b.g,&b.b,&b.a};
        *fields[i]=0;
        assert(a!=b && !(a==b));
        *fields[i]=std::numeric_limits<float>::quiet_NaN();
        assert(b!=b);
    }
}
'''
    with TemporaryDirectory(prefix='fnv-mapped-') as tmp:
        cpp = Path(tmp) / 'mapped.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: transform sentinel and RGBA comparisons passed')


if __name__ == '__main__':
    run()
