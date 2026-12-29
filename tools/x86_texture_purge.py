"""Bind the Win32 texture purge calls and the memory manager's saved limit."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_texture_purge.h"\n'
FRAME = 'src/fallout/misc/main.cpp'
BEGIN = 'src/fallout_shared/tesobjectcell.cpp'
END = 'src/fallout/misc/memorylevelmanager.cpp'
LIMIT = 'src/staging/blk_00860000_od.cpp'
MAPS = 'src/gamebryo2.2/corelibs/nimain/bstexturepalette.cpp'
TILE = 'src/bsmenu/tile_ob1_variant.cpp'
WORLD = 'src/fallout_shared/tes.cpp'
RENDERER = 'src/fallout_shared/renderer.cpp'
LOCK = 'src/staging/blk_00440000_od.cpp'


def texture_purge(text, path):
    if path == RENDERER:
        # PC 452540 tests a byte in the zero-filled tail of .data.
        text = edit(text, 'bool Renderer::CanRender()', '''bool DAT_011c70e9;
namespace fnv_005d4a40 { char Cmd_Default_Execute(); }
bool Renderer::CanRender()''')
        return edit(text, '!DAT_011c70e9 || Cmd_Default_Execute()',
                    '!DAT_011c70e9 || fnv_005d4a40::Cmd_Default_Execute() != 0')
    if path == LOCK:
        text = block(text, 'struct FUN_004524f0_Class\n', 'extern RecursiveSpinLock g_spinLock;', '''\
static_assert(offsetof(TES, bAllowUnusedPurge) == 0xb5);
// @fnv 0x004524f0
bool TES::GetAllowUnusedPurge()
{
    return bAllowUnusedPurge;
}

''')
        return edit(text, '((BSSpinLockUnlock_blk_00440000_od*)&g_spinLock)->Unlock();',
                    'g_spinLock.Unlock();')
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
    if path == WORLD:
        text = block(text, 'namespace fnv_00452490 {\nstruct GridCellData;', '// @fnv 0x00452490',
                     '#include "renderer_decls.h"\nvoid LockSpinLock();\nvoid BSTexturePalette_Unlock();\n\n')
        text = edit(text, '} // namespace fnv_00452490\n', '')
        text = edit(text, 'namespace fnv_00452490 {\n\n}  // namespace fnv_00452490\n', '')
        text = edit(text, '    using namespace fnv_00452490;\n', '')
        text = edit(text, 'reinterpret_cast<TESActivityQuery*>(this)->GetByteB5()', 'GetAllowUnusedPurge()')
    # 86EADA, A04488 and 4524CB all call A61CD0.
    if path != WORLD:
        text = edit(text, 'void __cdecl BSTexturePalette_PurgeUnusedTextures();\n', '')
    return HEADER + edit(text, '        BSTexturePalette_PurgeUnusedTextures();',
                         '        ::BSTexturePalette_PurgeUnusedTextures();')
