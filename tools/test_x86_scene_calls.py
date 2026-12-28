"""Exercise the two distinct Win32 frustum paths using native source bodies."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    main = 'src/gamebryo2.2/corelibs/nimain/'
    init = unit(main + 'niavobject.cpp')
    camera = unit(main + 'nicamera.cpp')
    ctor = unit('src/staging/blk_00bc0000_o2.cpp')
    debug = unit('src/bsmenu/debugtext_ob1_variant.cpp')
    assert 'NiAVObject::UpdateProperties()' not in debug
    assert debug.count('->UpdateProperties();') == 3
    assert 'NiCamera::UpdateViewFrustum(' not in ctor
    first = ctor.index('    NiFrustum kFrustum{};')
    last = '    m_kViewFrustum = kFrustum;'
    code = r'''
#include <cassert>
#include <cmath>
#include "NiFrustum.h"
class NiCamera {
public:
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist, m_fMaxFarNearRatio;
    void UpdateViewFrustum(const NiFrustum&);
    void setup();
};
'''
    code += function(init, 'void NiFrustum::Init(bool')
    code += function(camera, 'void NiCamera::UpdateViewFrustum(')
    code += 'void NiCamera::setup() {\n' + ctor[first:ctor.index(last, first)+len(last)]
    code += r'''
}
int main() {
    NiCamera cam{};
    cam.m_fMinNearPlaneDist = 5;
    cam.m_fMaxFarNearRatio = 256;
    cam.setup();
    auto& f = cam.m_kViewFrustum;
    assert(f.m_fNearPlane == 1 && f.m_fFarPlane == 2048 && !f.m_bOrthographic);
    assert(f.m_fLeftBound == -f.m_fRightBound && f.m_fBottomBound == -f.m_fTopBound && f.m_fRightBound == f.m_fTopBound);
    assert(fabsf(f.m_fRightBound - 1.0f) < 0.000001f);
    NiFrustum source = f;
    f.pad1 = 0x79;
    f.pad2 = 0x5381;
    f.Init(true);
    assert(f.m_bOrthographic && f.pad1 == 0x79 && f.pad2 == 0x5381 && f.m_fFarPlane == 2048);
    source.m_fLeftBound = -3;
    source.m_fRightBound = 2;
    source.m_fTopBound = 5;
    source.m_fBottomBound = -7;
    cam.UpdateViewFrustum(source);
    assert(f.m_fNearPlane == 8 && f.m_fFarPlane == 2048 && !f.m_bOrthographic);
    assert(f.m_fLeftBound == -3 && f.m_fRightBound == 2 && f.m_fTopBound == 5 && f.m_fBottomBound == -7);
    assert(f.pad1 == 0x79 && f.pad2 == 0x5381 && source.m_fNearPlane == 1);
    source.m_fFarPlane = 256;
    source.Init(true);
    cam.UpdateViewFrustum(source);
    assert(f.m_fNearPlane == 5 && f.m_bOrthographic);
    source.m_fNearPlane = 9;
    cam.UpdateViewFrustum(source);
    assert(f.m_fNearPlane == 9);
    f.m_fFarPlane = 4096;
    cam.UpdateViewFrustum(f);
    assert(f.m_fNearPlane == 16 && f.m_fFarPlane == 4096 && f.m_bOrthographic);
}
'''
    with TemporaryDirectory(prefix='frustum-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'raw frustum setup, clamp order and member writes passed')


if __name__ == '__main__':
    run()
