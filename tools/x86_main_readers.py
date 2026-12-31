"""Verified Win32 readers of Main (011dea0c) and Controls (011f35cc)."""
from x86_doors import edit

MENU = 'src/fallout/interface/menus/'
INTERFACE = 'src/fallout/interface/interfacemanager.cpp'
MOVIE = 'src/fallout/misc/bgsmovieplayer.cpp'
VATS = 'src/gamebryo2.2/corelibs/nianimation/nipoint3interpolator'
CONTROLS = {
    'src/fallout/ai/camerashake.cpp': 1,
    'src/fallout/interface/interface.cpp': 1,
    INTERFACE: 22,
    MENU + 'caravanmenu.cpp': 3,
    MENU + 'inventorymenu.cpp': 4,
    MENU + 'lovetestermenu.cpp': 1,
    MENU + 'mapmenu.cpp': 2,
    MENU + 'vatsmenu.cpp': 1,
    MOVIE: 1,
    'src/staging/blk_00700000_od.cpp': 4,
}
MAIN = 'FnvStartup::MainInstance()'
THREAD = f'FnvStartup::MainThread({MAIN})'


def controls(view):
    # 00877720 ignores ECX and just calls 007fdf30. Preserve each caller's
    # local input view and method dispatch; there is no second owner here.
    return f'reinterpret_cast<{view}*>(FnvInput::Instance())'


def main_readers(text, path):
    if path == VATS + '_create.h':
        return edit(text, 'void Controls_ClearUserAction();', 'void Controls_ClearUserAction(int action);')
    input_header = '#include "fnv_native_controls.h"\n'
    main_header = '#include "fnv_startup_state.h"\n'
    if path in CONTROLS:
        text = edit(text, 'g_osGlobals->Main_GetControls()', controls('InputManager'), CONTROLS[path])
        if path == MENU + 'caravanmenu.cpp':
            for owner, view in (('CMOSGlobals', 'CMInput'), ('E_OSGlobals', 'E_Input')):
                text = edit(text, f'(({owner}*)g_osGlobals)->Main_GetControls()', controls(view), 2)
        if path == INTERFACE:
            text = main_header + edit(text, '((TileModelsUpdateDetail::ThreadOwner*)g_osGlobals)->TESMain_GetThread()', THREAD)
        if path == MOVIE:
            text = main_header + edit(text, 'if (g_osGlobals)\n        return g_osGlobals->GetUptimeMilliseconds();',
                                      'if (const void* main = FnvStartup::MainInstance())\n'
                                      '        return FnvStartup::MainThread(main);')
        text = input_header + text
    elif path == VATS + '.cpp':
        # 009c702d pushes action six before the no-argument getter. The
        # following 00a25410 consumes it (ret 4).
        text = input_header + edit(text, 'g_osGlobals->Main_GetControls(6)->Controls_ClearUserAction();',
                                  controls('InputManager') + '->Controls_ClearUserAction(6);')
    elif path == MENU + 'creditsmenu.cpp':
        text = input_header + edit(text, 'g_osGlobals->GetInputManager()', controls('InputManager'))
    elif path == 'src/bssystem/filefinder.cpp':
        text = edit(text, 'void* __fastcall GetLoadingStatusWindow(OSGlobals* globals);\n', '')
        text = main_header + edit(text, 'GetLoadingStatusWindow(g_osGlobals)', f'FnvStartup::MainWindow({MAIN})')
    elif path == 'src/fallout_shared/tesfile.cpp':
        text = main_header + edit(text, 'g_osGlobals->GetUptimeMilliseconds()', THREAD)
    elif path == MENU + 'loadingmenu.cpp':
        for view in ('reinterpret_cast<DurationData*>(g_osGlobals)', '((fnv_007890e0::OSGlobalsH*)g_osGlobals)',
                     '((fnv_00788ab0::S00788ab0_OSQuery*)g_osGlobals)'):
            text = edit(text, view + '->Main_GameReset()', f'FnvStartup::MainWillReset({MAIN})')
        text = main_header + text
    elif path == MENU + 'startmenu_rtm_variant.cpp':
        text = main_header + edit(text, '((MainMenuResetAccess*)g_osGlobals)->kMainMenuFromIngameMenuRetnAddr();',
                                  f'FnvStartup::RequestMainMenu({MAIN});')
    elif path == 'src/fallout/misc/saveload/bgssaveloadmanager.cpp':
        # 00850760 / 00850d60 pass the same receiver to four distinct
        # callees. Retain those calls, including the empty PC 00483710.
        for view, count in (('Main', 3), ('ActorMover', 1)):
            text = edit(text, f'reinterpret_cast<{view}*>(g_osGlobals)', f'reinterpret_cast<{view}*>({MAIN})', count)
        text = main_header + text
    else:
        return text
    return text.replace('extern OSGlobals* g_osGlobals;\n', '')
