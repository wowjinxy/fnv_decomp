"""Win32 world water: settings are shared, the runtime flags are separate."""
from x86_doors import edit
from x86_media_access import GLOBALS, GLOBAL_HEADER
from x86_water_root import OWNER, WATER

SCRIPT = 'src/fallout_shared/tesscriptfunctions.cpp'
SWITCHES = {'011c7bbc': 5, '011c7b6c': 5, '011c7c60': 2}
LIMITS = {'011c7bec': 2, '011c7afc': 4}


def water_settings(text, path):
    if path in (GLOBALS, GLOBAL_HEADER):
        for key in (*SWITCHES, *LIMITS):
            kind = '0045cfe0' if key in LIMITS else '004de2f0'
            if path == GLOBALS:
                if key != '011c7b6c':  # already in the cross-platform catalog
                    text = edit(text, f'GlobalObject_{kind} g_{key}(g_{key}_arg0, {LIMITS.get(key, 1)});\n', '')
            else:
                text = edit(text, f'extern GlobalObject_{kind} g_{key};\n', '')
                text = edit(text, f'extern const char g_{key}_arg0[];\n', '')
        return text
    if path not in (OWNER, WATER, SCRIPT):
        return text
    text = ('#include "Setting.h"\n' +
            ''.join(f'extern Setting g_{key};\n' for key in (*SWITCHES, *LIMITS)) + text)
    if path == OWNER:
        text = edit(text, 'extern Setting DAT_011c7bbc;\n', '')
        text = edit(text, 'extern bool DAT_011ff100;', 'bool DAT_011ff100;')
        text = edit(text, 'extern bool DAT_011ad86e;', 'unsigned char DAT_011ad86e;')
        text = edit(text, 'DAT_011c7bbc.FUN_00408d60()', '::g_011c7bbc.Bool()')
        for key in LIMITS:
            text = edit(text, f'extern Value4e1 DAT_{key};\n', '')
            text = edit(text, f'DAT_{key}.Setting_Int()', f'*::g_{key}.Int()')
        for key in ('011c7a44', '011c7a40'):
            text = edit(text, f'extern int DAT_{key};', f'int DAT_{key};')
        return text
    if path == SCRIPT:
        for key in SWITCHES:
            text = edit(text, f'extern SettingObj DAT_{key};\n', '')
            text = edit(text, f'DAT_{key}.FUN_00408d60()', f'::g_{key}.Bool()')
            for flag in (0, 1):
                text = edit(text, f'DAT_{key}.Setting_SetValueB({flag});',
                            f'*::g_{key}.Bool() = {str(bool(flag)).lower()};')
        return text
    text = edit(text, 'extern Setting g_011c7b6c, g_011c7c60, g_011c7bbc;\n', '')
    for key, count in SWITCHES.items():
        text = edit(text, f'extern WSetting DAT_{key};\n', '')
        text = edit(text, f'DAT_{key}.Get()', f'::g_{key}.Bool()', count)
        text = edit(text, f'*g_{key}.Bool()', f'*::g_{key}.Bool()')
    text = edit(text, 'extern unsigned char DAT_011ad86e;\n', '')
    text = edit(text, 'extern unsigned char DAT_01189624, DAT_011ad86e;', 'extern unsigned char DAT_01189624;')
    return 'extern unsigned char DAT_011ad86e;\n' + text
