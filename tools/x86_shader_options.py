"""Bind renderer setup to the compiled Win32 shadow, refraction and format paths."""
from x86_doors import edit


OPTIONS = '''unsigned char DAT_011f9194[15];
unsigned char DAT_011f9180, DAT_011f9181;
unsigned int DAT_011f9168, DAT_011f916c;
bool DAT_011c6fb9;
'''


def shader_options(text, path):
    if path == 'src/bsshader/bsshadermanager.cpp':
        text = edit(text, 'extern unsigned int DAT_011f916c;\n', '', 2)
        text = edit(text, 'extern unsigned int DAT_011f9168;\n', '')
        text = OPTIONS + text
    elif path == 'src/fallout_shared/renderer.cpp':
        for decl in ('extern char DAT_011f9194[15]', 'extern unsigned char DAT_011f9181',
                     'extern bool DAT_011c6fb9', 'void __cdecl BSShaderManager_SetMaxShadowMaps(int)',
                     'int __cdecl BSMAX_00647b70(int, int)',
                     'void __cdecl BSShaderManager_EnableUseRefractionShader(int)',
                     'bool __cdecl BSShaderManager_GetUseRefractionShader()',
                     'int __cdecl ShaderBuffer_GetCurrentBufferType()'):
            text = edit(text, decl + ';\n', '')
    elif path == 'src/bsshader/bstexturemanager_o2_variant.cpp':
        # Keep the original switch, including 0x32 falling through to 0x22.
        for index in range(15):
            slot = f'DAT_{0x011f9194 + index:08x}'
            text = edit(text, f'extern bool {slot};\n', '')
            text = edit(text, f'if ({slot})', f'if (DAT_011f9194[{index}])')
    elif path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = edit(text, 'bool __cdecl BSShaderManager_GetUseRefractionShader();\n', '')
        text = edit(text, 'extern unsigned char DAT_011f9181;\n', '')
    elif path == 'src/staging/blk_004c0000_od.cpp':
        text = edit(text, 'extern unsigned char DAT_011f9180;\n', '')
        text = edit(text, 'extern int DAT_011f916c;\n', '')
    elif path == 'src/staging/blk_00b40000_o2.cpp':
        text = edit(text, 'extern int DAT_011f9168;\n', '', 2)
        text = edit(text, 'extern bool DAT_011f9180;\n', '')
        text = edit(text, 'extern bool DAT_011f9181;\n', '')
    elif path != 'src/staging/blk_00b60000_o2.cpp':
        return text
    return '#include "fnv_win32_shader_options.h"\n' + text
