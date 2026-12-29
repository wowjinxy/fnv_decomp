"""Win32 renderer startup, menu sliders and shadow culling use the same fade pairs."""
from x86_doors import block, edit


def fade_menu(text):
    text = block(text, 'class UserOptionView_007d20f0', '// @fnv 0x007d20f0', '')
    text = block(text, 'class GammaOptionFields', '// @fnv 0x007d2250', '')
    text = block(text, 'class UserOptionView_007d23b0', '// @fnv 0x007d23b0', '')
    # 007D2250 uses light, not a second copy of 007D20F0's shadow addresses.
    first = text.index('// @fnv 0x007d2250')
    last = text.index('// @fnv 0x007d23b0', first)
    light = text[first:last]
    for shadow, target, count in (
        ('g_011c7294', 'g_011c72ac', 1), ('g_011c71b8', 'g_011c74ec', 1),
        ('g_011c7278', 'g_011c744c', 1), ('g_011c7400', 'g_011c76b4', 1),
        ('DAT_011c7568', 'g_011c7740', 2), ('DAT_011f944c', 'DAT_011f9444', 1),
        ('DAT_011f9450', 'DAT_011f9448', 1),
    ):
        light = edit(light, shadow, target, count)
    text = text[:first] + light + text[last:]
    for key in ('011c7568', '011c7598'):
        text = edit(text, 'DAT_' + key + '.Float()', 'g_' + key + '.Float()', 2)
    # Other start-menu options still have incompatible private setting views.
    # Limit the shared declarations here to the three verified controls.
    return '''#include "Setting.h"
extern Setting g_011c72ac, g_011c74ec, g_011c744c, g_011c7740, g_011c76b4;
extern Setting g_011c7294, g_011c71b8, g_011c7278, g_011c7568, g_011c7400;
extern Setting g_011c7440, g_011c71d0, g_011c7494, g_011c7598, g_011c7634;
''' + text


def lod_fade(text, path):
    if path == 'src/generated/global_object_initializers.cpp':
        for suffix in ('744c', '72ac', '74ec', '7278', '7294', '71b8', '7494', '7440', '71d0'):
            var = 'g_011c' + suffix
            text = edit(text, f'GlobalObject_0044f440 {var}({var}_arg0, {var}_arg1);\n', '')
        return text
    if path == 'src/fallout/interface/menus/startmenu.cpp':
        text = fade_menu(text)
    elif path == 'src/fallout_shared/renderer.cpp':
        for key in ('011c7740', '011c7568', '011c7598'):
            text = edit(text, f'extern Setting DAT_{key};\n', '')
            text = edit(text, f'DAT_{key}.Float()', f'::g_{key}.Float()', 2)
        for suffix in ('44', '48', '4c', '50', '6c', '70', '74', '78'):
            text = edit(text, f'extern float DAT_011f94{suffix};\n', '')
        text = edit(text, 'extern float DAT_011f9454, DAT_011f9458;\n', '')
    elif path == 'src/bsshader/bsshaderpplightingproperty.cpp':
        text = edit(text, 'extern float DAT_011f946c, DAT_011f9470;\n', '')
        # Keep the skinned path's regular LOD2 test at 00BB434C intact.
        text = edit(text, 'float DAT_011f9454, DAT_011f9458;',
                    'float DAT_011f946c, DAT_011f9470;\nfloat DAT_011f9474, DAT_011f9478;\n'
                    'float DAT_011f9444, DAT_011f9448;\nfloat DAT_011f944c, DAT_011f9450;\n'
                    'float DAT_011f9454, DAT_011f9458;')
    elif path == 'src/bsshader/shadowscenelight.cpp':
        text = edit(text, 'extern "C" float DAT_011f9444, DAT_011f9448, DAT_011f9410, DAT_011ad834;',
                    'extern "C" float DAT_011f9410, DAT_011ad834;')
        text = edit(text, 'extern "C" int DAT_011f944c, DAT_011f9450;\n', '')
        for suffix in ('44', '48'):
            text = edit(text, 'sb9e::DAT_011f94' + suffix, '::DAT_011f94' + suffix, 3)
        for suffix in ('4c', '50'):
            text = edit(text, f'reinterpret_cast<float&>(sb9e::DAT_011f94{suffix})',
                        '::DAT_011f94' + suffix, 3)
    else:
        return text
    return '#include "fnv_win32_lod_fade.h"\n' + text
