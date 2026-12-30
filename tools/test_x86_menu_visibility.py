"""Exercise Win32 HideMenus through the native menu tile registry."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    interface = source('src/fallout/interface/interface.cpp')
    menu = source('src/bsmenu/menu.cpp')
    manager = source('src/fallout/interface/menumanager.cpp')
    reload_menu = source('src/fallout/interface/menumanager_rtti2_variant.cpp')
    fades = [l.strip() for l in reload_menu.splitlines() if '->xFadeState =' in l]
    assert len(fades) == 5 and len(set(fades)) == 1
    with TemporaryDirectory(prefix='fnv-hide-') as tmp:
        cpp = Path(tmp) / 'hide.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "fnv_win32_menu_registry.inl"
int allocations, releases;
void* _NiMalloc_00aa1070(unsigned bytes) {
    assert(bytes == 84 * sizeof(Tile*) && ++allocations == 1);
    return memset(malloc(bytes), 0xcc, bytes);
}
void _NiFree_00aa10f0(void* memory) {
    if (memory) {
        assert(++releases == 1 && memory == FnvMenuRoots::roots.GetBase());
        free(memory);
    }
}
struct MenuSystem { void ResizeMenuByClassArray(); };
struct Interface { enum FADE_STATE { FADE_HIDDEN = 4, FADING_IN = 8 }; };
struct InterfaceInterfaceView { enum { eStatsMenu=1003, eInventoryMenu=1002, eRepairMenu=1035,
                                       eItemModMenu=1061, eMapMenu=1023 }; };
struct Menu;
struct Tile {
    Menu* owner;
    int calls, writes;
    Menu* GetMenu() { ++calls; return owner; }
    void Set(int trait, int value);
};
struct TileMenu : Tile {};
struct Menu {
    int guard;
    TileMenu* pMenu;
    int pad[7];
    Interface::FADE_STATE xFadeState;
    Tile* GetTile();
    static void SetMenuRootTile(int, Tile*);
};
static_assert(offsetof(Menu, xFadeState) == 0x24);
void Tile::Set(int trait, int value) {
    assert(trait == 0xfa3 && value == 0 && owner->xFadeState == Interface::FADE_HIDDEN);
    ++writes;
}
Tile registry[5];
int state, mask, closed, paused, cleared;
bool pause;
struct FORenderedMenu;
struct InterfaceManager {
    void SetCurrentRenderedMenu(FORenderedMenu* value) { assert(!value && closed == 1 && paused == int(pause)); ++cleared; }
    bool TESTextureList_GetTextureCount() { return state == 2; }
} manager;
InterfaceManager* InterfaceManager_GetSingleton() { return state ? &manager : nullptr; }
bool IsStartMenuFlag1Set() { return pause; }
void Interface_CloseContainer() { ++closed; }
void CloseStartMenu(bool value) { assert(value && closed == 1); ++paused; }
''' + '\n'.join([method(menu, 'void Menu::SetMenuRootTile('),
                 method(manager, 'void MenuSystem::ResizeMenuByClassArray()'),
                 method(interface, 'Tile* Menu::GetTile()'),
                 method(interface, 'void __cdecl Interface_HideMenus()')]) + r'''
int main() {
    using FnvMenuRoots::roots;
    const int ids[] = {1003, 1002, 1035, 1061, 1023};
    assert(!roots.GetAllocatedSize() && roots.GetGrowBy() == 1);
    Menu::SetMenuRootTile(1001, registry);
    assert(!Tile_GetMenuByClass(1001) && !roots.GetSize());
    MenuSystem system;
    system.ResizeMenuByClassArray();
    assert(roots.GetAllocatedSize() == 84 && !roots.GetSize());
    for (int i = 0; i < 84; ++i) assert(!roots.GetAt(i));
    for (int id : {-1, 0, 1000, 1085, 0x7fffffff, (-2147483647 - 1)}) {
        Menu::SetMenuRootTile(id, registry);
        assert(!Tile_GetMenuByClass(id) && !roots.GetSize());
    }
    Menu::SetMenuRootTile(1001, registry);
    roots.GetAt(83) = registry+1;
    assert(!Tile_GetMenuByClass(1084)); // capacity alone is insufficient
    roots.GetAt(83) = nullptr;
    Menu::SetMenuRootTile(1084, nullptr);
    assert(roots.GetSize() == 84 && roots.GetEffectiveSize() == 1);
    for (int i = 0; i < 84; ++i) Menu::SetMenuRootTile(1001+i, registry+(i%5));
    system.ResizeMenuByClassArray();
    assert(allocations == 1 && roots.GetEffectiveSize() == 84);
    for (int i = 0; i < 84; ++i) {
        assert(Tile_GetMenuByClass(1001+i) == registry+(i%5));
        Menu::SetMenuRootTile(1001+i, nullptr);
        Menu::SetMenuRootTile(1001+i, nullptr);
        assert(!Tile_GetMenuByClass(1001+i) && roots.GetEffectiveSize() == 83-i);
    }
    for (state = 0; state < 3; ++state)
    for (mask = 0; mask < 32; ++mask)
    for (int active = 0; active < 2; ++active) {
        pause = active != 0;
        closed = paused = cleared = 0;
        Menu menus[5]{};
        TileMenu roots[5]{};
        for (int i = 0; i != 5; ++i) {
            registry[i] = Tile{menus+i};
            Tile* pMenu = &registry[i];
            Menu::SetMenuRootTile(ids[i], mask & (1 << i) ? pMenu : nullptr);
            menus[i].guard = 0x713;
            assert(menus[i].GetTile() == nullptr);
            menus[i].pMenu = roots+i;
            roots[i].owner = menus+i;
            ''' + fades[0] + r'''
        }
        Interface_HideMenus();
        assert(closed == int(state == 2) && cleared == closed && paused == int(closed && pause));
        for (int i = 0; i != 5; ++i) {
            bool hidden = state == 2 && (mask & (1 << i));
            assert(registry[i].calls == 1 + 2 * hidden && !registry[i].writes);
            assert(roots[i].writes == int(hidden) && menus[i].guard == 0x713);
            assert(menus[i].xFadeState == (hidden ? 4 : 8));
        }
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 menu visibility test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: 84 slots, 192 menu combinations, root access and fade order passed')


if __name__ == '__main__':
    run()
