"""Check the actual Win32 contact arrow with an isolated draw observer."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import unit
from test_vector_checks import release_image
from x86_staging_owners import VIEW


SETUP = r'''
#include <windows.h>
#include <cassert>
#include <cmath>
#include <intrin.h>
#include "hkMonitorStream.h"
#include "fnv_win32_contact_arrow.h"
using LocalM128 = __m128;
unsigned long DAT_0126835c;
struct ProfEntry { const char* name; unsigned tsc; unsigned unk08; };
const float DAT_01011d78=0, DAT_01017718=3, DAT_01016248=0.5f;
const LocalM128 DAT_010ec7f0 = _mm_set1_ps(1);
'''

TEST = r'''
static Vec67 starts[3], ends[3];
static int calls;
static int body;
void Target::Draw(const Vec67* a, const Vec67* b, int color, void* id, int tag) {
    assert(calls < 3 && color==27 && id==&body && tag==32);
    starts[calls]=*a;
    ends[calls++]=*b;
}
#define UNUSED(slot) void Target::slot() { assert(false); }
UNUSED(v00) UNUSED(v04) UNUSED(v08) UNUSED(v0c) UNUSED(v10)
UNUSED(v14) UNUSED(v18) UNUSED(v1c) UNUSED(v20)

int main() {
    DAT_0126835c=TlsAlloc();
    hkMonitorStream stream{};
    ProfEntry records[6]{};
    stream.m_end.m_storage=(char*)records;
    stream.m_capacityMinus16.m_storage=(char*)(records+6);
    assert(TlsSetValue(DAT_0126835c,&stream));
    Target observer;
    alignas(16) Contact67 contact{{2,3,4,0},{}};
    auto draw=[&](float x) {
        calls=0;
        contact.normal.x=x;
        hkContactPointViewer_displayArrow(&observer,&contact,&contact.normal,27,&body,32);
    };
    draw(0);
    assert(!calls);
    draw(0.0005f);
    assert(calls==3);
    draw(2);
    assert(calls==3 && starts[0].x==2 && ends[0].x==4);
    for (int j=1;j<3;++j) {
        assert(starts[j].x==4 && starts[j].y==3 && starts[j].z==4);
        assert(fabsf(ends[j].x-3.7f)<0.00001f && ends[j].y==3);
        assert(fabsf(ends[j].z-(j==1?3.7f:4.3f))<0.00001f);
    }
    assert(stream.m_end.m_storage==(char*)(records+6));
    for (int j=0;j<6;j+=2) {
        assert(!strcmp(records[j].name,"TthkContactPointViewer_displayArrow"));
        assert(!strcmp(records[j+1].name,"Et"));
    }
    assert(TlsFree(DAT_0126835c));
}
'''


def main():
    cl, env = find_msvc('x86')
    text = unit(VIEW + '_rtmfull_variant.cpp')
    constants = text[text.index('extern const float DAT_01019de0'):text.index('extern const LocalM128 DAT_010ec7f0')]
    with TemporaryDirectory(prefix='contact-arrow-') as folder:
        work = Path(folder)
        cpp = work / 'arrow.cpp'
        cpp.write_text(SETUP + constants + text[text.index('struct ContactArrowVector67'):] + TEST,
                       encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/MT', '/EHsc', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=10, check=True)
            release_image(exe)
            print('Win32', mode, 'contact arrow threshold, three lines and monitor passed')


if __name__ == '__main__':
    main()
