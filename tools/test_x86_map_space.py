"""Exercise the production Win32 world map chain with a controlled menu and door."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_map_space import INTERFACE, MAP, ROOT, SCRIPTS, STORAGE, UI


def run():
    menu, scripts = map(source, (MAP, SCRIPTS))
    assert STORAGE in menu
    world = method(source('src/fallout_shared/tes.cpp'), 'void WorldSpaceAssignment::TES_SetWorldSpace(')
    assert world.index('ResetCachedValues();') < world.index('FUN_007043c0();') < world.index(
        'Interface_SetRootMapSpace(apWorldSpace);')
    bodies = '\n'.join([
        STORAGE,
        method(source('src/fallout_shared/tesworldspace.cpp'), 'void TESWorldSpace::SetParent('),
        method(source(UI), 'bool __cdecl FUN_007043c0()'),
        method(source(ROOT), 'void __cdecl MapMenu_SetRootMapSpace('),
        method(source(INTERFACE), 'void __cdecl Interface_SetRootMapSpace('),
        method(menu, 'bool MapMenu_ShouldRenderLocalMap()'),
        method(scripts, 'void __cdecl MapMenu_ClearCount128()'),
        method(scripts, 'void __cdecl DumpLocalMapTextures()'),
        method(scripts, 'bool Cmd_SetLastExtDoorActivated_Execute('),
    ])
    check('map_space', r'''
#include <cassert>
#include <cstddef>
#include "fnv_win32_map_space.h"
class TESWorldSpace {
public:
    char pad[0x4e]{};
    unsigned short sParentUseFlags = 0;
    char gap[12]{};
    TESWorldSpace* pParentWorld = nullptr;
    void SetParent(TESWorldSpace*);
};
static_assert(offsetof(TESWorldSpace, pParentWorld) == 0x5c);
class MapMenu {
public:
    char before[0x8c]{};
    bool bShowingAllNotes = true;
    char pad[0x43]{};
    void* pDisplayedQuestTarget = this;
    char middle[0x38]{};
    TESWorldSpace* pRootMapSpace = nullptr;
    bool bRootSpaceChanged = false;
    char after[0x17]{};
    unsigned uiNextLocalMapGrid = 9;
};
struct TESObjectREFR {};
struct Player {
    char pad[0x604]{};
    TESObjectREFR* lastExteriorDoor = nullptr;
} player, *_g_thePlayer = &player;
struct Actor : TESObjectREFR {
    int queries = 0;
    TESWorldSpace* space = nullptr;
    TESWorldSpace* GetParentWorldSpace() {
        assert(player.lastExteriorDoor == this);
        ++queries;
        return space;
    }
};
struct { int n = 3; int* Int() { return &n; } } g_011c63cc;
int saves = 0;
void __cdecl MapMenu_RenderLocalMapGrid(char disk) { assert(disk == 1); ++saves; }
struct ScriptParameter;
struct Script;
struct ScriptLocals;
Actor* nextDoor;
bool parsed = false;
bool ExtractArgs(const ScriptParameter*, const char*, unsigned*, TESObjectREFR*, TESObjectREFR*,
                 Script*, ScriptLocals*, Actor** out) {
    *out = nextDoor;
    return parsed;
}
''' + bodies + r'''
int main() {
    assert(!DAT_011da368 && !FUN_007043c0());
    TESWorldSpace root, child, leaf, sibling;
    child.SetParent(&root);
    leaf.SetParent(&child);
    sibling.SetParent(&root);
    MapMenu menu;
    Interface_SetRootMapSpace(&leaf);
    MapMenu_ClearCount128();
    DumpLocalMapTextures();
    assert(!MapMenu_ShouldRenderLocalMap() && !saves);
    DAT_011da368 = &menu;
    Interface_SetRootMapSpace(&leaf);
    assert(menu.pRootMapSpace == &root && menu.bRootSpaceChanged);
    Interface_SetRootMapSpace(&sibling);
    assert(menu.pRootMapSpace == &root && !menu.bRootSpaceChanged);
    assert(menu.pDisplayedQuestTarget == &menu && menu.bShowingAllNotes);
    assert(!MapMenu_ShouldRenderLocalMap());
    MapMenu_ClearCount128();
    assert(!menu.uiNextLocalMapGrid && MapMenu_ShouldRenderLocalMap());
    DumpLocalMapTextures();
    assert(saves == 1);
    Interface_SetRootMapSpace(nullptr);
    assert(!menu.pRootMapSpace && menu.bRootSpaceChanged);
    Interface_SetRootMapSpace(nullptr);
    assert(!menu.bRootSpaceChanged);
    Actor door;
    nextDoor = &door;
    auto call = [] {
        double result = 0;
        unsigned off = 0;
        return Cmd_SetLastExtDoorActivated_Execute(nullptr, nullptr, nullptr, nullptr,
                                                   nullptr, nullptr, result, off);
    };
    assert(!call() && !player.lastExteriorDoor && !door.queries);
    parsed = true;
    assert(call() && player.lastExteriorDoor == &door && door.queries == 1);
    assert(!menu.pRootMapSpace);
    door.space = &leaf;
    assert(call() && door.queries == 3 && menu.pRootMapSpace == &root);
    nextDoor = nullptr;
    assert(call() && !player.lastExteriorDoor && menu.pRootMapSpace == &root);
    return 0;
}
''')


if __name__ == '__main__':
    run()
