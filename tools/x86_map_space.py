"""Bind the Win32 world-map root chain and the menu's shared storage."""
from x86_doors import block, edit

API = '#include "fnv_win32_map_space.h"\n'
MAP = 'src/fallout/interface/menus/mapmenu.cpp'
UI = 'src/fallout/interface/interface.cpp'
MANAGER = 'src/fallout/interface/interfacemanager.cpp'
SCRIPTS = 'src/fallout_shared/tesscriptfunctions.cpp'
ROOT = 'src/staging/blk_007a0000_od.cpp'
INTERFACE = 'src/staging/blk_00700000_od.cpp'

STORAGE = '''MapMenu* DAT_011da368 = nullptr;
static_assert(offsetof(MapMenu, bShowingAllNotes) == 0x8c);
static_assert(offsetof(MapMenu, pDisplayedQuestTarget) == 0xd0);
static_assert(offsetof(MapMenu, pRootMapSpace) == 0x10c);
static_assert(offsetof(MapMenu, bRootSpaceChanged) == 0x110);
static_assert(offsetof(MapMenu, uiNextLocalMapGrid) == 0x128);
'''


def map_menu(s):
    s = edit(s, 'void MapMenu_RenderLocalMapGrid(bool);\n', '')
    s = edit(s, 'extern MapMenu* DAT_011da368;\n', '', 4)
    s = edit(s, 'extern MapMenu* _DAT_011da368;\n', '', 4)
    s = edit(s, 'extern int _DAT_011da368;\n', '')
    s = edit(s, 'fnv_0079b460::_DAT_011da368', '::DAT_011da368', 5)
    s = edit(s, '_DAT_011da368', '::DAT_011da368', 10)
    s = edit(s, 'extern MapMenu* g_pkMenu79B;\n', '')
    s = edit(s, 'g_pkMenu79B', 'DAT_011da368', 4)
    s = block(s, 'class B799100State\n', '// @fnv 0x00799100', '')
    s = edit(s, 'g_pkB799100State->m_pkFoundEffect', 'DAT_011da368->pDisplayedQuestTarget', 3)
    s = edit(s, 'pDisplayedQuestTarget = pkEffect;',
             'pDisplayedQuestTarget = reinterpret_cast<RegionObjectEntry*>(pkEffect);')
    marker = 'extern int DAT_011da354, DAT_011da358, DAT_011da350, DAT_011da34c, DAT_011da35c;'
    return API + edit(s, marker, STORAGE + marker)


def map_space(s, path):
    if path == MAP:
        return map_menu(s)
    if path == ROOT:
        s = block(s, 'extern MapMenu* DAT_011da368;', '// @fnv 0x007a1880',
                  '''// 004FD380 reads the immediate parent written by 005863D0.
// The native world replaces the PC +50..+67 reference map/list with
// a single NativeWorldReferenceIndex*. Both native reads and writes
// must use the named field (+5C), not a cast to a retail record.
static_assert(offsetof(TESWorldSpace, persistentRefs) == 0x50);
static_assert(sizeof(TESWorldSpace::persistentRefs) == 4);
static_assert(offsetof(TESWorldSpace, pParentWorld) + (0x18 - sizeof(TESWorldSpace::persistentRefs)) == 0x70);
''')
        s = block(s, '        while (DAT_011da368->pRootMapSpace &&', '        DAT_011da368->bRootSpaceChanged',
                  '''        while (DAT_011da368->pRootMapSpace && DAT_011da368->pRootMapSpace->pParentWorld)
            DAT_011da368->pRootMapSpace = DAT_011da368->pRootMapSpace->pParentWorld;
''')
        return API + edit(s, '#include "../../include/EffectSetting.h"', '#include "../../include/TESWorldSpace.h"')
    if path == INTERFACE:
        s = edit(s, 'void __cdecl MapMenu_SetRootMapSpace(int);\n', '')
        return API + edit(s, 'Interface_SetRootMapSpace(int apNewSpace)', 'Interface_SetRootMapSpace(TESWorldSpace* apNewSpace)')
    if path == UI:
        s = edit(s, 'extern MapMenu* DAT_011da368;\n', '', 4)
        # The PC has xor al,al; ret. The three no-argument callers use
        # this entry, not any of the other folded one-argument methods.
        return API + edit(s, '''// @fnv 0x007043c0
bool InterfaceInterfaceView::IsWorldSpaceEnabled(TESWorldSpace* apSpace)
{
    (void)apSpace;
    return false;
}''', '''// @fnv 0x007043c0
bool __cdecl FUN_007043c0()
{
    return false;
}

bool InterfaceInterfaceView::IsWorldSpaceEnabled(TESWorldSpace*)
{
    return FUN_007043c0();
}''')
    if path == 'src/fallout/ai/actor.cpp':
        return API + edit(s, 'extern bool __cdecl FUN_007043c0();\n', '')
    if path == MANAGER:
        return API + edit(s, 'void __cdecl MapMenu_RenderLocalMapGrid(int);\n', '')
    if path == 'src/fallout_shared/tes.cpp':
        s = edit(s, 'void __cdecl FUN_007043c0();\n', '')
        return API + edit(s, 'void __cdecl Interface_SetRootMapSpace(WorldTextureSource*);\n', '')
    if path == SCRIPTS:
        s = edit(s, 'extern "C" void* DAT_011da368;\n', '')
        s = edit(s, 'extern MapMenu* DAT_011da368;\n', '')
        s = edit(s, 'void __cdecl MapMenu_RenderLocalMapGrid(bool);\n', '')
        s = block(s, 'namespace fnv_005de2d0 {', '// @fnv 0x005de2d0',
                  '''extern PlayerCharacter* _g_thePlayer;
static_assert(offsetof(PlayerCharacter, lastExteriorDoor) == 0x604);
namespace fnv_005de2d0 {
''')
        s = edit(s, '*(Actor**)((char*)_g_thePlayer + 0x604) = actor;', '::_g_thePlayer->lastExteriorDoor = actor;')
        return API + edit(s, 'Interface_SetRootMapSpace((int)actor->GetParentWorldSpace());',
                          'Interface_SetRootMapSpace(actor->GetParentWorldSpace());')
    return s
