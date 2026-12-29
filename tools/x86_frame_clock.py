"""Verified Win32 reads of the shared 011F6394 game clock."""
from x86_doors import block, edit


def frame_clock(text, path):
    if path == 'src/bscore/bstimer.cpp':
        # 011F6394 is the same 32-byte record used by the recipe menu.
        # PC 00AA4DB0/00AA4E40 use distinct current, target and step slots;
        # 0093E750 saves the target in the third slot for 0093E840.
        text = edit(text, 'extern float DAT_011ac3a0;\nextern float DAT_011ac3a4;\n', '', 2)
        text = edit(text, 'extern float DAT_011ac3ac;\n', '')
        return '''#include "GameTimerRecordGlobals.h"
static_assert(sizeof(GameTimerRecord) == 0x20);
GameTimerRecord g_timeGlobal;
float DAT_011ac3a0 = 1.0f;
float DAT_011ac3a4 = 1.0f;
float DAT_011ac3a8 = 1.0f;
float DAT_011ac3ac = 0.1f;
''' + text
    if path == 'src/fallout/interface/menus/recipemenu.cpp':
        return edit(text, '\nGameTimerRecord g_timeGlobal;\n', '\n')
    if path == 'src/bsmenu/xuserinterface.cpp':
        # 0086A5C9 / 0086A804: these are the exact same pause and resume
        # operations as activation. The early no-dialog return skips both.
        text = block(text, 'struct LockObj\n', 'struct SettingStr\n', '')
        text = edit(text, 'extern LockObj DAT_011f6394;\n', '')
        text = edit(text, 'extern unsigned char DAT_011a3015;', 'unsigned char DAT_011a3015 = 1;')
        text = edit(text, 'DAT_011f6394.Lock();', '::g_timeGlobal.BSTimer_Disable();')
        text = edit(text, 'DAT_011f6394.Unlock();', '::g_timeGlobal.Enable();')
    elif path == 'src/fallout/misc/main.cpp':
        text = edit(text, 'struct TimeGlobal\n{\n};\nextern TimeGlobal g_timeGlobal;\n'
                    'HotkeyWheelDisplay* Controls_GetInstance();', 'HotkeyWheelDisplay* Controls_GetInstance();')
        text = edit(text, 'void __fastcall BSTimer_Disable(TimeGlobal*);\n', '')
        text = edit(text, '((GameTimerRecord*)&g_timeGlobal)->Enable();', '::g_timeGlobal.Enable();')
        text = edit(text, 'BSTimer_Disable(&g_timeGlobal);', '::g_timeGlobal.BSTimer_Disable();')
        # 0086E99E, 0086E9BC and 0086EE9E all read +0C, not 007013E0's quotient.
        text = edit(text, 'extern Service DAT_011f6394;\n', '')
        text = edit(text, 'DAT_011f6394.FUN_0084d030()', '::g_timeGlobal.fDelta', 3)
        # Hotkeys (0086F3A8) and swap (008700D2) use delta divided by
        # the current multiplier. Neither uses fDeltaUnmodified at +10.
        text = edit(text, 'struct TimeGlobal\n{\n    float GetSecondsPassed();\n};\n', '')
        text = edit(text, 'extern TimeGlobal g_timeGlobal;\nHotkeyWheelDisplay* __cdecl Controls_GetInstance();',
                    'HotkeyWheelDisplay* __cdecl Controls_GetInstance();')
        text = edit(text, 'g_timeGlobal.GetSecondsPassed()', '::g_timeGlobal.GetRealTimeSeconds()')
        text = edit(text, 'extern Frame86 DAT_011f6394;\n', '')
        text = edit(text, 'DAT_011f6394.FUN_007013e0()', '::g_timeGlobal.GetRealTimeSeconds()')
        text = edit(text, 'DAT_011f6394.BSTimer_ClampAt(', '::g_timeGlobal.ClampAt(', 2)
        return text
    elif path == 'src/fallout_shared/bgsdestructibleobjectform_decls.h':
        return block(text, 'class TimeGlobal\n', 'extern Setting g_011c3ea4;', '')
    elif path == 'src/fallout_shared/bgsdestructibleobjectform.cpp':
        text = edit(text, 'g_timeGlobal.FUN_0084d030()', '::g_timeGlobal.fDelta')
    elif path == 'src/fallout_shared/tes.cpp':
        text = edit(text, 'struct Twin_0084d030\n{\n    float GetStoredFloatValue();\n};\n', '')
        text = edit(text, 'extern Twin_0084d030 g_timeGlobal;\n', '')
        text = edit(text, 'g_timeGlobal.GetStoredFloatValue()', '::g_timeGlobal.fDelta', 2)
    else:
        return text
    return '#include "GameTimerRecordGlobals.h"\n' + text
