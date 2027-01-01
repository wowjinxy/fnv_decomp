"""PC TESWaterSystem: shared zero point, script colours and owned WATER name."""
from x86_doors import block, edit
from x86_water_root import OWNER, WATER

POINT = 'src/gamebryo2.2/corelibs/nimain/nipoint2.cpp'


def water_defaults(text, path):
    if path == POINT:
        # 011F4980 is in the zero-filled tail of .data. FB9810 and FB9830
        # copy both floats from here, not from private water-only constants.
        return text + '\nNiPoint2 DAT_011f4980;\n'
    if path == WATER:
        # Ripple and wading offsets: six calls with fixed bounds; the
        # displacement simulation at 4E8EC0 uses a variable scale and flips Y.
        for qual in ('', 'const '):
            text = edit(text, 'extern ' + qual + 'float DAT_010231a0, DAT_0102319c, DAT_01016248, DAT_0102295c;\n', '')
        text = edit(text, 'float LinearInterpolate(float, float, float, float, float);\n', '', 2)
        text = edit(text, 'float __cdecl LinearInterpolate(float a, float b, float c, float d, float e);\n', '')
        text = edit(text, 'DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, ',
                    '-0.5f, 0.5f, -512.0f, 512.0f, ', 6)
        text = edit(text, ' = LinearInterpolate(', ' = ::LinearInterpolate(', 8)
        return 'float __cdecl LinearInterpolate(float, float, float, float, float);\n' + text
    if path != OWNER:
        return text
    text = block(text, 'class FUN_006815c0\n', 'class FUN_0048f200\n',
                 '#include "NiPoint2.h"\n#include "NiColorA.h"\n#include "NiFixedString.h"\n\n')
    text = block(text, 'class FUN_00414430\n', 'bool DAT_011ff100;', '')
    text = block(text, 'extern const float DAT_01016248;\n', 'int DAT_011c7a44;', '''\
// 005D3748, 005D38F8 and 005D3AA8 write these same four-float colours.
NiColorA DAT_011ff3b8, DAT_011ff3c8, DAT_011ff3d8;
int DAT_011c7a3c;
extern NiPoint2 DAT_011f4980;
static NiFixedString* DAT_011c7a54;
static_assert(sizeof(NiColorA) == 0x10 && sizeof(NiFixedString) == 4);
''')
    text = edit(text, 'FUN_006815c0 kPoint28;', 'NiPoint2 kPoint28;')
    text = edit(text, ' = FUN_00414430(', ' = NiColorA(', 3)
    text = edit(text, 'DAT_01016248, DAT_01016248', '0.5f, 0.5f')
    # Ordinary 401000 allocation and 4B9900 -> 4381B0 / 401030 cleanup.
    text = edit(text, 'new FUN_00438170("WATER")', '::new NiFixedString("WATER")')
    text = block(text, 'struct Owned_4e19c0\n', 'struct Ptr_4e19c0\n', '')
    return edit(text, '    delete DAT_011c7a54;', '    ::delete DAT_011c7a54;')
