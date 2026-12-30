"""Win32: preserve the two float wrappers and direct double CRT callers."""
from x86_doors import edit
from x86_media_state import MEDIA
from x86_radio_stations import RADIO

ACTOR = 'src/fallout/ai/actor.cpp'
RENDERER = 'src/fallout_shared/renderer.cpp'
FORMULAS = 'src/fallout_shared/aiformulas.cpp'
BRANCH = 'src/speedtree/branch_ob1_variant.cpp'
TREE = 'src/speedtree/speedtreert_ob1_variant.cpp'
HEADER = '#include "fnv_win32_power.h"\n'
FORWARD = '::fnv_004dd130::pow_004dd130('
OUTER = {
    ACTOR: 1, MEDIA: 1,
    'src/fallout_shared/gameplayformulas.cpp': 3,
    'src/fallout_shared/magic/magicformulas.cpp': 2,
    'src/fallout_shared/sky/sun.cpp': 1,
}


def power(s, path):
    if path == RENDERER:
        s = edit(s, 'double __cdecl FUN_00ec9ac0(double, double);\n', '')
        s = edit(s, 'return (float)FUN_00ec9ac0(_X, _Y);',
                 'return static_cast<float>(::FnvPower::pow(_X, _Y));')
        s = edit(s, 'extern "C" float __cdecl powf_004dd150(float, float);\n', '')
        s = edit(s, 'return powf_004dd150(_X, _Y);', 'return ::powf_004dd150(_X, _Y);')
        s = edit(s, 'float __cdecl GRApplyGamma(float _X, float _Y);\n', '')
        return HEADER + edit(s, 'GRApplyGamma(', FORWARD, 3)
    if path == RADIO:
        s = edit(s, 'float powf_004dd150(float, float);\n', '')
        s = edit(s, 'float __cdecl powf_004dd150(float, float);\n', '')
        return HEADER + edit(s, 'powf_004dd150(', '::powf_004dd150(', 3)
    if path in OUTER:
        if path == ACTOR:
            s = edit(s, 'float __cdecl xPow(float afA, float afB);\n', '')
            s = edit(s, 'xPow(qtOMjSX, 3.0f)', '::powf_004dd150(qtOMjSX, 3.0f)')
        s = edit(s, 'float __cdecl pow_004dd130(float, float);\n', '')
        return HEADER + edit(s, 'pow_004dd130(', FORWARD, OUTER[path])

    # Existing 00EC9AC0 calls take two doubles even when both operands
    # are floats. Preserve their implicit conversions and casts.
    if path == FORMULAS:
        s = edit(s, 'double FUN_00ec9ac0(double, double);\n', '')
        return HEADER + edit(s, 'FUN_00ec9ac0(', '::FnvPower::pow(')
    if path == BRANCH:
        s = edit(s, 'extern double __cdecl FUN_00ec9ac0(double, double);\n', '', 2)
        s = edit(s, 'double __cdecl FUN_00ec9ac0(double, double);\n', '')
        return HEADER + edit(s, 'FUN_00ec9ac0(', '::FnvPower::pow(', 3)
    if path == TREE:
        s = edit(s, 'extern "C" double __cdecl FUN_00ec9ac0(double, double);\n', '')
        return HEADER + edit(s, 'FUN_00ec9ac0(', '::FnvPower::pow(', 2)
    return s
