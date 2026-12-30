"""Bind only the verified Win32 frame, loading-menu and player calls."""
from x86_doors import edit

FRAME = 'src/fallout/misc/main.cpp'
PLAYER = 'src/fallout/ai/playercharacter.cpp'
LOADING = 'src/fallout/interface/menus/loadingmenu.cpp'
SLEEP = 'src/staging/blk_004e0000_od.cpp'
HEADER = '#include "fnv_win32_frame_services.h"\n'
UPDATE = '::LoadingMenu::UpdateLoadingScreenThread();'


def frame_services(s, path):
    if path == SLEEP:
        # PC 011C7870 is in the zero-fill tail of .data. Do not turn
        # the existing conditional clamp-and-sleep into a fixed delay.
        return HEADER + edit(s, 'extern unsigned int DAT_011c7870;', 'unsigned int DAT_011c7870 = 0;')
    if path == PLAYER:
        s = edit(s, '    void __cdecl FUN_0078cfc0();\n', '')
        return '#include "LoadingMenu.h"\n' + edit(s, '        FUN_0078cfc0();', '        ' + UPDATE)
    if path == LOADING:
        s = edit(s, 'void FUN_0078cfc0();\n', '')
        return edit(s, 'fnv_00788ab0::FUN_0078cfc0();', UPDATE)
    if path != FRAME:
        return s
    s = edit(s, 'void __cdecl FUN_0078cfc0();\n', '')
    s = edit(s, '            FUN_0078cfc0();', '            ' + UPDATE)
    s = edit(s, 'void __cdecl SleepManager_RunSleep();\n', '')
    s = edit(s, '    SleepManager_RunSleep();', '    ::SleepManager_RunSleep();')
    s = edit(s, '\nvoid __cdecl Object_DoNothing();\n', '\n')
    return HEADER + edit(s, '    Object_DoNothing();\n    ::Script_ClearOptimizations();',
                          '    ::Object_DoNothing();\n    ::Script_ClearOptimizations();')
