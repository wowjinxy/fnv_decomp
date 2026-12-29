"""Replace the verified Win32 menu-list stand-ins with typed positions."""
import re

from x86_doors import block, edit

MENUS = 'src/fallout/interface/menus/'
HEADER = '#include "fnv_win32_tile_list.h"\n'


def loading(text):
    # Two families of loading-screen functions had cast the head to a
    # C-string or an integer. All five fields are embedded tile lists.
    fields = ['m_k' + n + 'TileList' for n in ('First', 'Second', 'Third', 'Fourth', 'Fifth')]
    for i, field in enumerate(fields):
        offset = hex(0xd0 + i * 12)
        text += f'\nstatic_assert(offsetof(LoadingMenu, {field}) == {offset});\n'
        if i < 3:
            scope = ('', 'fnv_0078b6a0::', 'fnv_0078b7c0::')[i]
            text = edit(text, f'void* pos = (void*)(const char*)*reinterpret_cast<{scope}StrH*>(&{field});',
                        f'auto* pos = {field}.m_pkHead;')
            text = edit(text, f'reinterpret_cast<{scope}ListH*>(&{field})->GetNext(pos)', 'FnvTile::NextTile(pos)')
            scope = ('fnv_0078b100', 'fnv_0078b190', 'fnv_0078b360')[i]
            text = edit(text, f'void* pos = (void*)(unsigned int)*({scope}::Flt*)((char*)this + {offset});',
                        f'auto* pos = {field}.m_pkHead;')
            text = edit(text, f'(({scope}::TL*)((char*)this + {offset}))->GetNext(pos)', 'FnvTile::NextTile(pos)')
        else:
            text = edit(text, f'(void*)(unsigned int)*(fnv_0078b220::Flt*)&{field}', field + '.m_pkHead')
            text = edit(text, f'((fnv_0078b220::TL*)&{field})->GetNext(piter)', 'FnvTile::NextTile(piter)')
            for view, head in [(f'((::TileList*)&{field})', 'GetHeadPos'), (f'reinterpret_cast<TL*>(&{field})', 'GetHead')]:
                text = edit(text, f'{view}->{head}()', field + '.m_pkHead')
                text = edit(text, f'{view}->GetNext(pos)', 'FnvTile::NextTile(pos)')
    text = edit(text, 'void* piter;', 'NiTListItem_Tile___* piter;')
    text = edit(text, 'void* pos = m_kFourthTileList.m_pkHead;', 'auto* pos = m_kFourthTileList.m_pkHead;', 2)
    for view, field, var, head, step in (
        ('reinterpret_cast<WorkTileList*>(&m_kSecondTileList)', fields[1], 'position', 'Head', 'Next'),
        ('reinterpret_cast<fnv_0078c210::TileListX*>(&m_kThirdTileList)', fields[2], 'pos', 'GetHeadPos', 'GetNext'),
        ('((::TileList*)((char*)apTile + 4))', 'static_cast<Tile*>(apTile)->xChildren', 'pPos', 'GetHeadPos', 'GetNext'),
    ):
        text = edit(text, f'void* {var} = {view}->{head}();', f'auto* {var} = {field}.m_pkHead;')
        text = edit(text, f'{view}->{step}({var})', f'FnvTile::NextTile({var})')
    return text


def remove_views(text, name, count):
    # Only remove local declarations of the old traversal and conversion
    # routines. Refuse a view that has gained fields or other methods.
    view = r'struct ' + name + r'\n\{\n(?:    (?:operator |Tile\*& |void\* )[^\n{};]*\([^\n{};]*\)(?: const)?;\n)+\};\n'
    result, found = re.subn(view, '', text)
    if found != count:
        raise ValueError(f'Unexpected number of list views for {name}: {found} vs {count}')
    return result


