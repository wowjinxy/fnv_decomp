"""Win32 Menu::GetTile and the paired hide/reload state writes."""
from x86_doors import block, edit


def menu_visibility(text, path):
    if path == 'src/fallout/interface/interface.cpp':
        # 00726070 reads +4, not pLastTile at +10. Other +4 getters in
        # the input handler belong to linked lists, not Menu objects.
        text = block(text, 'namespace fnv_00703610 {\n\nclass MenuPC : public Menu', 'struct Im7181\n', '''
static_assert(offsetof(Menu, pMenu) == 4 && offsetof(Menu, xFadeState) == 0x24);
static_assert(Interface::FADE_HIDDEN == 4 && Interface::FADING_IN == 8);
Tile* Menu::GetTile()
{
    return pMenu;
}

namespace fnv_00703610 {

''')
        # Keep two GetMenu calls: each takes and releases the tile lock.
        for name in ('pstat', 'pinv', 'prepair', 'pitemmod', 'pmap'):
            view = f'((MenuPC*){name}->GetMenu())'
            text = edit(text, f'{view}->SetFadeState(4);',
                        f'{name}->GetMenu()->xFadeState = Interface::FADE_HIDDEN;')
            text = edit(text, f'((Tile*){view}->GetTile())->Set(0xfa3, 0);',
                        f'{name}->GetMenu()->GetTile()->Set(0xfa3, 0);')
    elif path == 'src/fallout/interface/menumanager_rtti2_variant.cpp':
        # 00720AA0: the timer and the fade both obtain a Menu at 00A03C90.
        text = edit(text, 'pMenu->Tile_GetMenu()', 'pMenu->GetMenu()', 10)
        text = edit(text, '((Tile*)pMenu->GetMenu())->FUN_007037c0(8);',
                    'pMenu->GetMenu()->xFadeState = Interface::FADING_IN;', 5)
    return text
