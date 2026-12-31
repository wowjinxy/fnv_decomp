"""Win32: Main INI switches and the separate image-space sunbeam latch."""
from x86_doors import block, edit
from x86_sky_roots import MAIN

MANAGER = 'src/bsshader/imagespacemanager.cpp'
EFFECT = 'src/staging/blk_00c00000_o2.cpp'
SKY = 'src/fallout_shared/sky/sky.cpp'


def sky_settings(text, path):
    if path == SKY:
        # The shared sky audio path already declares the global Setting.
        return edit(text, 'namespace fnv_0063a630 {\n\nextern Setting g_011ccb8c;\n',
                    'namespace fnv_0063a630 {\n\n')
    if path == MANAGER:
        return edit(text, '// @fnv 0x00b8b200', 'bool DAT_012023f0 = false;\n\n// @fnv 0x00b8b200')
    if path == EFFECT:
        text = edit(text, 'extern unsigned char g_unk012023f0;', 'extern bool DAT_012023f0;')
        return edit(text, 'return g_unk012023f0;', 'return DAT_012023f0;')
    if path != MAIN:
        return text
    text = edit(text, 'namespace fnv_00877730 {\nstruct GlobalObject_0045cf30;',
                'void __stdcall ImageSpaceManager_SetUseSunbeams(bool);\n\nnamespace fnv_00877730 {')
    text = edit(text, 'extern GlobalObject_0045cf30 g_011deadc;\n', '')
    text = edit(text, 'extern Setting DAT_011deadc;\n', '')
    text = edit(text, '*DAT_011deadc.FUN_00408d60()', '*::g_011deadc.Bool()')
    text = block(text, 'struct ISM2\n', 'LightShell* FUN_00450b80(', '')
    text = edit(text, 'ImageSpaceManager* BSShaderManager_GetImageSpaceManager();\n', '')
    # 00877800 reads the option before obtaining the manager. The stdcall
    # setter does not use ECX. 0087781A samples the option again for stencil.
    return block(text, '    ((ISM2*)BSShaderManager_GetImageSpaceManager())->',
                 '        auto* obj = new ::NiStencilProperty;', '''    const bool useSunbeams = *::g_011deadc.Bool();
    ::ImageSpaceManager::BSShaderManager_GetImageSpaceManager();
    ::ImageSpaceManager_SetUseSunbeams(useSunbeams);
    if (*::g_011deadc.Bool())
    {
''')
