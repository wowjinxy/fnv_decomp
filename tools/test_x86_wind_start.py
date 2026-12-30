"""Test the two Win32 wind setters with the production rotation, transform and particle update."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    scene = source('src/staging/blk_00c40000_od.cpp')
    physics = source('src/staging/blk_00c60000_o2.cpp')
    shader = source('src/bsshader/particleshaderproperty.cpp')
    point = source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    check('wind_start', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstddef>
#include "NiMatrix3.h"
#include "fnv_asm_helpers.h"
''', next(line for line in point.splitlines() if line.startswith('const NiPoint3 NiPoint3::ZERO')),
        shader[shader.index('inline NiPoint3::NiPoint3(float'):shader.index('inline NiPoint3 NiPoint3::operator-(')],
        method(source('src/fallout_shared/tesobjectweap.cpp'), 'void __cdecl NiSinCos_004169a0(float fRadians'),
        method(source('src/fallout_shared/tesnpc.cpp'), 'void NiMatrix3::MakeZRotation(float fAngle)'),
        method(source('src/fallout_shared/tesimagespacemodifier.cpp'), 'NiPoint3* NiPoint3_TransformByMatrix3(NiPoint3* pOut'),
        scene[scene.index('// 00FBBB80 copies'):scene.index('class C46D60Stream {')],
        scene[scene.index('struct R465 {'):scene.index('void C465::BSWindModifier_Update')],
        method(scene, 'void C465::BSWindModifier_Update'),
        physics[physics.index('float DAT_011b02dc ='):physics.index('void bhkWindListener_SetWind(')],
        method(physics, 'void bhkWindListener_SetWind('), r'''
int main() {
    assert(windVelocity.x==0 && windVelocity.y==0 && windVelocity.z==0);
    assert(DAT_01267c14==0 && DAT_01267c18==0);
    bhkWindListener_SetWind(1.5f, -2.f);
    assert(DAT_01267c14==375 && DAT_01267c18==-2 && windVelocity.y==0);
    BSWindModifier_SetWind(0.5f, 0);
    assert(windVelocity.x==0 && windVelocity.y==50 && windVelocity.z==0);
    assert(DAT_01267c14==375 && DAT_01267c18==-2);
    C465 modifier{};
    modifier.unk18=0.5f;
    A465 data{};
    modifier.BSWindModifier_Update(5,&data);
    R465 particles[3]{};
    for(auto& p: particles) {
        p.point.Set(4, 9, -1);
        p.unk0c=17; p.unk10=23; p.unk18=42;
    }
    particles[0].time=3;
    particles[1].time=6;
    data.unk50=2;
    data.unk70=particles;
    modifier.BSWindModifier_Update(5,&data);
    assert(particles[0].point.y==59 && particles[1].point.y==-16 && particles[2].point.y==9);
    for(auto& p: particles) {
        assert(p.point.x==4 && p.point.z==-1 && p.unk0c==17 && p.unk10==23 && p.unk18==42);
    }
    BSWindModifier_SetWind(1, 1.57079632679f);
    assert(std::fabs(windVelocity.x+100)<0.0001 && std::fabs(windVelocity.y)<0.0001);
    assert(windVelocity.z==0);
    BSWindModifier_SetWind(0, 0);
    bhkWindListener_SetWind(0, 0);
    assert(windVelocity.x==0 && windVelocity.y==0 && windVelocity.z==0);
    assert(DAT_01267c14==0 && DAT_01267c18==0);
    modifier.BSWindModifier_Update(7,&data);
    assert(particles[0].point.y==59 && particles[1].point.y==-16);
}
''']), headers=['include/NiPoint3.h', 'include/NiMatrix3.h'])


if __name__ == '__main__':
    run()
