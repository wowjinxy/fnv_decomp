"""Win32: menu instance owners and XML factory users in the two chargen paths."""
from x86_book_arrays import BOOK, TESTER
from x86_curve_owners import definition
from x86_doors import block, edit

VIGOR_FACTORY = 'src/staging/blk_00780000_od.cpp'
BOOK_FACTORY = 'src/staging/blk_007c0000_od.cpp'

FACTORY = '''#include "InterfaceManager.h"
#include "FnvWarning.h"
InterfaceManager* InterfaceManager_GetSingleton();
namespace fnv_007037e0 { void Interface_EmergencyCloseAllMenusAndBreakStuff(); }
void HUDMainMenu_SetAutoDisplayObjectives(bool);
static_assert(offsetof(InterfaceManager, pMenuRoot) == 0x9c);
'''


def book_instances(text, path):
    if path == 'include/SPECIALBookMenu.h':
        return edit(text, '    void InitBook();', '    void InitBook();\n    void* InitCamera();')
    if path not in (TESTER, BOOK, VIGOR_FACTORY, BOOK_FACTORY):
        return text
    text = '#include "fnv_win32_book_menus.h"\n' + text
    if path == TESTER:
        text = edit(text, 'extern LoveTesterMenu* DAT_011da2c8;\n', '', 4)
        text = edit(text, 'extern int* DAT_011daa38;\n', '')
        text = edit(text, 'extern SPECIALBookMenu* DAT_011daa38;\n', '')
        text = edit(text, 'int LoveTesterMenu_GetClassStatic();\n', '')
        text = edit(text, 'extern LoveTesterMenu* scene170;\n', '')
        return edit(text, 'scene170->root', 'DAT_011da2c8->root')
    if path == BOOK:
        # BkDisplay and BkButton are complete only here. The PC re-reads the
        # page at each iteration and again between the two callbacks.
        text += '''
// @fnv 0x007cacd0
void SPECIALBookMenu::RefreshPage()
{
    if (pageIndex >= 9)
        return;
    for (unsigned i = 0; i < m_groups[pageIndex].displays.Size(); ++i)
        m_groups[pageIndex].displays.At(i)->m_cb(m_groups[pageIndex].displays.At(i));
    for (unsigned i = 0; i < m_groups[pageIndex].buttons.Size(); ++i)
        m_groups[pageIndex].buttons.At(i)->m_cb4(m_groups[pageIndex].buttons.At(i));
}
'''
        text = edit(text, 'extern SPECIALBookMenu* DAT_011daa38;\n', '')
        text = edit(text, 'int __cdecl SPECIALBookMenu_GetClassStatic();\n', '')
        text = edit(text, 'extern SPECIALBookMenu* g_sceneHolder_7c9dc0;\n', '')
        return edit(text, 'g_sceneHolder_7c9dc0->pRoot', 'DAT_011daa38->pRoot')
    if path == VIGOR_FACTORY:
        text = block(text, 'struct IMStub\n', 'struct NodePtr\n', FACTORY)
        text = block(text, 'IMStub* GetInterfaceManager();', 'extern NodePtr g_011da2f4;',
                     'LoveTesterMenu* DAT_011da2c8 = nullptr;\n')
        text = edit(text, 'GetInterfaceManager()->GetMenuRoot()', 'InterfaceManager_GetSingleton()->pMenuRoot')
        text = edit(text, 'GetLoveTesterMenuID()', 'LoveTesterMenu_GetClassStatic()')
        text = edit(text, 'CloseLoveTester();', 'fnv_007037e0::Interface_EmergencyCloseAllMenusAndBreakStuff();')
        return edit(text, 'SetLoveTesterEnabled(true);', 'HUDMainMenu_SetAutoDisplayObjectives(true);')
    return special(text)


def special(text):
    text = edit(text, '#include "../../include/BookMenu.h"',
                '#include "../../include/BookMenu.h"\n#include "SPECIALBookMenu.h"')
    text = edit(text, 'extern int* DAT_011daa38;\n', '', 4)
    text = edit(text, 'DAT_011daa38[22]', 'DAT_011daa38->limit')
    # Preserve the local points helper; a class pointer also finds a global
    # void* overload via ADL, unlike the previous int* declaration.
    text = edit(text, '->timestamp - SPECIALBookMenu_GetTotalPointsUsed(DAT_011daa38)',
                '->timestamp - fnv_007ca5f0::SPECIALBookMenu_GetTotalPointsUsed(DAT_011daa38)')
    text = edit(text, '((BookMenu*)DAT_011daa38)->TurnPage(', 'DAT_011daa38->TurnPage(', 2)
    text = edit(text, '((BookMenu*)DAT_011daa38)->SPECIALBookMenu_RefreshPage();',
                'DAT_011daa38->RefreshPage();', 3)
    old = definition(text, 'void BookMenu::SPECIALBookMenu_RefreshPage()')
    text = block(text, 'struct Callback\n', old, '')
    text = edit(text, old, '')
    text = edit(text, 'void* BookMenu::SPECIALBookMenu_InitCamera()', 'void* SPECIALBookMenu::InitCamera()')
    text = block(text, 'struct BookInterface\n', 'struct BookNodePointer\n', FACTORY + '''
SPECIALBookMenu* DAT_011daa38 = nullptr;
static_assert(offsetof(SPECIALBookMenu, limit) == 0x58 && offsetof(SPECIALBookMenu, pageIndex) == 0x48);
static_assert(offsetof(SPECIALBookMenu, pTiles) == 0x28 && offsetof(SPECIALBookMenu, unk44) == 0x44);

// 00791750 checks the eight words at +28..+44 on either menu class.
static bool HasBookTiles(const SPECIALBookMenu* book, int* missing)
{
    for (*missing = 0; *missing < 8; ++*missing) {
        unsigned tile;
        memcpy(&tile, reinterpret_cast<const unsigned char*>(book) + 0x28 + *missing * 4, sizeof(tile));
        if (!tile) return false;
    }
    return true;
}
''')
    text = edit(text, 'InterfaceManager_GetSingleton()->CombatController_GetCombatState()->Tile_ReadFile(',
                'InterfaceManager_GetSingleton()->pMenuRoot->ReadFile(')
    text = edit(text, 'BookMenu* tile = static_cast<BookMenu*>(menu->Tile_GetMenu());',
                'Menu* tile = menu->GetMenu();')
    text = edit(text, 'DAT_011daa38 = reinterpret_cast<int*>(tile);',
                'DAT_011daa38 = static_cast<SPECIALBookMenu*>(tile);')
    text = edit(text, 'reinterpret_cast<BookMenu*>(DAT_011daa38)->HasAllFlagsSet(&index)',
                'HasBookTiles(DAT_011daa38, &index)')
    text = edit(text, 'Warning_005b5e40(', 'FNV_Warning(')
    text = edit(text, '    Interface_EmergencyCloseAllMenusAndBreakStuff();',
                '    fnv_007037e0::Interface_EmergencyCloseAllMenusAndBreakStuff();')
    text = block(text, '        // The SPECIAL book menu extends BookMenu', '        HUDMainMenu_SetAutoDisplayObjectives(true);',
                 '''        DAT_011daa38->limit = aiTotalPoints;
        DAT_011daa38->InitBook();
        DAT_011daa9c.FUN_0066b0d0(DAT_011daa38->InitCamera());
''')
    text = edit(text, 'tile->FUN_00a1dc20(false);', 'tile->SetMenuVisibility(false);')
    return edit(text, 'tile && tile->FUN_00726070()', 'tile && tile->GetTile()')
