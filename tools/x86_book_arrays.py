"""Win32 Vigor Tester and SPECIAL book borrowed tile and button arrays."""
from x86_curve_owners import definition
from x86_doors import block, edit

TESTER = 'src/fallout/interface/menus/lovetestermenu.cpp'
BOOK = 'src/fallout/interface/menus/specialbookmenu.cpp'
ARRAYS = {
    'include/LoveTesterMenu.h': (('ClickArray', 'ClickNode'), ('CbArr_WM', 'Cb_WM'), ('LvlArr_WM', 'Lvl_WM')),
    'include/SPECIALBookMenu.h': (('BkButtonList', 'BkButton'), ('BkDisplayList', 'BkDisplay'),
                                  ('BookButtonList', 'BookButton')),
}


def book_arrays(text, path):
    if path in ARRAYS:
        for name, item in ARRAYS[path]:
            old = definition(text, f'    struct {name}\n')
            # 0044DDC0 reads +8. 006A7AD0 -> 00877A30 returns the slot address;
            # ClickArray callers dereference explicitly, other views take T*&.
            pointer = name == 'ClickArray'
            decl = f'    struct {name} : FnvArray::Storage\n    {{\n'
            decl += '        unsigned Size() const { return size; }\n'
            result = f'{item}**' if pointer else f'{item}*&'
            slot = f'static_cast<{item}**>(buffer)'
            expr = slot + (' + index' if pointer else '[index]')
            decl += f'        {result} At(unsigned index) {{ return {expr}; }}\n'
            for line in old.splitlines():
                if 'void FUN_007cb2e0(' in line:
                    decl += line + '\n'
            text = edit(text, old, decl + '    }')
        return '#include "fnv_win32_trivial_array.h"\n' + text
    if path not in (TESTER, BOOK):
        return text

    if path == TESTER:
        # 00791740 returns 1074, not a pointer. 00700320 is Tile::Set(int,int);
        # 00A1D910 is the same fade-out call as SPECIALBookMenu::Close.
        text = block(text, 'struct IntegerBooleanHandler\n', '// @fnv 0x007917a0',
                     '''#include "Tile.h"
int LoveTesterMenu_GetClassStatic();
static_assert(offsetof(LoveTesterMenu, counter5c) == 0x5c && offsetof(LoveTesterMenu, counter60) == 0x60);
static_assert(offsetof(LoveTesterMenu, list64) == 0x64 && offsetof(LoveTesterMenu, list74) == 0x74);
static_assert(offsetof(LoveTesterMenu, groups) == 0x84 && sizeof(LoveTesterMenu::ClickGroup) == 32);
static_assert(offsetof(LoveTesterMenu, list1a4) == 0x1a4 && offsetof(LoveTesterMenu, list1b4) == 0x1b4);
''')
        text = edit(text, 'IntegerBooleanHandler* i = Tile_GetMenuByClass(', 'Tile* tile = Tile_GetMenuByClass(')
        text = edit(text, '    if (!i)\n        return;\n    DAT_011c3b3c->',
                    '    if (!tile)\n        return;\n    DAT_011c3b3c->')
        text = edit(text, 'i->FUN_00700320(6002, 1);', 'tile->Set(0x1772, 1);')
        text = edit(text, 'DAT_011da2c8->FUN_00a1d910();', 'DAT_011da2c8->LoadMenuData();')
        text = edit(text, '.FUN_008454f0(1);', '.Clear(true);', 6)
    else:
        # Unused C declaration conflicts with the array header's C++ heap API.
        text = edit(text, 'extern "C" void* __cdecl FormHeap_Allocate(unsigned int size);\n', '')
        text = block(text, 'struct GlobalObject_00869f00\n', 'extern ModelLoader* g_modelLoader;', '')
        text = edit(text, 'Menu* __cdecl FindMenuById(int);',
                    '''static_assert(offsetof(SPECIALBookMenu, scene) == 0x5c);
static_assert(offsetof(SPECIALBookMenu, m_groups) == 0x60 && sizeof(SPECIALBookMenu::BkGroup) == 32);
static_assert(offsetof(SPECIALBookMenu::BkGroup, displays) == 16);''')
        text = edit(text, 'Menu* menu5 = FindMenuById(', 'Tile* menu5 = Tile_GetMenuByClass(')
        text = edit(text, '*(int*)((char*)DAT_011daa38 + 0x5c) = 0;', 'DAT_011daa38->scene = nullptr;')
        for offset, field in (('60', 'buttons'), ('70', 'displays')):
            text = edit(text, f'((GlobalObject_00869f00*)((char*)DAT_011daa38 + i * 32 + 0x{offset}))->Clear(true);',
                        f'DAT_011daa38->m_groups[i].{field}.Clear(true);')
        text = edit(text, '((Tile*)menu5)->Set(0x1772, 1);', 'menu5->Set(0x1772, 1);')
    text = edit(text, '.FUN_0044ddc0()', '.Size()', 12 if path == TESTER else 3)
    text = edit(text, '.BSSimpleArray_NiAVObject_1024_GetAt(', '.At(', 23 if path == TESTER else 7)
    return '#include "fnv_win32_menu_registry.h"\n' + text
