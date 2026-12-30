"""Win32 00A01230 calls: Tile::IsTrue is a nonzero test, not existence."""
from x86_doors import block, edit

# Pin the audited arrow expressions. Some are on local views rather than
# Tile itself; convert their receivers below before normalizing the spelling.
CALLS = {
    'src/bsmenu/menu.cpp': (3, 0),
    'src/bsmenu/tile3d.cpp': (0, 0),
    'src/bsmenu/tile_ob1_variant.cpp': (0, 1),
    'src/bsmenu/tileimage.cpp': (0, 0),
    'src/bsmenu/tilerect_ob1_variant.cpp': (0, 0),
    'src/bsmenu/tiletext.cpp': (0, 0),
    'src/fallout/interface/hotkeyswheel.cpp': (1, 0),
    'src/fallout/interface/interfacemanager.cpp': (18, 6),
    'src/fallout/interface/listbox.cpp': (2, 61),
    'src/fallout/interface/listbox_h_unit.cpp': (9, 0),
    'src/fallout/interface/listbox.h': (4, 0),
    'src/fallout/interface/menumanager.cpp': (0, 1),
    'src/fallout/interface/menus/bartermenu.cpp': (0, 6),
    'src/fallout/interface/menus/bookmenu.cpp': (0, 1),
    'src/fallout/interface/menus/chargenmenu.cpp': (4, 2),
    'src/fallout/interface/menus/computersmenu.cpp': (0, 5),
    'src/fallout/interface/menus/containermenu.cpp': (0, 1),
    'src/fallout/interface/menus/dialogmenu.cpp': (2, 0),
    'src/fallout/interface/menus/hackingmenu.cpp': (2, 3),
    'src/fallout/interface/menus/hudmainmenu.cpp': (2, 9),
    'src/fallout/interface/menus/hudmainmenu_ctx2_variant.cpp': (0, 0),
    'src/fallout/interface/menus/inventorymenu.cpp': (3, 7),
    'src/fallout/interface/menus/levelupmenu.cpp': (3, 11),
    'src/fallout/interface/menus/loadingmenu.cpp': (1, 0),
    'src/fallout/interface/menus/mapmenu.cpp': (3, 2),
    'src/fallout/interface/menus/messagemenu.cpp': (0, 2),
    'src/fallout/interface/menus/racesexmenu.cpp': (0, 2),
    'src/fallout/interface/menus/recipemenu.cpp': (1, 14),
    'src/fallout/interface/menus/repairmenu.cpp': (0, 2),
    'src/fallout/interface/menus/repairservicesmenu.cpp': (3, 3),
    'src/fallout/interface/menus/startmenu.cpp': (3, 5),
    'src/fallout/interface/menus/statsmenu.cpp': (0, 5),
    'src/fallout/interface/menus/traitmenu.cpp': (3, 2),
    'src/fallout/interface/menus/vatsmenu.cpp': (0, 2),
    'src/fallout_shared/pathfinding/navmeshobstaclemanager.cpp': (1, 0),
    'src/staging/blk_00700000_od.cpp': (0, 1),
}


def as_tile(s, expression, count=1):
    return edit(s, expression + '->IsTrue(', 'reinterpret_cast<::Tile*>(' + expression + ')->IsTrue(', count)


