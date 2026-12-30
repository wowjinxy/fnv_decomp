"""Run Win32 activation and dialog timer paths without opening a real window."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    ui = source('src/bsmenu/xuserinterface.cpp')
    main = source('src/fallout/misc/main.cpp')
    timer = source('src/bscore/bstimer.cpp')
    context = source('src/staging/blk_00860000_od.cpp')
    check('frame_clock', r'''
#include <cassert>
#include "GameTimerRecordGlobals.h"
''' + timer[timer.index('static_assert(sizeof(GameTimerRecord)'):timer.index('// bscore/bstimer.cpp')] + r'''
static unsigned ticks, samples, boxes, menus;
unsigned GetTickCount() { ++samples; return ticks; }
struct Flag {
    bool value;
    bool* Bool() { return &value; }
    bool GetBoolValue() { return value; }
} g_011deed8, g_011deb3c;
struct FUN_00871c90_shell {
    bool active;
    void TESMain_SetActive(bool);
} window;
namespace FnvInput {
    unsigned resets;
    void ResetOnActivation() { ++resets; }
    bool Instance() { return true; }
    bool MouseNonExclusive() { return true; }
    void RecreateMouse(int, bool) { assert(false); }
}
namespace FnvStartup {
    void SetMainActive(FUN_00871c90_shell* w, bool active) { w->active = active; }
    auto MainInstance() { return &window; }
    int MainThread(void*) { return 1; }
    int MainWindow(void*) { return 0; }
}
namespace FnvGame {
    struct Label { const char* String() { return "button"; } };
    Label Value_011d12b4, Value_011d0cb4, Value_011d06f4;
}
int GetCurrentThreadId() { return 1; }
bool TESRenderer_GetFullScreen() { return false; }
bool TESRenderer_GetHWND() { return false; }
void MessageMenuCallback() {}
''' + next(l for l in context.splitlines() if l.startswith('int DAT_011f638c =')) + '\n' + method(
        context, 'int __cdecl MessageHandler_GetWarningContext()') + r'''
''' + next(l for l in ui.splitlines() if l.startswith('unsigned char DAT_011a3015 =')) + r'''
int MessageBoxA(int, const char*, const char*, unsigned)
{
    ++boxes;
    assert(g_timeGlobal.cDisableCounter == 2);
    assert(!DAT_011a3015);
    return 7;
}
unsigned char Interface_CreateMessageMenu(const char*, int, int, void*, int, int context, float, float,
                                         const char*, const char*, const char*, int)
{
    assert(context == 6);
    ++menus;
    assert(g_timeGlobal.cDisableCounter == 1 && !DAT_011a3015);
    ticks += 100;
    return true;
}
''' + '\n'.join([
        method(timer, 'void GameTimerRecord::Enable()'),
        method(timer, 'void GameTimerRecord::SetGlobalTimeMultiplier('),
        method(timer, 'void GameTimerRecord::UpdateGlobalTimeMultiplier()'),
        method(source('src/staging/blk_00920000_od.cpp'), 'void CopyGlobalFloat()'),
        method(source('src/fallout/interface/fadermanager.cpp'), 'float GameTimerRecord::GetRealTimeSeconds()'),
        method(main, 'void GameTimerRecord::ClampAt(unsigned int frequency)'),
        method(ui, 'void GameTimerRecord::BSTimer_Disable()'),
        method(main, 'void FUN_00871c90_shell::TESMain_SetActive(bool abEnabled)'),
        method(ui, 'int MessageBoxA_0('),
    ]) + r'''
int main()
{
    assert(DAT_011a3015 == 1);
    g_timeGlobal.iFirstTime = 995;
    g_timeGlobal.iLastTime = 998;
    ticks = 1000;
    g_011deb3c.value = true;
    assert(MessageBoxA_0("", "", 2) == 5 && MessageBoxA_0("", "", 0) == 6);
    assert(!samples && !boxes && !menus);
    g_011deb3c.value = false;
    window.TESMain_SetActive(false);
    assert(!window.active && samples == 1 && g_timeGlobal.cDisableCounter == 1);
    assert(g_timeGlobal.iFirstTime == 5 && g_timeGlobal.iLastTime == 2);
    ticks = 1800;
    assert(MessageBoxA_0("", "", 0) == 7);
    assert(DAT_011a3015 && samples == 1 && boxes == 1 && g_timeGlobal.cDisableCounter == 1);
    g_011deed8.value = true;
    window.TESMain_SetActive(false);
    assert(window.active && samples == 2 && !g_timeGlobal.cDisableCounter);
    assert(g_timeGlobal.iFirstTime == 1795 && g_timeGlobal.iLastTime == 1798);
    DAT_011f638c = 6;
    assert(MessageBoxA_0("", "", 3) == 6);
    assert(DAT_011a3015 && menus == 1 && boxes == 1 && samples == 4);
    assert(g_timeGlobal.iFirstTime == 1895 && g_timeGlobal.iLastTime == 1898);
    window.TESMain_SetActive(true);
    assert(FnvInput::resets == 3 && samples == 4 && !g_timeGlobal.cDisableCounter);
    assert(DAT_011ac3a0 == 1 && DAT_011ac3a4 == 1 && DAT_011ac3a8 == 1 && DAT_011ac3ac == .1f);
    g_timeGlobal.fDelta = .125f;
    g_timeGlobal.fDeltaUnmodified = 1.f;
    g_timeGlobal.SetGlobalTimeMultiplier(2.f, false);
    assert(g_timeGlobal.fDelta == .25f && g_timeGlobal.GetRealTimeSeconds() == .125f);
    g_timeGlobal.bUseGlobalTimeMultiplierTarget = true;
    g_timeGlobal.SetGlobalTimeMultiplier(2.125f, false);
    CopyGlobalFloat();
    assert(DAT_011ac3a8 == 2.125f && DAT_011ac3a0 == 2.f);
    g_timeGlobal.UpdateGlobalTimeMultiplier();
    assert(DAT_011ac3a0 == 2.125f);
    g_timeGlobal.SetGlobalTimeMultiplier(2.f, false);
    g_timeGlobal.UpdateGlobalTimeMultiplier();
    assert(DAT_011ac3a0 == 2.f && DAT_011ac3a8 == 2.125f);
    g_timeGlobal.SetGlobalTimeMultiplier(.5f, true);
    assert(g_timeGlobal.GetRealTimeSeconds() == .5f);
    g_timeGlobal.ClampAt(50);
    assert(g_timeGlobal.fClamp == 20.f);
    g_timeGlobal.ClampAt(0);
    assert(!g_timeGlobal.fClamp);
}
''')


if __name__ == '__main__':
    run()
