"""Exercise the Win32 menu fade and particle clamp using the shared PC binary64 bounds."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

PROBE = r'''
#include <cassert>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <limits>
#include "FnvFloatConstants.h"
#include "StartMenu.h"
#include "Tile.h"

const double* OwnerAddress();
static_assert(sizeof(DAT_01012060) == 8 && offsetof(StartMenu, m_pTiles) == 0x28);

// Observe only the trait lookup, read and fade submission at the Tile boundary.
static Tile* observed;
static int trait, lookups, reads, writes;
static float alpha, start, endValue, duration;
int __cdecl GetTileValueID(const char* name, int fallback) {
    assert(!std::strcmp(name, "_alpha") && fallback == -1);
    ++lookups;
    return 0xfa9;
}
float Tile::GetFloat(int id) {
    assert(this == observed && id == trait);
    ++reads;
    return alpha;
}
void Tile::SetTraitFade(int id, float from, float to, float time, TILE_FADE_CONTROL_TYPE control) {
    assert(this == observed && id == trait && control == 0);
    ++writes;
    start = from; endValue = to; duration = time;
}

#include "fade.inl"
#include "spread.inl"
static_assert(offsetof(NiPSysAirFieldSpreadCtlr, unk3c) == 0x3c);
static_assert(offsetof(FUN_00c2f3f0Target, unk64) == 0x64);

int main() {
    unsigned long long bits;
    std::memcpy(&bits, &DAT_01012060, sizeof(bits));
    assert(bits == 0 && OwnerAddress() == &DAT_01012060);
    alignas(StartMenu) unsigned char image[sizeof(StartMenu)] = {};
    alignas(Tile) unsigned char tile[sizeof(Tile)] = {};
    auto* menu = reinterpret_cast<StartMenu*>(image);
    observed = reinterpret_cast<Tile*>(tile);
    menu->m_pTiles[3] = observed;
    const int absent[] = {2, -1, 23};
    for (int index : absent) menu->FadeOptionTile(index, true, 42, 1.0f);
    assert(!lookups && !reads && !writes);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    auto check = [&](bool in, float value, float time, bool submit, float expected = 0) {
        lookups = reads = writes = 0;
        alpha = value;
        trait = in ? 0xfa9 : 42;
        menu->FadeOptionTile(3, in, in ? INT_MIN : trait, time);
        assert(lookups == int(in) && reads == 1 && writes == int(submit));
        if (!submit) return;
        assert(start == (in ? 0 : 255) && endValue == (in ? 255 : 0));
        assert(!std::signbit(start) && !std::signbit(endValue));
        assert(std::isnan(expected) ? std::isnan(duration) : !std::memcmp(&duration, &expected, sizeof(float)));
    };
    check(false, 1, -1, true, 0.25f);
    check(false, 1, +0.0f, true, +0.0f);
    check(false, 1, -0.0f, true, -0.0f);
    check(false, 1, nan, true, nan);
    check(false, +0.0f, 1, false);
    check(false, -0.0f, 1, false);
    check(false, -1, 1, false);
    check(false, nan, 1, false);
    check(true, 254, 0.75f, true, 0.75f);
    check(true, 255, 1, false);
    check(true, nan, 1, false);

    FUN_00c2f3f0Target target{};
    NiPSysAirFieldSpreadCtlr controller{};
    controller.unk3c = &target;
    auto spread = [&](float input, float expected) {
        controller.SetTargetFloatValue_00c2f3f0(input);
        float result;
        controller.GetTargetFloatValue_00c2f3e0(result);
        assert(std::isnan(expected) ? std::isnan(result) : !std::memcmp(&result, &expected, sizeof(float)));
    };
    const float inf = std::numeric_limits<float>::infinity();
    spread(-inf, 0.0f);
    spread(-1.0f, 0.0f);
    spread(-0.0f, -0.0f);
    spread(0.0f, 0.0f);
    spread(0.625f, 0.625f);
    spread(1.0f, 1.0f);
    spread(std::nextafter(1.0f, inf), 1.0f);
    spread(inf, 1.0f);
    spread(nan, nan);
}
'''


def run():
    cl, env = find_msvc('x86')
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='menu-zero-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        owner = section('src/bsmenu/menu.cpp', 'extern const double DAT_01012060 =', end=';')
        fade = section('src/fallout/interface/menus/startmenu.cpp', 'void StartMenu::FadeOptionTile(')
        if fade.count('DAT_01012060') != 2:
            raise RuntimeError('Expected shared zero comparisons for both duration and alpha')
        (out / 'zero.cpp').write_text('#include "FnvFloatConstants.h"\n' + owner +
                                      '\nconst double* OwnerAddress() { return &DAT_01012060; }')
        one = section('src/bsshader/bsshadermanager.cpp', 'extern const double DAT_01012070 =', end=';')
        (out / 'one.cpp').write_text('#include "FnvFloatConstants.h"\n' + one)
        particle = 'src/gamebryo2.2/corelibs/niparticle/nipsysagedeathmodifier.cpp'
        (out / 'spread.inl').write_text('\n'.join((
            section(particle, 'struct FUN_00c2f3f0Target', end='\n};'),
            section(particle, 'struct NiPSysAirFieldSpreadCtlr', end='\n};'),
            section(particle, 'void __thiscall NiPSysAirFieldSpreadCtlr::GetTargetFloatValue_00c2f3e0('),
            section(particle, 'void __thiscall NiPSysAirFieldSpreadCtlr::SetTargetFloatValue_00c2f3f0('),
        )), encoding='latin1')
        (out / 'fade.inl').write_text(fade, encoding='latin1')
        (out / 'probe.cpp').write_text(PROBE)
        prepare_headers(out, ROOT / 'tools/x64', out / 'probe.cpp')
        exe = out / 'menu-zero.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', mode,
                            'zero.cpp', 'one.cpp', 'probe.cpp', '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected Win32 menu zero test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=12)
            print(f'Win32 {mode}: shared binary64 bounds, signed durations, option fades and particle clamp passed')


if __name__ == '__main__':
    run()
