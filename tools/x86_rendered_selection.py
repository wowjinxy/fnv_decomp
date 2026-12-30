"""PC frame and UI menu selection: separate active menu from ready Pip-Boy."""
from x86_doors import block, edit
from x86_frame_fov import FRAME, INTERFACE

UI = 'src/fallout/interface/interface.cpp'
SELECTOR = 'src/fallout/interface/interfacemanager.h'
HACK = 'src/fallout/interface/menus/hackingmenu.cpp'
SHARED = '#include "fnv_win32_rendered_menu.h"\n'


def rendered_selection(s, path):
    if path == FRAME:
        s = edit(s, 'void* __cdecl Interface_GetCurrentRenderedMenu();\nvoid* __cdecl Interface_GetPipboy();\n', '')
        s = edit(s, 'FORenderedMenu* __cdecl Interface_GetPipboy();\nFORenderedMenu* __cdecl Interface_GetCurrentRenderedMenu();\n', '')
        return SHARED + s
    if path == HACK:
        s = edit(s, 'FORenderedMenu* __fastcall FUN_00707af0(InterfaceManager* pkManager);\n', '')
        return edit(s, 'FUN_00707af0(g_pkD766AA0InterfaceManager)',
                    'g_pkD766AA0InterfaceManager->GetActiveRenderedMenu()', 3)
    if path == SELECTOR:
        s = edit(s, '// @fnv 0x00707af0', SHARED + '''#include <cstddef>
static_assert(offsetof(InterfaceManager, bStateFlag0) == 0);
static_assert(offsetof(InterfaceManager, pRenderedMenu) == 0x16c);
static_assert(offsetof(InterfaceManager, pPipboyManager) == 0x174);
// @fnv 0x00707af0''')
        return edit(s, 'return IsPipboyMenuActive() ?', 'return ::InterfaceManager_IsInPipboyMenu() ?')
    if path == INTERFACE:
        s = edit(s, 'bool __cdecl Interface_IsMenuIDVisible(int, unsigned int);\n', '')
        s = block(s, 'struct InterfaceManager_Access : InterfaceManager\n{\n    static bool __cdecl IsPipboyMenuActive();',
                  'static InterfaceLocalNiNode* (Tile::*const pTileFunc)', '')
        s = edit(s, '((bool(__cdecl*)())InterfaceManager_Access::IsPipboyMenuActive)()',
                 '::InterfaceManager_IsInPipboyMenu()')
        s = edit(s, '    void* GetActiveRenderedMenu();\n', '')
        return SHARED + edit(s, '((IMX*)this)->GetActiveRenderedMenu()',
                            'reinterpret_cast<::InterfaceManager*>(this)->GetActiveRenderedMenu()', 2)
    if path != UI:
        return s
    s = block(s, 'namespace fnv_00705990 {', '// @fnv 0x00705990', '')
    s = edit(s, 'int Interface_GetPipboy()\n{', 'FORenderedMenu* __cdecl Interface_GetPipboy()\n{')
    s = edit(s, 'return reinterpret_cast<int>(reinterpret_cast<InterfaceInterfaceView*>(InterfaceManager_GetSingleton())->GetPipboyManager());',
             'return InterfaceManager_GetSingleton()->pPipboyManager;')
    s = edit(s, '}  // namespace fnv_00705990\n', '')
    s = edit(s, 'FORenderedMenu* __cdecl Interface_GetPipboy();\n', '')
    s = edit(s, 'FORenderedMenu* __fastcall FUN_00707af0(InterfaceManager*);\n', '')
    s = edit(s, 'return FUN_00707af0(InterfaceManager_GetSingleton());',
             'return InterfaceManager_GetSingleton()->GetActiveRenderedMenu();')
    s = edit(s, 'bool __cdecl Interface_IsMenuIDVisible(InterfaceInterfaceView::enumMenus, unsigned int);\n', '')
    s = edit(s, 'Interface_IsMenuIDVisible(InterfaceInterfaceView::enumMenus aeMenuID,',
             'Interface_IsMenuIDVisible(int aeMenuID,')
    return SHARED + edit(s, '// @fnv 0x00702680', '''static_assert(offsetof(Menu, xFadeState) == 0x24);
// PC 0059BB30 reads the full state word, not just a visible flag.
unsigned int Menu::GetVisibilityState()
{
    return static_cast<unsigned int>(xFadeState);
}

// @fnv 0x00702680''')
