"""Win32 PC 011DEA30 is a frame step, 011C3C08 is an accumulated clock."""
from x86_doors import AI, SHARED, edit

MAIN = 'src/fallout/misc/main.cpp'
STEP = 'src/staging/blk_00440000_od.cpp'
WORLD = SHARED + 'tes.cpp'
# Only the audited consumers of this cell clock. Do not redirect timer objects.
CELL_READERS = (
    AI + 'combat/explosion.cpp', AI + 'combat/muzzleflash.cpp', AI + 'combat/projectile.cpp',
    'src/fallout/magic/magicballprojectile.cpp', 'src/fallout/magic/magicfogprojectile.cpp',
    'src/fallout/misc/saveload/bgssaveloadglobaldata.cpp',
    SHARED + 'tempeffects/bstempeffectdebris.cpp', SHARED + 'tempeffects/bstempeffectsimpledecal.cpp',
    SHARED + 'tesobjectcell.cpp', SHARED + 'tesobjectrefr.cpp',
)


def animation_clocks(s, path):
    if path not in (MAIN, STEP, WORLD, *CELL_READERS):
        return s
    header = '#include "fnv_win32_animation_clocks.h"\n'
    if path in (MAIN, STEP):
        s = edit(s, 'extern float DAT_011dea30;\n', '', 2 if path == MAIN else 1)
        if path == STEP:
            return header + s
        header += 'float DAT_011dea30 = 0.0f;\n'
    if path == WORLD:
        header += 'float DAT_011c3c08 = 0.0f;\n'
    if path == SHARED + 'tesobjectrefr.cpp':
        s = edit(s, '\nfloat DAT_011c3c08;\n', '\n')
        s = edit(s, 'extern float DAT_011c3c08;\n', '', 3)
    else:
        if path == AI + 'combat/explosion.cpp':
            s = edit(s, 'g_fB17A0CurrentTime', 'DAT_011c3c08', 2)
        elif path == 'src/fallout/magic/magicfogprojectile.cpp':
            s = edit(s, 'g_fGameTime_011c3c08', 'DAT_011c3c08', 2)
        s = edit(s, 'extern float DAT_011c3c08;\n', '')
    return header + s
