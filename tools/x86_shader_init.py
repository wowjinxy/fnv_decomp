"""PC 0086BF70: shader manager startup reads Main INI settings, not process flags."""
from x86_doors import block, edit


def shader_init(text, path):
    if path == 'src/generated/global_object_initializers.cpp':
        # The native catalog now constructs each Setting once in BSMain.
        for key, arg in (('011ded68', '0'), ('011deea8', '1'),
                         ('011dec18', 'g_011dec18_arg1'), ('011deb70', 'g_011deb70_arg1')):
            ctor = '0045cf30' if arg in ('0', '1') else '0044f440'
            text = edit(text, f'GlobalObject_{ctor} g_{key}(g_{key}_arg0, {arg});\n', '')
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
    return text
