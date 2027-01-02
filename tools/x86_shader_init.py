"""PC 0086BF70: shader manager startup reads Main INI settings, not process flags."""
from x86_doors import block, edit

CLOCK = '#include "fnv_win32_shader_clock.h"\n'


def shader_clock(text, path):
    if path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'void __cdecl BSShaderManager_CalculateTime();\n'
                    'void __cdecl BSShaderManager_SetTimerFunc(void(__cdecl*)());\n', '')
        text = edit(text, 'extern float(__cdecl* DAT_011f91f0)(int);\nextern float DAT_011f940c[4];',
                    'float DAT_011f940c[4];')
    elif path == 'src/staging/blk_00b40000_o2.cpp':
        text = edit(text, 'extern int DAT_011f91f0;\n', '')
        text = edit(text, 'DAT_011f91f0 = 0;', 'DAT_011f91f0 = nullptr;')
    elif path == 'src/staging/blk_00860000_od.cpp':
        text = edit(text, 'extern float(__cdecl* DAT_011f91f0)(int);', 'ShaderClock DAT_011f91f0;')
        text = edit(text, 'void BSShaderManager_SetTimerFunc(float(__cdecl* fn)(int))',
                    'void BSShaderManager_SetTimerFunc(ShaderClock fn)')
        text = block(text, 'struct FUN_0086a480_holder\n', 'bool Interface_IsInMenuMode();', '''
#include "GameTimerRecordGlobals.h"
#include <cstddef>
static_assert(offsetof(GameTimerRecord, fDelta) == 0x0C);
static_assert(offsetof(GameTimerRecord, iLastTime) == 0x14);

''')
        text = block(text, 'float BSShaderManager_CalculateTime(int aiMode)',
                     'int DAT_011f638c = 0;', '''float BSShaderManager_CalculateTime(int aiMode)
{
    switch (aiMode)
    {
    case 0:
        // 01012638 is a double. The game rounds only after both multiplies.
        return static_cast<float>(::FnvTime::Hour() * 60.0 * 60.0);
    case 1:
        return Interface_IsInMenuMode() ? 0.0f : ::g_timeGlobal.fDelta;
    case 2:
        // 00825C00 reads an unsigned tick count. Zero extend before scaling.
        return Interface_IsInMenuMode() ? 0.0f : static_cast<float>(::g_timeGlobal.GetTime() / 1000.0);
    case 3:
        return ::g_timeGlobal.fDelta;
    default:
        return 0.0f;
    }
}

''')
    elif path == 'src/fallout/interface/interface.cpp':
        text = block(text, '// pdb: class Modifier, size 0x8 (here 0x1), 2 members\nclass Modifier\n',
                     '// @fnv 0x00702360', '''// 009373F0 reads the first byte; 007023A0 tests the mode, not debug text.
static_assert(offsetof(InterfaceManager, bStateFlag0) == 0);
static_assert(offsetof(InterfaceManager, uiCurrentMode) == 0x0C);
''')
        return '#include <cstddef>\n' + block(text, 'bool Interface_IsInMenuMode()\n{',
                                               '// @fnv 0x007023a0', '''bool Interface_IsInMenuMode()
{
    if (InterfaceManager_GetSingleton() && InterfaceManager_GetSingleton()->bStateFlag0)
        return InterfaceManager_GetSingleton()->IsInMenuMode();
    return false;
}

''')
    else:
        return text
    return CLOCK + text


