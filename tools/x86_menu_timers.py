"""Use one Win32 timer list for the interface, menus and fade queries."""
from x86_doors import block, edit

UI = 'src/fallout/interface/'
WRAPPERS = '#include "fnv_win32_menu_timers.h"\n'
# The adjacent interfacemanager.h implements two methods owned by unit
# 0441. Use the public declaration header, even on case-insensitive NTFS.
MANAGER = '#include <InterfaceManager.h>\n'
IMPLEMENTATION = """#include "GameTimerRecordGlobals.h"
#include "fnv_win32_vats_state.h"
float __cdecl BSMIN(float, float);
float __cdecl BSMAX_00404010(float, float);
#include "fnv_win32_menu_timers.inl"

"""


def menu_timers(s, path):
    if path == 'src/bsmenu/menu.cpp':
        s = edit(s, 'void __cdecl Interface_NewTimer(Menu* m, float f);\n', '')
        s = edit(s, 'void __cdecl Interface_NewTimer(Menu* apMenu, float afFade);\n', '')
        s = edit(s, 'void __cdecl Interface_UpdateAllTimers();\n', '', 2)
        return WRAPPERS + edit(s, 'void Interface_ClearTimer(Menu* apPointer);\n', '', 3)
    if path == UI + 'interface.cpp':
        s = edit(s, 'void __cdecl InterfaceManager_NewTimer(void*, float);\n', '')
        s = edit(s, 'InterfaceManager_NewTimer(apPointer, afLength);',
                 'InterfaceManager::NewTimer(apPointer, afLength);')
        s = edit(s, 'void __fastcall UpdateNodeTimers(InterfaceManager*);\n', '')
        s = edit(s, 'UpdateNodeTimers(InterfaceManager_GetSingleton());',
                 'InterfaceManager_GetSingleton()->UpdateAllTimers();')
        s = edit(s, 'void __cdecl InterfaceManager_ClearTimer(int);\n', '')
        s = edit(s, 'void __cdecl Interface_ClearTimer(int apPointer)',
                 'void __cdecl Interface_ClearTimer(void* apPointer)')
        return WRAPPERS + edit(s, 'InterfaceManager_ClearTimer(apPointer);',
                               'InterfaceManager::ClearTimer(apPointer);')
    if path == UI + 'menumanager_rtti2_variant.cpp':
        s = edit(s, 'void InterfaceManager_NewTimer(Tile* apIndex, float afSecs);\n', '')
        return MANAGER + edit(s, 'InterfaceManager_NewTimer(((Tile*)pMenu->GetMenu()), ',
                              '::InterfaceManager::NewTimer(pMenu->GetMenu(), ', 5)
    if path == 'src/staging/blk_00700000_od.cpp':
        s = block(s, 'struct ListNode7164\n', 'class FUN_0071f930\n', '')
        s = edit(s, 'float __cdecl InterfaceManager_GetMenuFade(MenuActor*);\n', '')
        return MANAGER + edit(s, 'InterfaceManager_GetMenuFade(actor);',
                              '::InterfaceManager::GetTimerPercent(actor);')
    if path != UI + 'interfacemanager.cpp':
        return s

    s = block(s, "// Initialises the object's fields: clears offsets 0x0, 0xc and 0x10",
              'void __fastcall ResetEntries(void*);', IMPLEMENTATION)
    s = block(s, 'struct Node_007165d0\n', 'struct AI_\n', '')
    s = block(s, 'namespace fnv_00716320 {', 'namespace fnv_00716730 {', '')
    s = block(s, 'class Obj0070a8a0\n', 'void* __stdcall TESMain_GetMenuRoot(', '')
    # These four PC calls go to 00825C00 (last time), not the delta getter.
    s = edit(s, 'extern AnimIdle g_timeGlobal;\n', '')
    s = edit(s, 'g_timeGlobal.GetSection()', '::g_timeGlobal.GetTime()', 4)
    s = edit(s, 'Obj0070a8a0* m_164;', '::InterfaceManager::Timer* m_164;')
    s = edit(s, 'm_164 = new Obj0070a8a0;', 'm_164 = new ::InterfaceManager::Timer;')
    s = edit(s, 'm_164->m_pSelf = m_164;', 'm_164->previous = m_164;')
    ctor = 'InterfaceManagerCtorView_0070a130::InterfaceManagerCtorView_0070a130()'
    s = edit(s, ctor, 'static_assert(offsetof(InterfaceManagerCtorView_0070a130, m_164) == 0x164);\n' + ctor)
    s = edit(s, 'void __fastcall UpdateNodeTimers(InterfaceManager*);\n', '')
    s = edit(s, 'UpdateNodeTimers((InterfaceManager*)this);',
             'reinterpret_cast<::InterfaceManager*>(this)->UpdateAllTimers();')
    s = edit(s, '    void InterfaceManager_FreeTimerList();\n', '')
    s = edit(s, '    InterfaceManager_FreeTimerList();',
             '    reinterpret_cast<::InterfaceManager*>(this)->FreeTimerList();')
    following = '\n    int unk168;\n    int unk16c;\n    int unk170;\n    OwnedUIObject* object174;'
    s = edit(s, '    int unk164;' + following, '    ::InterfaceManager::Timer* unk164;' + following)
    dtor = '// Destructor: deletes owned objects, releases smart pointers, resets globals'
    return edit(s, dtor, 'static_assert(offsetof(FUN_0070a920, unk164) == 0x164);\n' + dtor)
