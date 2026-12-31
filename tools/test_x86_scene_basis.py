"""Check PC scene basis defaults through the generated Win32 field modifier paths."""
from test_scene_bounds import excerpt
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x64_startup_crt import numeric_storage
from x86_scene_basis import AIR, CORE, GRAVITY, PARTICLE, PLANE, SPHERE


def run():
    crt = numeric_storage()
    sphere = source(SPHERE)
    planar = source(PLANE)
    drag = source(PARTICLE + 'nipsysdragmodifier.cpp')
    start = drag.index('static const float s_fInfinity')
    assert 'g_UNIT_X' not in drag
    assert planar.count('FnvBasis::UnitX()') == planar.count('FnvBasis::UnitY()') == 2
    assert 'static_cast<char*>(this_ptr) + 0x74, FnvBasis::Identity' in planar
    assert 'FnvBasis::Copy(rotation, FnvBasis::Identity);' in sphere
    # Exercise the cache writes without simulating a constructor or vtable.
    cache = sphere[sphere.index('    ColliderPoint kMaxPoint ='):sphere.index('    return this;', sphere.index('    ColliderPoint kMaxPoint ='))]
    check('scene_basis', '\n'.join([
        r'''
#include <cassert>
#include <cmath>
#include <cfloat>
#include <initializer_list>
#include "fnv_win32_scene_basis.h"
// Isolate the C2C030 member initializer after the 0x18-byte modifier base.
struct NiPSysDragModifier {
    unsigned prefix[6];
    void* m_pkDragObj;
    NiPoint3 m_kDragDirection;
    float m_fDragStrength, m_fFirstLightParameter, m_fSecondLightParameter;
    unsigned after;
    NiPSysDragModifier();
};
#include <new>
''',
        drag[start:drag.index('\n{}', start) + 3],
        r'''
struct AirTmp {
    char prefix[0x40];
    NiPoint3 original, unit;
    unsigned after;
    void NiPSysAirFieldModifier_SetDirection(void*);
};
// Fixture for the two external boundaries of the gravity constructor.
struct NiPSysGravityFieldModifier {
    unsigned prefix[12];
    NiPoint3 originalDirection, normalizedDirection;
    unsigned after;
    NiPSysGravityFieldModifier* Ctor();
};
static int DAT_010bf2ac;
static int initialized;
static void ConstructFieldModifier(NiPSysGravityFieldModifier*) { ++initialized; }
struct ColliderPoint { float x,y,z; };
struct Transform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct Cache { unsigned before; Transform cachedNode, cachedOwner; unsigned after; };
static_assert(sizeof(Transform) == 0x34);
''',
        crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))],
        excerpt('src/staging/blk_00440000_od.cpp', 'float __cdecl NiSqrt_004579e0(float value)', '\n}'),
        excerpt(CORE + 'nimain/console/nipoint3.inl', 'float NiPoint3::ComputeMagnitude() const', '\n}'),
        excerpt(PARTICLE + 'nipsysgravityfieldmodifier_od_variant.cpp', 'void NiPoint3::Unitize()', '\n}'),
        method(source(AIR), 'void AirTmp::NiPSysAirFieldModifier_SetDirection('),
        method(source(GRAVITY), 'NiPSysGravityFieldModifier* NiPSysGravityFieldModifier::Ctor()'),
        'void clear(Cache* p) {', cache, '}',
        r'''
int main() {
    alignas(NiPSysDragModifier) unsigned char buf[sizeof(NiPSysDragModifier)];
    memset(buf, 0x55, sizeof buf);
    auto* drag = new (buf) NiPSysDragModifier;
    const float positiveX[] = {1.f, 0.f, 0.f};
    assert(!drag->m_pkDragObj && !memcmp(&drag->m_kDragDirection, positiveX, sizeof positiveX));
    assert(drag->m_fDragStrength == 0.05f && drag->m_fFirstLightParameter == FLT_MAX);
    assert(drag->m_fSecondLightParameter == FLT_MAX && buf[0x17] == 0x55 && buf[0x34] == 0x55);
    const float input[][3] = {{0,0,0}, {0,1.e-6f,0}, {0,-3,4}, {1,0,0}};
    AirTmp air;
    memset(&air, 0x55, sizeof(air));
    for (unsigned i=0; i<4; ++i) {
        float v[3];
        memcpy(v,input[i],sizeof(v));
        air.NiPSysAirFieldModifier_SetDirection(v);
        assert(!memcmp(&air.original, input[i], 12));
        if (i==2) assert(air.unit.x==0 && air.unit.y==-0.6f && air.unit.z==0.8f);
        else assert(air.unit.x==1 && air.unit.y==0 && air.unit.z==0);
        assert(air.prefix[63]==0x55 && air.after==0x55555555);
    }
    NiPSysGravityFieldModifier gravity;
    gravity.after=23;
    assert(gravity.Ctor()==&gravity && initialized==1 && gravity.after==23);
    const float negativeY[3]={-0.f,-1.f,-0.f};
    assert(!memcmp(&gravity.originalDirection,negativeY,12));
    assert(!memcmp(&gravity.normalizedDirection,negativeY,12));
    Cache c;
    memset(&c,0x55,sizeof(c));
    clear(&c);
    for (const Transform* t : {&c.cachedNode,&c.cachedOwner}) {
        assert(t->m_fScale==-FLT_MAX);
        for (int i=0;i<3;i++) {
            assert(t->m_Translate.components[i]==-FLT_MAX);
            for(int j=0;j<3;j++) {
                assert(t->m_Rotate.m_pEntry[i][j]==0);
                assert(FnvBasis::Identity[i][j]==float(i==j));
            }
        }
    }
    assert(c.before==0x55555555 && c.after==0x55555555);
}''']), headers=('include/NiPoint3.h', 'include/NiMatrix3.h'))


if __name__ == '__main__':
    run()
