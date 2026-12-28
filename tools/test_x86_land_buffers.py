"""Win32 LAND buffer lifecycle in isolation from texture/setting initialization."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x86_land_buffers import CONTEXT, OWNER, STATE

PREFIX = r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <new>
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "src/bsshader/imagespaceeffectparam.h"

static void* allocations[9];
static unsigned allocated, released, initializations;
static float tiling;
void* operator new[](size_t bytes) {
    assert(allocated < 9);
    static const size_t sizes[] = {3072,4624,3468,289,2312,3468,3468,3468,3468};
    assert(bytes == sizes[allocated]);
    return allocations[allocated++] = malloc(bytes);
}
void operator delete[](void* ptr) noexcept {
    static const unsigned order[] = {0,1,2,4,3,5,6,7,8};
    assert(released < 9 && allocations[order[released]] == ptr);
    ++released;
    free(ptr);
}
'''

TEST = r'''
int main() {
    using namespace TESLandInit;
    assert(!ready && !references && !indices && !quadrants[3]);
    for (unsigned pass=1; pass<=2; ++pass) {
        allocated = released = 0;
        tiling = pass == 1 ? 0.f : 2.f;
        retain();
        assert(ready && references == 1 && allocated == 9);
        retain();
        assert(references == 2 && initializations == pass);
        drop();
        assert(ready && references == 1 && !released);
        for (int y=0; y<17; ++y) for (int x=0; x<17; ++x) {
            int i = y*17+x;
            assert(colors[i].r==1 && colors[i].g==1 && colors[i].b==1 && colors[i].a==0);
            assert(normals[i].x==0 && normals[i].y==0 && normals[i].z==1 && flags[i]==1);
            float scale = pass==1 ? 4.f : .5f;
            assert(texcoords[i].x==x*scale && texcoords[i].y==y*scale);
            for (unsigned q=0; q<4; ++q) {
                auto& v=quadrants[q][i];
                assert(v.x==128*x-((q&1)?0:2048) && v.y==128*y-((q&2)?0:2048));
                assert(v.z==-2048);
            }
            if (x==16 || y==16) continue;
            const int corners[2][6]={{18,17,0,0,1,18},{17,0,1,1,18,17}};
            for (int k=0; k<6; ++k)
                assert(indices[(y*16+x)*6+k]==i+corners[(x+y)&1][k]);
        }
        drop();
        assert(!ready && references == 0 && released == 9);
    }
}
'''


def run():
    src = unit(OWNER)
    assert STATE in src and 'namespace TESLandInit' not in unit(CONTEXT)
    points = unit('src/gamebryo2.2/corelibs/nisystem/nimemobject.cpp')
    # Isolate the generated table code; supply only the tiling setting and
    # omit its diagnostic, which are not part of the storage ownership test.
    tables = src[src.index('    indices = new unsigned short'):src.index('#pragma function(memcpy)', src.index('    ready = true;'))]
    tables = tables.replace('*DAT_011c9f2c.Setting_Float_00403e20()', 'tiling')
    tables = tables.replace('Warning_005b5e40(s_szTilingWarning);', '')
    guard = src[src.index('    if (!TESLandInit::ready)'):src.index('    ourMemset(&this->m_1c')]
    count = src[src.index('    TESLandInit::references++;'):src.index('\n}', src.index('    TESLandInit::references++;'))]
    release = src[src.index('    if (--TESLandInit::references'):src.index('        g_landNiPointer = 0;')]
    code = PREFIX + definition(points, 'NiPoint2::NiPoint2(float') + '\n'
    code += definition(src, '__forceinline NiPoint3::NiPoint3(float px,') + '\n' + STATE
    code += '\nvoid TESLandInit::TESObjectLAND_InitializeStatics() {\n    ++initializations;\n' + tables
    code += '\nvoid retain() {\n' + guard + count + '\n}\nvoid drop() {\n' + release + '    }\n}\n'
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='land-tables-') as folder:
        work = Path(folder)
        (work / 'land.cpp').write_text(code + TEST, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT),
                            'land.cpp', '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'LAND indices, quadrant positions, tiling and two ownership cycles passed')


if __name__ == '__main__':
    run()
