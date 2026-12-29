"""Bind the Win32 texture purge calls and the memory manager's saved limit."""
from x86_doors import edit

HEADER = '#include "fnv_win32_texture_purge.h"\n'
FRAME = 'src/fallout/misc/main.cpp'
BEGIN = 'src/fallout_shared/tesobjectcell.cpp'
END = 'src/fallout/misc/memorylevelmanager.cpp'
LIMIT = 'src/staging/blk_00860000_od.cpp'
MAPS = 'src/gamebryo2.2/corelibs/nimain/bstexturepalette.cpp'
TILE = 'src/bsmenu/tile_ob1_variant.cpp'
WORLD = 'src/fallout_shared/tes.cpp'


def texture_purge(text, path):
    if path == LIMIT:
        text = edit(text, 'extern int DAT_011a95fc;\n', '', 2)
        return HEADER + 'int DAT_011a95fc = 25; // PC .data; changed during memory frees\n' + text
    if path == MAPS:
        return HEADER + edit(text, 'extern int DAT_011a95fc;\n', '')
    if path in (BEGIN, END):
        text = edit(text, 'void __cdecl BSTexturePalette_SetMaxTexturesToPurge(int);\n', '')
        if path == BEGIN:
            text = edit(text, 'unsigned int __cdecl BSTexturePalette_GetMaxTexturesToPurge();\n', '')
            text = edit(text, '*(unsigned int*)(aFreeData + 8) = BSTexturePalette_GetMaxTexturesToPurge();',
                        '*(int*)(aFreeData + 8) = BSTexturePalette_GetMaxTexturesToPurge();')
        return HEADER + text
    if path not in (FRAME, TILE, WORLD):
        return text
    if path == FRAME:
        text = edit(text, 'bool __cdecl BSTexturePalette_IsPartiallyPurged();\n', '')
        text = edit(text, 'if (BSTexturePalette_IsPartiallyPurged())', 'if (::BSTexturePalette_IsPartiallyPurged())')
    # 86EADA, A04488 and 4524CB all call A61CD0.
    args = 'void' if path == WORLD else ''
    text = edit(text, f'void __cdecl BSTexturePalette_PurgeUnusedTextures({args});\n', '')
    return HEADER + edit(text, '        BSTexturePalette_PurgeUnusedTextures();',
                         '        ::BSTexturePalette_PurgeUnusedTextures();')
