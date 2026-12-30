"""Exercise the PC rendered-menu selection with isolated visibility and tile inputs."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rendered_selection import UI, INTERFACE, SELECTOR

SETUP = r'''
#include <cassert>
#include "fnv_win32_rendered_menu.h"
struct FORenderedMenu {};
struct FOPipboyManager : FORenderedMenu {};
struct InterfaceManager {
    bool bStateFlag0;
    FORenderedMenu* pRenderedMenu;
    FOPipboyManager* pPipboyManager;
    bool TESTextureList_GetTextureCount();
    FORenderedMenu* GetActiveRenderedMenu();
};
static InterfaceManager* current;
InterfaceManager* InterfaceManager_GetSingleton() { return current; }
struct Interface { enum enumMenus : int {}; };
struct InterfaceInterfaceView {
    enum { eMainFour=1, eStatsMenu=1003, eInventoryMenu=1002, eRepairMenu=1035,
           eItemModMenu=1061, eMapMenu=1023 };
};
static bool open;
bool Interface_IsPipboyOpen() { return open; }
static int calls, mask;
struct Menu {
    unsigned xFadeState;
    unsigned int GetVisibilityState();
    static bool IsMenuVisible(Interface::enumMenus id) {
        const int ids[] = {1003,1002,1035,1061,1023};
        assert(calls < 5 && ids[calls] == id);
        return (mask & (1 << calls++)) != 0;
    }
};
struct Tile {
    Menu* menu;
    Menu* GetMenu(){return menu;}
};
static Tile* tile;
Tile* Tile_GetMenuByClass(int id) { assert(id == 1003); return tile; }
'''

CASES = r'''
int main() {
    FORenderedMenu other;
    FOPipboyManager pip;
    InterfaceManager ui{false, &other, &pip};
    assert(!Interface_GetPipboy() && !InterfaceManager_IsInPipboyMenu());
    current = &ui;
    assert(!Interface_GetPipboy() && Interface_GetCurrentRenderedMenu() == &other);
    ui.bStateFlag0 = true;
    assert(Interface_GetPipboy() == &pip && calls == 0);
    for (mask=0; mask<32; ++mask) {
        int expected = 1;
        while (expected<5 && !(mask & (1 << (expected-1)))) ++expected;
        calls = 0;
        assert(Interface_GetCurrentRenderedMenu() == (mask ? &pip : &other));
        assert(calls == expected);
        calls = 0;
        open = false;
        assert(!Interface_IsMenuIDVisible(1,0) && calls == 0);
        open = true;
        assert(Interface_IsMenuIDVisible(1,0) == !!mask && calls == expected);
    }
    calls = 0;
    mask = 1;
    ui.pPipboyManager = nullptr;
    assert(!Interface_GetCurrentRenderedMenu() && !Interface_GetPipboy());
    ui.pPipboyManager = &pip;
    ui.pRenderedMenu = nullptr;
    mask = calls = 0;
    assert(!Interface_GetCurrentRenderedMenu());
    Menu menu{0x80000001u};
    Tile t{&menu};
    tile = &t;
    calls = 0;
    mask = 1;
    assert(!Interface_IsMenuIDVisible(1003, 2) && calls == 0);
    assert(Interface_IsMenuIDVisible(1003, 0x80000000u) && calls == 1);
    t.menu = nullptr;
    calls = 0;
    assert(Interface_IsMenuIDVisible(1003, 2) && calls == 1);
}
'''


def run():
    ui, manager, selector = map(source, (UI, INTERFACE, SELECTOR))
    methods = [
        method(ui, 'bool InterfaceManager::TESTextureList_GetTextureCount()'),
        method(ui, 'unsigned int Menu::GetVisibilityState()'),
        method(ui, 'bool __cdecl Interface_IsMenuIDVisible(int aeMenuID,'),
        method(manager, 'bool __cdecl InterfaceManager_IsInPipboyMenu()\n{'),
        method(selector, 'FORenderedMenu* InterfaceManager::GetActiveRenderedMenu()'),
        method(ui, 'FORenderedMenu* Interface_GetCurrentRenderedMenu()\n{'),
        method(ui, 'FORenderedMenu* __cdecl Interface_GetPipboy()\n{'),
    ]
    check('rendered_selection', SETUP + '\n'.join(methods) + CASES)


if __name__ == '__main__':
    run()
