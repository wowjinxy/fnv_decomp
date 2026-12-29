"""Win32 renderer and shader units share the PC GPU capability slots."""
from x86_doors import edit


SHADER = 'src/bsshader/'
STAGE = 'src/staging/'
# Explicit per-unit declarations, not a global type substitution.
DECLS = {
    SHADER + 'bsbatchrenderer.cpp': ('int 011f94b8', 'bool 011f94a6'),
    SHADER + 'bsshaderaccumulator.cpp': ('bool 011f94a6',),
    SHADER + 'bsshaderpplightingproperty.cpp': ('unsigned char 011f94a6',),
    SHADER + 'lighting30shader.cpp': ('unsigned char 011f94a4',),
    'src/fallout/misc/main.cpp': ('unsigned char 011f91a4',),
    'src/fallout_shared/renderer.cpp': ('unsigned char 011f94a4', 'unsigned char 011f94a6'),
    STAGE + 'blk_004c0000_od.cpp': ('int 011f94b8',),
    STAGE + 'blk_00b40000_o2.cpp': ('bool 011f94a4', 'bool 011f94a6', 'bool 011f91a4'),
    STAGE + 'blk_00b60000_o2.cpp': ('bool 011ad80e', 'unsigned int 011ad870',
                                   'unsigned char 011f94a6', 'bool 011f94a4'),
}


def gpu_caps(text, path):
    if path == 'src/generated/global_object_initializers_o2.cpp':
        for key in ('011f94d4', '011f94e0'):
            text = edit(text, f'GlobalObjectO2_0045cf30 g_{key}(g_{key}_arg0, 1);\n', '')
        return text
    if path == SHADER + 'bsshadermanager.cpp':
        text = edit(text, 'extern unsigned char DAT_011f94a4;', 'unsigned char DAT_011f94a4;')
        text = edit(text, 'extern unsigned char DAT_011f94a6;', 'unsigned char DAT_011f94a6;')
        text = edit(text, 'extern int DAT_011ad870;', 'unsigned int DAT_011ad870 = 0x72;')
        text = edit(text, 'extern int DAT_011f94b8;', 'int DAT_011f94b8;')
        text = edit(text, 'extern unsigned char DAT_011ad80e;', 'unsigned char DAT_011ad80e = 1;')
        text = edit(text, 'extern unsigned char DAT_011f91a4;', 'unsigned char DAT_011f91a4;')
        # Reads at 00B4F96F/978/98A use the value field (+4), not an independent global.
        for byte, key in (('011f94d8', '011f94d4'), ('011f94e4', '011f94e0')):
            text = edit(text, f'extern unsigned char DAT_{byte};', f'extern Setting g_{key};')
            text = edit(text, f'DAT_{byte}', f'::g_{key}.uValue.b')
    elif path in DECLS:
        for declaration in DECLS[path]:
            kind, key = declaration.rsplit(' ', 1)
            text = edit(text, f'extern {kind} DAT_{key};\n', '')
    elif path == SHADER + 'tallgrassshader.cpp':
        text = edit(text, 'extern bool DAT_011f948b, DAT_011f94a4,', 'extern bool DAT_011f948b,')
    elif path == STAGE + 'blk_00bc0000_o2.cpp':
        text = edit(text, 'extern bool DAT_011ad80e;\n', '', 3)
    else:
        return text
    return '#include "fnv_win32_gpu_caps.h"\n' + text