def menu_lists(text, path):
    if path == MENUS + 'loadingmenu.cpp':
        text = loading(text)
        for name, count in [('StrH', 3), ('ListH', 3), ('TL', 5), ('TileList', 1), ('TileListX', 1), ('WorkTileList', 1)]:
            text = remove_views(text, name, count)
        for scope in ('0078b100', '0078b190', '0078b220', '0078b360'):
            text = block(text, f'namespace fnv_{scope} {{\nstruct Flt\n', f'}} // namespace fnv_{scope}', '')
            text = edit(text, f'}} // namespace fnv_{scope}\n', '')
    elif path == MENUS + 'lockpickmenu.cpp':
        text = remove_views(text, 'TileList', 1)
        text = edit(text, 'void* elem9 = reinterpret_cast<TileList*>(&m_64->xChildren)->GetHeadPos();',
                    'auto* elem9 = m_64->xChildren.m_pkHead;')
        text = edit(text, 'reinterpret_cast<TileList*>(&m_64->xChildren)->GetNext(elem9)', 'FnvTile::NextTile(elem9)')
    elif path == MENUS + 'racesexmenu.cpp':
        # 007B40D0 iterates menu OPTIONS, each with its tile at offset zero.
        # The callback at +1C and both selection routines receive the option.
        text = block(text, 'struct TileList\n{', '// If m1c is set,', '''
struct RaceOptionLink {
    RaceOptionLink* next;
    RaceOptionLink* previous;
    RaceMenuOption* option;
};
struct S_007b40d0_Owner
{
    RaceOptionLink* head;
    RaceOptionLink* tail;
    unsigned count;
    int unk0c, unk10, unk14, unk18;
    bool(__cdecl* m1c)(RaceMenuOption* item);
    void ApplyToAllTiles();
};
static_assert(offsetof(RaceOptionLink, option) == 8 && offsetof(S_007b40d0_Owner, m1c) == 0x1c);
''')
        # Move the existing 007B3740 option declaration before Deselect.
        text = edit(text, 'struct RaceMenuOption\n{\n    Tile* m_pTGF;\n    int GetFloat1005();\n};\n', '')
        text = edit(text, 'struct FUN_007b4180_shell\n{\n    Tile* m_tile;',
                    'struct RaceMenuOption\n{\n    Tile* m_pTGF;\n    int GetFloat1005();\n    void RaceSexMenu_MenuOption_Select();')
        text = edit(text, 'struct FUN_007b4140_shell\n{\n    Tile* m_tile;\n    void RaceSexMenu_MenuOption_Select();\n};\n', '')
        for addr in ('007b4140', '007b4180'):
            text = edit(text, f'((FUN_{addr}_shell*)item)->', 'item->')
            text = edit(text, f'void FUN_{addr}_shell::', 'void RaceMenuOption::')
        for action in ('Select', 'Deselect'):
            start = text.index(f'void RaceMenuOption::RaceSexMenu_MenuOption_{action}()')
            body = text[start:text.index('\n}', start)]
            text = edit(text, body, edit(body, 'm_tile', 'm_pTGF', 2))
        text = edit(text, 'void* pos = GetHeadPos();', 'auto* pos = head;')
        text = edit(text, 'Tile* item = GetNext(pos);', 'auto* item = pos->option;\n            pos = pos->next;')
        return '#include <cstddef>\n' + text
    elif path == 'src/fallout/misc/main.cpp':
        text = block(text, 'class TileList\n{', 'InterfaceManager* __cdecl InterfaceManager_GetSingleton();',
                     'static_assert(offsetof(Tile, xChildren) == 4);\n')
        view = 'reinterpret_cast<TileList&>(root->xChildren)'
        text = edit(text, f'void* position = {view}.GetHeadPos();', 'auto* position = root->xChildren.m_pkHead;')
        text = edit(text, f'{view}.GetNext(position)', 'FnvTile::NextTile(position)')
        text = edit(text, f'{view}.Remove(tile)', 'FnvTile::RemoveChild(root->xChildren, tile)', 4)
    else:
        return text
    return HEADER + text
