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
    print('Win32: all four geometry methods have one mapped owner')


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
const NiPoint3 NiPoint3::ZERO{};
'''
    code += definition(decal, '__forceinline NiPoint3::NiPoint3(float px,') + '\n'
    code += function(decal, 'NiPoint3 NiPoint3::Cross(')
    code += function(unit('src/gamebryo2.2/corelibs/nimain/niplane.cpp'), 'NiPlane::NiPlane()')
    code += function(unit('src/fallout_shared/globalfunc.cpp'), 'float NiPlane::Distance(')
    code += function(unit('src/fallout/interface/interfacemanager.cpp'), 'NiPoint2 NiPoint2::operator*(')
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
