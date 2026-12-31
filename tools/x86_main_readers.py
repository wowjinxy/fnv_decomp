"""Verified Win32 readers of Main (011dea0c) and Controls (011f35cc)."""
from x86_doors import block, edit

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
    if path == 'src/fallout/misc/main.cpp':
        return main_loop(text)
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


def main_loop(text):
    # 0086F390: 0044DDC0 is a 32-bit read at +8 here (VATS mode),
    # not the unrelated window handle returned by the same PC instructions.
    start = text.index('namespace fnv_0086f390 {')
    end = text.index('}  // namespace fnv_0086f390', start)
    poll = text[start:end]
    poll = block(poll, 'bool __fastcall PlayerCheck_007d1360(', 'struct FUN_0086f390_shell', '')
    poll = block(poll, 'using ::PlayerCharacter;', '// @fnv 0x0086f390', '''using ::HotkeyWheelDisplay;
void __fastcall UpdateHotkeys_00a257c0(HotkeyWheelDisplay*, float);
''')
    poll = edit(poll, 'UpdateHotkeys_00a257c0(Controls_GetInstance(), ::g_timeGlobal.GetRealTimeSeconds());',
                '''const float elapsed = ::g_timeGlobal.GetRealTimeSeconds();
    UpdateHotkeys_00a257c0(reinterpret_cast<HotkeyWheelDisplay*>(FnvInput::Instance()), elapsed);''')
    poll = edit(poll, '!pPlayer->HasHealth(false)', '!::_g_thePlayer->HasHealth(false)')
    # 007D1360 is strictly positive. Negate the comparison rather than
    # replacing it with <= so unordered values follow the same branch.
    poll = edit(poll, 'ReferenceFlags(&DAT_011f2250) == 4 && !PlayerCheck_007d1360(pPlayer)',
                '::DAT_011f2250.eMode == 4 && !(::_g_thePlayer->fVATSTimer > 0.0f)')
    poll = edit(poll, 'MainInterfaceView::IsMenuActive((MainInterfaceView::enumMenus)0x3e9, 0)',
                '::Interface_IsMenuIDVisible(0x3e9, 0)')
    text = text[:start] + '''#include "fnv_win32_vats_state.h"
extern PlayerCharacter* _g_thePlayer;
static_assert(offsetof(PlayerCharacter, fVATSTimer) == 0xe18);
''' + poll + text[end:]

    # Begin on the actual receiver. After teardown re-read Main for each
    # write, like 008776b0 and 008776c0, rather than retaining the old this.
    start = text.index('namespace fnv_008774a0 {')
    end = text.index('}  // namespace fnv_008774a0', start)
    reset = text[start:end]
    reset = block(reset, 'struct FUN_007d6bd0_save\n', 'struct FUN_00ad8780_audio', '')
    reset = edit(reset, 'extern FUN_007d6bd0_save* DAT_011ddf38;\n', '')
    reset = block(reset, '    bool TESRegionData_GetOverride();', '    void Main_PerformGameReset(', '')
    reset = edit(reset, 'extern FUN_008774a0_shell* DAT_011dea0c;\n', '')
    reset = edit(reset, 'bool bState = TESRegionData_GetOverride();', 'bool bState = FnvStartup::MainActivationFlag(this);')
    reset = edit(reset, 'FUN_004f15a0(0);', 'FnvStartup::SetMainActivationFlag(this, false);')
    reset = edit(reset, 'DAT_011ddf38->BGSSaveLoadGame_SetGlobalAllowChanges(',
                 '::g_BGSSaveLoadGame->SetGlobalAllowChanges(', 2)
    reset = edit(reset, 'DAT_011ddf38->RevertAllChanges();', '::g_BGSSaveLoadGame->RevertAllChanges();')
    reset = edit(reset, 'DAT_011dea0c->FUN_008776e0();', f'FnvStartup::ClearMainResetFlags({MAIN});')
    reset = edit(reset, 'DAT_011dea0c->FUN_004f15a0(bState);', f'FnvStartup::SetMainActivationFlag({MAIN}, bState);')
    return text[:start] + '''#include "BGSSaveLoadGame.h"
extern BGSSaveLoadGame* g_BGSSaveLoadGame;
static_assert(offsetof(BGSSaveLoadGame, iGlobalFlags) == 0x244);
''' + reset + text[end:]
