"""Win32 HDR output, transparency multisampling and blur are three distinct slots."""
from x86_doors import edit

SHADER = 'src/bsshader/'
SHARED = 'src/fallout_shared/'
STAGING = 'src/staging/'

# The byte at 011F941E is the active HDR state, not bDoHighDynamicRange.
# 004DB0DE sets it; 00B4F7CB/E8 can clear it later during shader selection.
ALIASES = {
    SHADER + 'bsshaderlightingproperty.cpp': ('bool _DAT_011F941E', 1),
    SHADER + 'bsshadernolighting.cpp': ('bool DAT_011F941E', 1),
    SHADER + 'skyshader.cpp': ('bool DAT_011F941E', 1),
    SHADER + 'speedtreefrondshader.cpp': ('bool _DAT_011F941E', 1),
    SHARED + 'sky/atmosphere.cpp': ('unsigned char g_bNoSky_011f941e', 1),
    SHARED + 'sky/sky.cpp': ('bool DAT_011F941E', 1),
    SHARED + 'tesscriptfunctions.cpp': ('unsigned char _DAT_011F941E', 1),
    STAGING + 'blk_00860000_od.cpp': ('unsigned char g_011f941e', 1),
}

BYTE_VIEWS = {
    SHADER + 'bsshaderlightingproperty.cpp', SHADER + 'lighting30shader.cpp',
    SHARED + 'sky/atmosphere.cpp', SHARED + 'sky/sky.cpp',
    SHARED + 'screensplatter.cpp', 'src/fallout/misc/main.cpp',
}


def output_flags(text, path):
    if path in ALIASES:
        declaration, count = ALIASES[path]
        text = edit(text, f'extern {declaration};\n', '')
        text = edit(text, declaration.split()[-1], 'DAT_011f941e', count)
    if path in BYTE_VIEWS:
        text = edit(text, 'extern unsigned char DAT_011f941e;\n', '')
    if path == SHADER + 'bsshadermanager.cpp':
        text = edit(text, 'extern unsigned char DAT_011f941e;\n', '')
        text = 'bool DAT_011f941e, DAT_011f9421;\nchar DAT_011f9422;\n' + text
    elif path == SHARED + 'renderer.cpp':
        for key in ('1e', '21', '22'):
            text = edit(text, f'extern unsigned char DAT_011f94{key};\n', '')
    elif path in (SHADER + 'bsshaderlightingproperty.cpp', SHADER + 'lighting30shader.cpp',
                  SHARED + 'sky/sky.cpp'):
        text = edit(text, 'extern bool DAT_011f941e;\n', '')
    elif path == SHADER + 'speedtreeleafshader.cpp':
        text = edit(text, 'if (DAT_011F941E)', 'if (DAT_011f941e)')
    elif path == SHADER + 'tallgrassgroup.cpp':
        text = edit(text, 'extern char DAT_011f941e;\n', '')
    elif path == STAGING + 'blk_00b60000_o2.cpp':
        text = edit(text, 'extern bool DAT_011f941e;\n', '', 4)
        text = edit(text, 'extern unsigned char DAT_011f9ef0, DAT_011f9427, DAT_011f941e;',
                    'extern unsigned char DAT_011f9ef0, DAT_011f9427;')
    elif path == STAGING + 'blk_00ba0000_o2.cpp':
        text = edit(text, 'extern char DAT_011F941E;\n', '', 2)
        text = edit(text, 'DAT_011F941E', 'DAT_011f941e', 3)
        text = edit(text, 'extern bool DAT_011f948b, DAT_011f9421;', 'extern bool DAT_011f948b;')
    elif path == STAGING + 'blk_00bc0000_o2.cpp':
        text = edit(text, 'extern unsigned char DAT_011f9422;\n', '')
        text = edit(text, 'extern char DAT_011f9422, DAT_011ad80d;', 'extern char DAT_011ad80d;')
    elif path == STAGING + 'blk_00c00000_o2.cpp':
        text = edit(text, 'extern "C" unsigned char _DAT_011F941E;\n', '')
        text = edit(text, 'extern unsigned char DAT_011F941E;\n', '')
        text = edit(text, '_DAT_011F941E', 'DAT_011f941e', 3)
        text = edit(text, 'DAT_011F941E', 'DAT_011f941e')
    elif path not in ALIASES and path not in BYTE_VIEWS:
        return text
    return '#include "fnv_win32_output_flags.h"\n' + text
