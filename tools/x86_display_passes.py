"""PC 0086D590: keep Renderer display flags as byte reads of Main INI settings."""
from x86_doors import block, edit


GETTERS = (
    ('0086e540', '011c7154', 'Display_bDoAmbientPass_Get'),
    ('0086e560', '011c7544', 'Display_bDoDiffusePass_Get'),
    ('0086e580', '011c712c', 'Display_bDoSpecularPass_Get'),
    ('0086e5a0', '011c7180', 'Display_bDoTexturePass_Get'),
    ('0086e5c0', '011c7368', 'TESRenderer_GetDoActorShadows'),
    ('0086e5e0', '011c7380', 'TESRenderer_GetDoStaticAndArchShadows'),
    ('0086e600', '011c7550', 'TESRenderer_GetDoStaticMenuBackground'),
)


def read_byte(key):
    # 0086D776..7D9 compares AL to exactly one. Do not normalize through bool.
    return f'*reinterpret_cast<const unsigned char*>(::g_{key}.Bool())'


def display_passes(text, path):
    if path == 'src/generated/global_object_initializers.cpp':
        for key in ('011c75a4', *(row[1] for row in GETTERS)):
            default = 0 if key == '011c7380' else 1
            text = edit(text, f'GlobalObject_0045cf30 g_{key}(g_{key}_arg0, {default});\n', '')
    elif path == 'src/fallout/misc/main.cpp':
        for address, key, name in GETTERS:
            ns = f'namespace fnv_{address} {{\n'
            text = block(text, ns, f'// @fnv 0x{address}', ns)
            text = edit(text, f'*g_{key}.GetLifeStateControlFlag()', read_byte(key))
            old = 'unsigned char' if address == '0086e600' else 'bool'
            text = edit(text, f'extern {old} {name}();', f'using ::fnv_{address}::{name};')
        text = edit(text, 'extern unsigned char TESRenderer_GetDoCanopyShadowPass();',
                    'using ::TESRenderer_GetDoCanopyShadowPass;')
        text = 'unsigned char TESRenderer_GetDoCanopyShadowPass();\n' + text
    elif path == 'src/fallout_shared/gridcell.cpp':
        text = edit(text, '*g_011c75a4.FUN_00408d60()', read_byte('011c75a4'))
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        # 005BF840 -> 004DE2D0 -> 004DE2B0: write the byte at +4 of this same setting.
        text = block(text, 'struct G7d1 {', '// @fnv 0x005bf840', 'extern Setting g_011c75a4;\n\n')
        text = edit(text, 'g_011c75a4.Setting_SetValueB(abVal);', '*::g_011c75a4.Bool() = abVal;')
    return text
