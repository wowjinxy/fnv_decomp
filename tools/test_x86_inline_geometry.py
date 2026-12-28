"""Compare inline Win32 shader/menu calculations to mapped Gamebryo methods."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x86_curve_owners import definition
from x64_frontier import I386, Object


def check_owners(response):
    # LNK2005 can initially report just the first inline/strong pair;
    # check every object, not only the ones that appeared in the log.
    expected = {
        '?Distance@NiPlane@@QBEMABVNiPoint3@@@Z': 'globalfunc',
        '?Cross@NiPoint3@@QBE?AV1@ABV1@@Z': 'bstempeffectsimpledecal',
        '??DNiPoint2@@QBE?AV0@M@Z': 'interfacemanager',
        '?MakeXRotation@NiMatrix3@@QAEXM@Z': 'tesobjectweap',
        '?CrossProduct@NiPoint3@@QBE?AV1@ABV1@@Z': 'nipoint3_h_unit',
        '?ProcessAndReturnValue_0053d280@NiPoint3@@QBE?AV1@M@Z': 'tesland',
        '?SetRow@NiMatrix3@@QAEXIMMM@Z': 'interfacemanager',
        '??0FUN_0045c620@@QAE@XZ': 'nicamera_od_variant',
        '??0FUN_00c5a9d0@reconstruct_c5a9d0@@QAE@XZ': 'blk_00c40000_od_ob1_variant',
        '?BSPortalGraph_AttachQAlwaysRenderChild@Owner_c5b5f0@fnv5b5f0@@QAEXPAVNiRefObject@@@Z':
            'blk_00c40000_od_ob1_variant',
    }
    owners = {name: [] for name in expected}
    for line in response.read_text().splitlines():
        path = Path(line.strip().strip('"'))
        if path.suffix.lower() != '.obj':
            continue
        if not path.is_absolute():
            path = response.parent / path
        raw = path.read_bytes()
        if not any(name.encode() in raw for name in expected):
            continue
        obj = Object(path)
        assert obj.machine == I386
        for symbol in obj.symbols:
            if symbol and symbol.storage == 2 and symbol.section > 0 and symbol.name in owners:
                owners[symbol.name].append(path.stem.partition('-')[2])
    for name, owner in expected.items():
        assert owners[name] == [owner], (name, owners[name])
    print('Win32: all', len(expected), 'geometry methods have one mapped owner')


def source():
    shader = unit('src/bsshader/shadowlightshader.cpp')
    light = unit('src/bsshader/shadowscenelight.cpp')
    menu = unit('src/bsmenu/debugtext_ob1_variant.cpp')
    weapon = unit('src/fallout_shared/tesobjectweap.cpp')
    decal = unit('src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp')
    assert 'NiPoint3::Cross(' not in unit('src/fallout/audio/impactmixer_ob1_variant.cpp')
    assert 'NiPoint2::operator*(' not in shader and 'NiPlane::Distance(' not in light
    assert 'NiMatrix3::MakeXRotation(' not in menu
    code = r'''
#include <cassert>
#include <cstring>
#include "fnv_asm_helpers.h"
#include "NiPoint2.h"
#include "NiPlane.h"
#include "NiSphere.h"
#include "NiMatrix3.h"
#include "NiFrustumPlanes.h"
const NiPoint3 NiPoint3::ZERO{};
'''
    code += definition(decal, '__forceinline NiPoint3::NiPoint3(float px,') + '\n'
    code += function(decal, 'NiPoint3 NiPoint3::Cross(')
    triangle = unit('src/staging/blk_00ea0000_o2.cpp')
    assert 'NiPoint3 kN(kTri.m_kPoint1.Cross(kTri.m_kPoint2));' in triangle
    assert 'NiPoint3::CrossProduct(' not in triangle
    points = unit('src/gamebryo2.2/corelibs/nimain/console/nipoint3.inl')
    # Isolate the two cross products from the CRT sqrt wrapper. The PC
    # threshold is a float widened to double at 01017CF8.
    code += 'const double DAT_01017cf8 = 1.0e-6f;\n'
    code += 'float NiSqrt_004579e0(float x) { return sqrtf(x); }\n'
    code += function(points, 'float NiPoint3::ComputeMagnitude() const')
    code += function(unit('src/fallout_shared/tesland.cpp'),
                     'NiPoint3 NiPoint3::ProcessAndReturnValue_0053d280(')
    code += function(points, 'NiPoint3 NiPoint3::CrossProduct(')
    code += function(unit('src/gamebryo2.2/corelibs/nimain/niplane.cpp'), 'NiPlane::NiPlane()')
    code += function(unit('src/fallout_shared/globalfunc.cpp'), 'float NiPlane::Distance(')
    code += function(unit('src/fallout/interface/interfacemanager.cpp'), 'NiPoint2 NiPoint2::operator*(')
    code += function(unit('src/fallout/interface/interfacemanager.cpp'), 'void NiMatrix3::SetRow(')
    scene = unit('src/staging/blk_00c40000_od_ob1_variant.cpp')
    for suffix in ('helpers', 'rtm'):
        variant = unit(f'src/staging/blk_00c40000_od_ob1_variant_{suffix}_variant.cpp')
        assert 'namespace reconstruct_c5a9d0' not in variant
        assert 'namespace fnv5b5f0' not in variant
    assert 'NiFrustumPlanes record2_2;' in scene
    code += 'void clearTest(NiFrustumPlanes* records, int recordCount, int kA114_2) {\n'
    for index in (2, 3):
        start = scene.index(f'records[recordCount + {index}].m_uiActivePlanes')
        code += scene[start:scene.index(';', start)+1] + '\n'
    code += '}\n'
    for op in ('+', '-'):
        code += function(shader, 'inline NiPoint2 NiPoint2::operator' + op + '(')
    code += function(menu, 'static void FloatingTextXRotation(')
    code += function(weapon, 'void __cdecl NiSinCos_004169a0(float fRadians')
    code += weapon[weapon.index('#define WEAP_M3_ROW'):weapon.index('#undef WEAP_M3_ROW')]
    code += '\nNiPoint2 uvTest(NiPoint2 DAT_011f962c, NiPoint2 DAT_011f9634, float ratio) {\n'
    start = shader.index('NiPoint2 delta = DAT_011f962c')
    code += shader[start:shader.index('if (ratio == 1.0f)', start)] + 'return uv;\n}\n'
    code += 'float sideTest(NiPlane plane, NiSphere bound) {\n'
    start = light.index('const float d = plane.m_kNormal')
    return code + light[start:light.index(';', start)+1] + '\nreturn d;\n}\n'


def run():
    cl, env = find_msvc('x86')
    code = source() + r'''
int main() {
    static_assert(sizeof(NiFrustumPlanes) == 0x64);
    for (int i = 0; i < 6; ++i) {
        NiFrustumPlanes planes[5];
        clearTest(planes, 0, i);
        for (int j = 0; j < 5; ++j) {
            unsigned mask = j == 2 || j == 3 ? (63u & ~(1u << i)) : 63u;
            assert(planes[j].m_uiActivePlanes == mask);
            for (const auto& p : planes[j].m_akCullingPlanes)
                assert(p.m_kNormal == 0 && p.y == 0 && p.z == 0 && p.m_fConstant == 0);
        }
    }
    NiMatrix3 rot;
    rot.SetRow(0,0,0,1); rot.SetRow(1,1,0,0); rot.SetRow(2,0,1,0);
    const float rows[3][3] = {{0,0,1},{1,0,0},{0,1,0}};
    assert(!memcmp(rot.m_pEntry, rows, sizeof rows));
    NiPoint2 a, b;
    a.x = 4; a.y = -7; b.x = -2; b.y = 1;
    NiPlane plane;
    plane.m_kNormal = 1; plane.y = 2; plane.z = -3; plane.m_fConstant = 4;
    const float values[] = {-2.f, 0.f, 0.5f, 1.f, 2.f, -1.57079637f, 1.57079637f};
    for (float t : values) {
        NiPoint2 uv = uvTest(a, b, t);
        NiPoint2 ref = (a - b) * t + b;
        assert(uv.x == ref.x && uv.y == ref.y);
        NiSphere bound{t, 5, 2, 1};
        assert(sideTest(plane, bound) == plane.Distance(NiPoint3(t,5,2)));
        NiMatrix3 local, mapped;
        FloatingTextXRotation(local, t);
        mapped.MakeXRotation(t);
        assert(!memcmp(&local, &mapped, sizeof local));
        assert(local.m_pEntry[1][2] == -local.m_pEntry[2][1]);
    }
    auto c = NiPoint3(1,2,3).Cross(NiPoint3(4,5,6));
    assert(c.x == -3 && c.y == 6 && c.z == -3);
    NiPoint3 axis(1,0,0);
    const float heights[] = {0.0f, 0.5e-6f, 1.0e-6f, 2.0e-6f, 12.0f, -12.0f};
    for (float h : heights) {
        const NiPoint3 edge(0,h,0);
        auto raw = axis.Cross(edge);
        auto normalized = axis.CrossProduct(edge);
        assert(raw.x == 0 && raw.y == 0 && raw.z == h);
        assert(normalized.x == 0 && normalized.y == 0);
        assert(normalized.z == (fabsf(h) <= DAT_01017cf8 ? 0.f : (h < 0 ? -1.f : 1.f)));
    }
    auto mean = NiPoint3(-6,0,9).ProcessAndReturnValue_0053d280(3);
    assert(mean.x == -2 && mean.y == 0 && mean.z == 3);
}
'''
    with TemporaryDirectory(prefix='inline-geometry-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'plane, UVs, cross product and X rotation passed')


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument('--response', type=Path)
    args = parser.parse_args()
    run()
    if args.response:
        check_owners(args.response)
