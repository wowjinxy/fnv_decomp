"""Exercise the retained Win32 sweep, spherical mapping and penetration owners."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x86_hk_variant_owners import ROOT, AGENT, EXTRA


def run():
    cl, env = find_msvc('x86')
    for path, (_, sig) in EXTRA.items():
        assert 'extern "C" void ' + sig + '\n{' not in unit(path)
    sweep = unit(ROOT + 'common/base/math/swepttransform/hkswepttransformutil.cpp')
    sphere = unit(ROOT + 'common/internal/geometryprocessing/hkgeometryprocessing_gs_nogs_variant.cpp')
    hit = unit(AGENT + 'convexagent/spheresphere/hkpspheresphereagent_gs_ehsc_nogs_noehsc_variant.cpp')
    code = r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <windows.h>
#include <intrin.h>
DWORD DAT_0126835c;
'''
    for src, first, addr in ((sweep, 'struct TransformData\n', '00cf20d0'),
                             (sphere, 'struct SphereInput276\n', '00de9650'),
                             (hit, 'struct SRadius\n', '00d3f6a0')):
        marker = '// @fnv 0x' + addr
        code += src[src.index(first):src.index(marker)] + function(src, marker)
    code += r'''
struct Listener : SListener {
    SProxy *a, *b;
    int count = 0;
    void v00() override { assert(false); }
    void v04(SProxy* x, SProxy* y) override { assert(x==a && y==b); ++count; }
};
int main() {
    TransformData data{};
    data.row0 = _mm_setr_ps(1,2,3,4);
    data.row1 = _mm_setr_ps(5,6,7,8);
    data.row2 = _mm_setr_ps(9,10,11,12);
    data.output = _mm_set1_ps(77);
    data.transform = _mm_setr_ps(2,3,4,50);
    data.translation = _mm_setr_ps(6,7,8,9);
    data.zero = _mm_set1_ps(100);
    __m128 src = _mm_setr_ps(1,2,3,4);
    hkSweptTransformUtil_warpToPosition(&src, &data);
    for(int i=0; i<4; ++i) {
        assert(data.sourceCopy.m128_f32[i] == i+1 && data.zero.m128_f32[i] == 0);
        assert(data.output.m128_f32[i] == (i==3 ? 77 : 54+10*i));
        assert(data.output2.m128_f32[i] == (i==3 ? 0 : 54+10*i));
        assert(data.output3.m128_f32[i] == i+6);
    }
    for(int i=0; i<=8; ++i) for(int j=0; j<=8; ++j) {
        SphereInput276 in{i/8.f, j/8.f};
        SphereOutput276 out;
        Geometry_MapCoordinatesToSphere(&in, &out);
        auto v=out.value.m128_f32;
        assert(std::abs(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]-1.f)<1e-5f && v[3]==0);
        if (i==4 && j==4) assert(v[2]==1.f);
    }
    DAT_0126835c = TlsAlloc();
    assert(DAT_0126835c != TLS_OUT_OF_INDEXES);
    STraceRec trace[3]{};
    STraceBuf buf{nullptr,trace,nullptr,trace+2};
    assert(TlsSetValue(DAT_0126835c, &buf));
    SRadius r1{}, r2{};
    r1.m_fBoundRadius=1; r2.m_fBoundRadius=2;
    SCenter c1{}, c2{};
    SProxy a{&r1,nullptr,&c1}, b{&r2,nullptr,&c2};
    Listener listener;
    listener.a=&a; listener.b=&b;
    for(int x=4; x>=2; --x) {
        c2.m_vCenter.quad = _mm_setr_ps(float(x),0,0,111);
        hkpSphereSphereAgent_staticGetPenetrations(&a,&b,nullptr,&listener);
        assert(listener.count == (x<3));
        assert(buf.unk04==trace+2 && !trace[2].unk00);
    }
    assert(!strcmp(trace[0].unk00,"TtSphereSphere") && !strcmp(trace[1].unk00,"Et"));
    assert(TlsFree(DAT_0126835c));
}
'''
    with TemporaryDirectory(prefix='hk-owners-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode, str(cpp),
                            '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'warp, 81 sphere samples, contact threshold and trace passed')


if __name__ == '__main__':
    run()
