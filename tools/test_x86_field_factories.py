"""Check five factory bodies with allocation guards and sentinel method tables."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_basis import STAGING, PARTICLE


def run():
    staging = source(STAGING)
    radial = source(PARTICLE + 'nipsysradialfieldmodifier.cpp')
    start = staging.index('struct FUN_00c22a80_cls')
    code = [
        r'''
#include <cassert>
#include <cfloat>
#include "fnv_win32_scene_basis.h"
#include "fnv_point_zero.h"
const NiPoint3 NiPoint3::ZERO{};
struct NiObject {};
static unsigned constructed, requested;
static bool fail;
alignas(4) static unsigned char storage[0x50];
struct NiMemObject {
    static void* operator new(size_t n) noexcept {
        requested = n;
        return fail ? nullptr : storage+4;
    }
};
int DAT_010c0b5c, DAT_010bff2c, DAT_010be99c, DAT_010be604, DAT_010be774, DAT_010bdff4;
// Only the parent and allocator are fixtures. Include the real field initializer.
struct NiPSysPositionModifier {
    int base[6];
    NiPSysPositionModifier() { ++constructed; }
};
struct NiPSysFieldModifier : NiPSysPositionModifier {
    void* m_pkFieldObj;
    float m_fMagnitude, m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance, m_fMaxDistanceSqr;
};
static_assert(sizeof(NiPSysFieldModifier)==0x30);
''',
        method(radial, 'NiPSysFieldModifier* __fastcall ConstructFieldModifier('),
        staging[start:staging.index('\n};', start)+3],
        method(staging, 'FUN_00c22a80_cls* FUN_00c22a80_cls::InitDefaults()'),
    ]
    for name in ('DragField', 'RadialField', 'VortexField', 'TurbulenceField', 'Gravity'):
        code.append(method(staging, 'NiObject* __cdecl NiPSys'+name+'Modifier_CreateObject()'))
    code.append(r'''
int main() {
    struct Case { NiObject* (*make)(); unsigned bytes; int* table; };
    Case cases[] = {
        { NiPSysDragFieldModifier_CreateObject, 64, &DAT_010bff2c },
        { NiPSysRadialFieldModifier_CreateObject, 52, &DAT_010be99c },
        { NiPSysVortexFieldModifier_CreateObject, 60, &DAT_010be604 },
        { NiPSysTurbulenceFieldModifier_CreateObject, 60, &DAT_010be774 },
        { NiPSysGravityModifier_CreateObject, 64, &DAT_010bdff4 }
    };
    for (unsigned i=0;i<5;++i) {
        auto& test = cases[i];
        unsigned char expected[sizeof storage];
        memset(storage,0x55,sizeof storage);
        memcpy(expected,storage,sizeof storage);
        fail=true;
        assert(!test.make() && requested==test.bytes && !constructed);
        assert(!memcmp(expected,storage,sizeof storage));
        fail=false;
        requested=0;
        assert(test.make()==reinterpret_cast<NiObject*>(storage+4));
        assert(requested==test.bytes && constructed==1);
        constructed=0;
        unsigned char* p=expected+4;
        memcpy(p,&test.table,4);
        if (i==4) {
            const float body[9]={0,1,0,0,0,1,0,0,1};
            memcpy(p+0x18,body,sizeof body); // final word remains untouched
        } else {
            memset(p+0x18,0,13); // byte flag at +24, then padding
            memset(p+0x28,0,8);
            if (i==0) { p[0x30]=0; memset(p+0x34,0,12); }
            if (i==1) memset(p+0x30,0,4);
            if (i==2) memset(p+0x30,0,12);
            if (i==3) {
                const unsigned fields[3]={0,0x461c4000,0xff7fffff};
                memcpy(p+0x30,fields,sizeof fields);
            }
        }
        assert(!memcmp(expected,storage,sizeof storage));
    }
}''')
    check('field_factories', '\n'.join(code))


if __name__ == '__main__':
    run()
