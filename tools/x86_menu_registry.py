"""Win32: one borrowed root-tile table for registration, lookup and teardown."""
from x86_doors import block, edit


def menu_registry(text, path):
    include = '#include "fnv_win32_menu_registry.h"\n'
    if path == 'src/bsmenu/tile_ob1_variant.cpp':
        text = block(text, 'struct MenuArray {', 'extern const double _gModifierZero;', '')
        return '#include "fnv_win32_menu_registry.inl"\n' + text
    if path == 'src/bsmenu/menu.cpp':
        # MenuClassArray::SetAt is also used by the separate XML growth helper.
        text = edit(text, 'extern MenuClassArray g_menuByClassArray;\n'
                          'extern unsigned short g_menuByClassCount;\n', '')
        text = block(text, '// Stores apTile in g_menuByClassArray', '// @fnv 0x00a1e130', '')
        text = block(text, 'void Menu::SetMenuRootTile(int aiClass, Tile* apTile)', '\n}',
                     'void Menu::SetMenuRootTile(int aiClass, Tile* apTile)\n'
                     '{\n    FnvMenuRoots::Set(aiClass, apTile);')
        text = edit(text, 'void FUN_00a1e130(int, Tile*);\n', '')
        text = edit(text, 'using fnv_00a1c520::FUN_00a1e130;\n', '')
        text = edit(text, 'FUN_00a1e130(iClass, 0);', 'Menu::SetMenuRootTile(iClass, nullptr);')
    elif path == 'src/fallout/interface/menumanager.cpp':
        text = block(text, 'class MenuClassArray : public NiTArray<ActorCombatGroup*',
                     '// GetMenuById (0x0071e420)', '')
        text = edit(text, 'g_menuByClassArray.SetSize(84);', 'FnvMenuRoots::Reserve();')
        text = edit(text, 'Tile* __cdecl FindMenuById(int);\n', '')
        text = edit(text, 'FindMenuById(aiMenuClass)', '::Tile_GetMenuByClass(aiMenuClass)')
    elif path == 'src/fallout/interface/interface.cpp':
        text = edit(text, 'Tile* __cdecl FindMenuById(int);\n', '', 2)
        text = edit(text, 'ptile = FindMenuById(aeMenuID);', 'ptile = ::Tile_GetMenuByClass(aeMenuID);')
        text = edit(text, '(FindMenuById)(InterfaceInterfaceView::',
                    '::Tile_GetMenuByClass(InterfaceInterfaceView::', 5)
        # 00704C10's view still has local method declarations. Convert only
        # the five borrowed pointers, not the other menu/proxy operations.
        text = edit(text, 'TileProxy* Tile_GetMenuByClass(int);\n', '')
        for name, menu in (('stats', 1003), ('inv', 1002), ('repair2', 1035), ('barterX', 1061), ('map3', 1023)):
            text = edit(text, f'TileProxy* {name} = Tile_GetMenuByClass({menu});',
                        f'auto* {name} = reinterpret_cast<TileProxy*>(::Tile_GetMenuByClass({menu}));')
    elif path == 'src/fallout/interface/interface_rtti_variant.cpp':
        text = edit(text, 'Tile* __cdecl Tile_GetMenuByClass(unsigned int eLine);\n', '')
        text = edit(text, 'Tile* Tile_GetMenuByClass(int);\n', '')
    elif path == 'src/fallout/interface/menus/startmenu.cpp':
        text = edit(text, 'int __cdecl Tile_GetMenuByClass(int);\n', '')
    elif path == 'src/staging/blk_00860000_od.cpp':
        text = edit(text, 'int Tile_GetMenuByClass(int);\n', '')
    else:
        return text
    return include + text