def tile_truth(s, path):
    if path not in CALLS:
        return s
    for old, count in zip(('->ContainsTrait(', '->IsTraitNonZero('), CALLS[path]):
        s = edit(s, old, '->IsTrue(', count)
    file = path.rsplit('/', 1)[-1]
    if file in ('tile3d.cpp', 'tileimage.cpp', 'tilerect_ob1_variant.cpp', 'tiletext.cpp'):
        s = edit(s, 'IsTraitNonZero(', 'IsTrue(', 2 if file in ('tileimage.cpp', 'tiletext.cpp') else 1)
        if file == 'tile3d.cpp':
            s = edit(s, '!HasValue(0xfa3)', '!reinterpret_cast<::Tile*>(this)->IsTrue(0xfa3)', 2)
    elif file == 'tile_ob1_variant.cpp':
        s = edit(s, 'if(ReadBooleanTrait(4008))', 'if(reinterpret_cast<::Tile*>(this)->IsTrue(4008))')
        s = edit(s, 'childVal5->ReadBooleanTrait(4008)', 'reinterpret_cast<::Tile*>(childVal5)->IsTrue(4008)')
        s = as_tile(s, 'child')
        for trait in ('0xfb5', '0xfa3', '0xfa8'):
            s = edit(s, 'GetBool(' + trait + ')', 'reinterpret_cast<::Tile*>(this)->IsTrue(' + trait + ')')
        s = edit(s, 'clipParent->GetBool(0xfa6)', 'reinterpret_cast<::Tile*>(clipParent)->IsTrue(0xfa6)')
    elif file == 'listbox.cpp':
        for trait in ('selected', 'selectedTrait'):
            s = edit(s, 'item->IsTrue(' + trait + ')', 'reinterpret_cast<::Tile*>(item)->IsTrue(' + trait + ')')
    elif file == 'bartermenu.cpp':
        s = edit(s, 'apTile->IsTrue(g_iTileIDEquipped_011d8fb4)',
                 'reinterpret_cast<::Tile*>(apTile)->IsTrue(g_iTileIDEquipped_011d8fb4)', 2)
    elif file == 'hackingmenu.cpp':
        # 00726070 reads Menu::pMenu at +4. 0x1006 belongs to 00A01230.
        s = block(s, 'struct MenuWidgetLookup\n', '// Toggles the fade at offset 0x1d4',
                  'static_assert(offsetof(Menu, pMenu) == 4, "menu tile");\n')
        s = edit(s, 'reinterpret_cast<MenuWidgetLookup*>(this)->FUN_00726070(0x1006)->IsTrue()',
                 'pMenu->IsTrue(0x1006)')
        s = edit(s, 'reinterpret_cast<TileHelper*>(reinterpret_cast<TGF*>(entries[i]->tile))->IsTrue(',
                 'reinterpret_cast<::Tile*>(entries[i]->tile)->IsTrue(')
        s = edit(s, 'reinterpret_cast<Node*>(m_pTiles[5])->IsTrue(', 'reinterpret_cast<::Tile*>(m_pTiles[5])->IsTrue(')
        s = as_tile(s, 'entries[aRow]->tile')
        s = as_tile(s, 'reinterpret_cast<H769Line**>(entries)[i]->kArgumentPosition')
        s = '#include "TileMenu.h"\n' + s
    elif file == 'hudmainmenu.cpp':
        s = edit(s, '((RadTile*)HUDMainMenu_pme->pTiles[19])->IsTrue(', 'HUDMainMenu_pme->pTiles[19]->IsTrue(')
        s = edit(s, '((InteractionTile*)HUDMainMenu_pme->pTiles[24])->IsTrue(', 'HUDMainMenu_pme->pTiles[24]->IsTrue(')
        s = as_tile(s, 'xg_pme_11d96c0->m_5c->m_iWordAt04.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetHead()')
        s = as_tile(as_tile(s, 'qXMUYT'), 'qbfQdhM')
    elif file == 'hudmainmenu_ctx2_variant.cpp':
        s = edit(s, '->Flag(4111)', '->IsTrue(4111)', 2)
        s = edit(s, '->Flag(4110)', '->IsTrue(4110)')
    elif file == 'levelupmenu.cpp':
        s = edit(s, 'option->IsTrue(cached)', 'reinterpret_cast<::Tile*>(option)->IsTrue(reinterpret_cast<int>(cached))')
        s = edit(s, '((LevelOption*)tile)->IsTrue((void*)DAT_011d9fe0)', 'tile->IsTrue(DAT_011d9fe0)')
        s = edit(s, '((TileValue*)pkTile)->IsTrue(', 'pkTile->IsTrue(')
        s = as_tile(s, 'found7', 3)
        s = as_tile(as_tile(s, 'pTile1'), 'pTile2')
    elif file == 'mapmenu.cpp':
        s = edit(s, '((WidgetTile*)value)->IsTrue(', 'reinterpret_cast<::Tile*>(value)->IsTrue(')
    elif file == 'recipemenu.cpp':
        s = as_tile(s, 'apHighlightItem', 3)
        # Both SelectedOption call sites receive a four-byte trait ID from
        # A00940. Their private declarations still spell the return void*.
        s = edit(s, 'IsTrue(Tile_AddUserTrait(&DAT_01070244, -1))',
                 'IsTrue(reinterpret_cast<int>(Tile_AddUserTrait(&DAT_01070244, -1)))', 2)
        s = as_tile(s, 'selected', 3)
    elif file == 'repairmenu.cpp':
        s = edit(s, 'tiles[9]->Enabled(0xfa3)', 'reinterpret_cast<::Tile*>(tiles[9])->IsTrue(0xfa3)')
    elif file == 'startmenu.cpp':
        for index in (4, 9, 15):
            s = edit(s, f'((KeyTile*)m_pTiles[{index}])->IsTrue(', f'm_pTiles[{index}]->IsTrue(')
        s = edit(s, '((TileMethods*)m_pTiles[5])->IsTrue(', 'm_pTiles[5]->IsTrue(')
        s = as_tile(s, 'tile')
    elif file == 'vatsmenu.cpp':
        s = as_tile(s, 'current->tile', 2)
    elif file == 'blk_00700000_od.cpp':
        s = as_tile(s, 'actor->FUN_00726070()')
    return s