def shader_state(text, path):
    manager = 'src/bsshader/bsshadermanager.cpp'
    if path == 'src/bsshader/bsshader.cpp':
        text = edit(text, 'extern char DAT_011f9200[260];\n', '')
        text = edit(text, 'extern char DAT_011f9308[260];\n', '')
        text = edit(text, 'extern const unsigned char DAT_010bc860[];',
                    r'const char DAT_010bc860[] = "cache:\\";')
        text = edit(text, '(const char*)DAT_010bc860', 'DAT_010bc860', 2)
    elif path == 'src/bsshader/bsshaderlightingproperty.cpp':
        text = edit(text, 'extern bool DAT_011f91de;\n', '')
    elif path in (manager, 'src/bsshader/bsshadermanager_od_variant.cpp',
                  'src/staging/blk_00b80000_o2.cpp', 'src/staging/blk_00b40000_o2.cpp',
                  'src/fallout/misc/main.cpp'):
        # Only the 011F91EC callback; don't change the adjacent file or timer callbacks.
        decl, = [line for line in text.splitlines() if line.startswith('extern ') and
                 'BSShaderManager_pObjectTypeCallback' in line and '0x011f91ec' in line]
        text = edit(text, decl + '\n', '')
        if path == manager:
            text = '''char DAT_011f9200[260];
char DAT_011f9308[260];
bool DAT_011f91de;
unsigned char DAT_011f91dd;
ShaderObjectTypeCallback BSShaderManager_pObjectTypeCallback;
''' + text
        elif path == 'src/fallout/misc/main.cpp':
            for field in ('char DAT_011f9308[]', 'bool DAT_011f91de', 'unsigned char DAT_011f91dd'):
                text = edit(text, 'extern ' + field + ';\n', '')
        elif path == 'src/staging/blk_00b40000_o2.cpp':
            for key in ('011f9308', '011f9200', '011f91de', '011f91dd'):
                text = edit(text, f'extern bool DAT_{key};\n', '')
            for key in ('011f9308', '011f9200'):
                text = edit(text, f'DAT_{key} = false;', f"DAT_{key}[0] = '\\0';")
            text = edit(text, 'BSShaderManager_pObjectTypeCallback = 0;',
                        'BSShaderManager_pObjectTypeCallback = nullptr;')
    else:
        return text
    return '#include "fnv_win32_shader_state.h"\n' + text


def shader_init(text, path):
    text = shader_state(text, path)
    text = shader_clock(text, path)
    if path == 'src/generated/global_object_initializers.cpp':
        # The native catalog now constructs each Setting once in BSMain.
        for key, arg in (('011ded68', '0'), ('011deea8', '1'),
                         ('011dedc8', 'g_011dedc8_arg1'),
                         ('011dec18', 'g_011dec18_arg1'), ('011deb70', 'g_011deb70_arg1')):
            ctor = '0045cf30' if arg in ('0', '1') else '0044f440'
            text = edit(text, f'GlobalObject_{ctor} g_{key}(g_{key}_arg0, {arg});\n', '')
    elif path == 'src/bsshader/shadowlightshader.cpp':
        # B7921F reads the value written at 86DC80. The image's initial
        # 128.0 is not the setting's registration default of 230.0.
        text = edit(text, 'extern const float DAT_011ad808;', '')
        text = edit(text, 'pprop->value80, DAT_011ad808,', 'pprop->value80, ::FnvStartup::lodLandDropAmount,')
        return '#include "fnv_win32_lod_land.h"\nfloat FnvStartup::lodLandDropAmount = 128.0f;\n' + text
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        # 005C5A50/60 read and write the same Win32 callback slot.
        text = edit(text, 'extern int DAT_011f91f4;\n', '', 2)
        text = edit(text, '// @fnv 0x005c5a50', 'int DAT_011f91f4;\n\n// @fnv 0x005c5a50')
    elif path == 'src/staging/blk_00860000_od.cpp':
        text = edit(text, 'extern bool DAT_011f94a7;', 'bool DAT_011f94a7;')
    elif path == 'src/fallout/misc/main.cpp':
        text = block(text, '// Interface\'s debug print as this unit spells its argument',
                     'void __cdecl BSShaderManager_SetShaderErrorCallback(int);', '')
        text = block(text, 'void __cdecl BSShaderManager_SetUseHardDriveCache(unsigned char);',
                     '// @fnv 0x0086bf70', '''void __cdecl BSShaderManager_SetUseHardDriveCache(bool);

unsigned char DAT_011f9443;
float DAT_011f9480;
float DAT_011f9484;

''')
        text = edit(text, 'InterfaceDebug::PrintDebugMessage((BGSLoadGameBuffer*)"Initializing Shader System...");',
                    'ProgramFlow("Initializing Shader System...");')
        for key in ('011ded68', '011deea8'):
            text = edit(text, f'reinterpret_cast<ProcessLists*>(&g_{key})->GetLifeStateControlFlag()',
                        f'::g_{key}.Bool()')
        for key in ('011dec18', '011deb70'):
            text = edit(text, f'g_{key}.FUN_00450410()', f'*::g_{key}.Float()')
        text = edit(text, 'extern float DAT_011ad808;\n', '')
        text = edit(text, 'extern Setting DAT_011dedc8;\n', '')
        text = edit(text, 'DAT_011ad808 = *DAT_011dedc8.Setting_Float_00403e20();',
                    '::FnvStartup::lodLandDropAmount = *::g_011dedc8.Float();')
        return '#include "fnv_win32_lod_land.h"\n' + text
    return text
