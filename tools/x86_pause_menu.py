"""Reconcile the 22 Win32 callers of the 004A4040 pause-menu query."""
from x86_doors import block, edit

DIRECT = {
    'src/fallout/ai/combat/vats.cpp': 1,
    'src/fallout/interface/interface.cpp': 1,
    'src/fallout/interface/interfacemanager.cpp': 1,
    'src/fallout/interface/menus/messagemenu.cpp': 1,
    'src/fallout/interface/menus/startmenu.cpp': 4,
    'src/fallout/misc/main.cpp': 1,
    'src/fallout_shared/tessaveloadgame.cpp': 1,
}
DECLS = {
    'src/fallout/interface/menumanager_rtti2_variant.cpp': 'bool IsStartMenuFlag1Set();',
    'src/fallout/interface/menus/levelupmenu.cpp': 'bool __cdecl IsStartMenuFlag1Set(void);',
    'src/staging/blk_004a0000_o2_od_oy_noo2_variant.cpp': 'bool __cdecl IsStartMenuFlag1Set();',
    'src/staging/blk_00920000_od.cpp': 'bool IsStartMenuFlag1Set();',
}


def pause_menu(text, path):
    if path == 'src/fallout/ai/playercharacter.cpp':
        text = block(text, 'char IsStartMenuFlag1Set()\n{', 'extern int DAT_011dfc98;', '''
static_assert(offsetof(StartMenu, uiFlags) == 0x1a8 && StartMenu::FLAG_1 == 1);
bool __cdecl IsStartMenuFlag1Set()
{
    return DAT_011daac0 && DAT_011daac0->IsFlagSet(StartMenu::FLAG_1);
}

''')
    elif path in DECLS:
        text = edit(text, DECLS[path] + '\n', '')
    elif path in DIRECT:
        text = edit(text, 'PlayerCharacter::UpdatePlayerStatus()', '::IsStartMenuFlag1Set()', DIRECT[path])
        if path == 'src/fallout/interface/interfacemanager.cpp':
            text = edit(text, '    static bool UpdatePlayerStatus();\n', '')
            text = edit(text, 'PCS::UpdatePlayerStatus()', '::IsStartMenuFlag1Set()', 3)
            text = edit(text, '    static bool IsStartMenuFlag1Set();\n', '')
            # 00712760 calls slot 1c, then 00712762 calls the static query.
            text = edit(text, 'm_pkController && m_pkController->GetMode()->IsStartMenuFlag1Set()',
                        'm_pkController && (m_pkController->GetMode(), ::IsStartMenuFlag1Set())')
            text = edit(text, 'bool IsStartMenuFlag1Set();\n', '')
        elif path == 'src/fallout/misc/main.cpp':
            text = edit(text, 'bool __cdecl IsStartMenuFlag1Set();\n', '')
            text = edit(text, 'bool IsStartMenuFlag1Set();\n', '')
        elif path == 'src/fallout/interface/menus/startmenu.cpp':
            # 007D110B tests the current menu, not the separate in-game byte.
            text = edit(text, 'if (StartMenu::IsInGame() && !DAT_011daac0->IsFlagSet(',
                        'if (::IsStartMenuFlag1Set() && !DAT_011daac0->IsFlagSet(')
    else:
        return text
    return '#include "fnv_win32_pause_menu.h"\n' + text
