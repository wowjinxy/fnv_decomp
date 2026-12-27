"""Verify 00D36960 -> 00D36930 -> 00D34810 and both registration slots."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_linear_cast import AGENTS, CONVEX, FORWARD, LIST


def run():
    agents = source(AGENTS)
    code = r'''
#include <cassert>
#include <cstring>
#include <immintrin.h>
#include "fnv_win32_hk_linear_cast.h"
#include "fnv_win32_hk_collection_cast.h"
const float DAT_0104da48=3.40282e38f;
'''
    code += agents[agents.index('namespace fnv_00d34810 {'):agents.index('}  // namespace fnv_00d34810')]
    code += r'''
const __m128 DAT_010c44d0=_mm_set1_ps(-0.0f);
unsigned int DAT_010ce80c;
}
'''
    code += definition(source(CONVEX), 'extern "C" void __cdecl ' + FORWARD + '(') + '\n'
    code += definition(source(LIST), 'void __stdcall hkpListAgent_linearCast(') + '\n'
    code += r'''
using namespace fnv_00d34810;
int calls, optional;
Input_d2e9 original;
void hkpShapeCollectionAgent_staticLinearCast(const hkpCdBody* a, const hkpCdBody* b,
        const CollisionAgentContext* input, void* hit, void* start) {
    assert(int(a)==0x2340 && int(b)==0x1230);
    Input_d2e9 expected=original;
    expected.m_key.m_k0^=0x80000000u;
    expected.m_key.m_k1^=0x80000000u;
    expected.m_key.m_k2^=0x80000000u;
    expected.m_key.m_k3^=0x80000000u;
    assert(!memcmp(&expected,input,sizeof(expected)));
    auto check=[](void* p,int value) {
        auto r=static_cast<Record_d2e9*>(p);
        assert(r && r->m_vtbl==&DAT_010ce80c && r->m_fScalar==DAT_0104da48);
        assert(!memcmp(&r->m_key,&original.m_key,sizeof(r->m_key)));
        assert(r->m_uiFilterValue==value);
    };
    check(hit,0x4560);
    if (optional) check(start,optional); else assert(!start);
    ++calls;
}
// Only addresses of these other slots are needed in this fixture.
int hkpListAgent_createListBAgent, hkCollectorD347_ProcessState_00d34790, QueryClosestPoints;
void hkpListAgent_createListAAgent() { assert(false); }
int hkpShapeCollectionAgent_staticGetPenetrations;
int hkpShapeCollectionAgent_staticGetClosestPoints;
'''
    code += definition(agents, 'void __cdecl hkpListAgent_initAgentFuncInverse(void** p)') + '\n'
    code += definition(agents, 'void __cdecl hkpListAgent_initAgentFunc(void* apObject)\n{') + '\n'
    code += r'''
int main() {
    void* slots[5]{};
    auto flags=reinterpret_cast<unsigned char*>(slots+4);
    hkpListAgent_initAgentFunc(slots);
    assert(slots[3]==(void*)&hkpShapeCollectionAgent_staticLinearCast && flags[0]==1 && flags[1]==1);
    hkpListAgent_initAgentFuncInverse(slots);
    assert(slots[3]==(void*)&hkpShapeCollectionAgent_staticLinearCast_UpdateState_00d34810);
    assert(flags[0]==0 && flags[1]==1);
    memset(&original,0x5a,sizeof(original));
    original.m_key={0,0x80000000,0x3f800000,0xc0000000};
    Input_d2e9 input=original;
    for (int i=0;i<2;++i) {
        optional=i?0x6780:0;
        hkpListAgent_linearCast(0x1230,0x2340,int(&input),0x4560,optional);
        assert(!memcmp(&input,&original,sizeof(input)));
    }
    assert(calls==2);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-cast-') as tmp:
        cpp = Path(tmp) / 'cast.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(Path(__file__).resolve().parent / 'x64'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: cast forwarding, swapped bodies and registration passed')


if __name__ == '__main__':
    run()
