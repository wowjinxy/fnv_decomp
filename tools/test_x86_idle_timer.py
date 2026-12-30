"""Drive the Win32 idle timer through tick sampling, simulation and shader callbacks."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    timer = source('src/bscore/bstimer.cpp')
    hud = source('src/fallout/interface/menus/hudmainmenu.cpp')
    main = source('src/fallout/misc/main.cpp')
    physics = source('src/staging/blk_00c60000_o2.cpp')
    check('idle_timer', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include <cmath>
#include "GameTimerRecordGlobals.h"
static unsigned ticks, slept, samples;
unsigned gm_GetTickCount() { ++samples; return ticks; }
void Sleep(unsigned long ms) { slept += ms; }
namespace FnvFrame { bool MenuMode; }
struct Flag { bool v; bool* Bool() { return &v; } } g_011dedbc;
struct Scalar {
    struct { float f; } uValue;
    float* Float() { return &uValue.f; }
} g_011c5724, g_01267b34;
namespace FnvGame { Scalar Float807; }
struct { int eMode; } DAT_011f2250;
unsigned char DAT_011dea2a;
unsigned char Main_GetSceneIsComplex() { return DAT_011dea2a; }
float DAT_011afe60, DAT_011afe64, DAT_011afe68, DAT_011afe6c, DAT_011afe70;
float DAT_012677ac, DAT_012677b0;
unsigned DAT_012677b4, DAT_012677b8;
float BSMIN(float a, float b) { return a < b ? a : b; }
float (__cdecl *DAT_011f91f0)(int);
float DAT_011f940c[4];
float DAT_011dea30;
''', timer[timer.index('static_assert(sizeof(GameTimerRecord)'):timer.index('// bscore/bstimer.cpp')],
        next(l for l in physics.splitlines() if l.startswith('bool DAT_01267b4c =')),
        method(timer, 'void GameTimerRecord::Update()'),
        method(timer, 'void GameTimerRecord::UpdateGlobalTimeMultiplier()'),
        method(hud, 'void GameTimerRecord::Update(unsigned int aiTime)'),
        method(physics, 'void __cdecl bhkWorld_SetDeltaTime('),
        method(main, 'void BSShaderManager_UpdateTimers()'),
        'namespace FrameUpdate { struct MainLoop { void TESMain_OnIdle_UpdateTimer(); };',
        method(main, 'void MainLoop::TESMain_OnIdle_UpdateTimer('), r'''
}
bool near(float a, float b) { return std::fabs(a-b) < 1.e-6f; }
int calls;
float callback(int slot)
{
    assert(calls++ == slot && DAT_012677b4 == 1 && near(DAT_011afe68, .01f));
    if (slot == 3) {
        FnvFrame::MenuMode = false;
        g_timeGlobal.fDelta = .125f;
    }
    return 1.f + slot;
}
int main()
{
    auto& t = g_timeGlobal;
    t.iFirstTime = 100;
    t.Update(100);
    assert(t.bZeroDelta && slept == 9 && t.iLastTime == 0 && near(t.fDelta, .01f));
    t.Update(109);
    assert(!t.bZeroDelta && slept == 10 && t.iLastTime == 9 && near(t.fDelta, .01f));
    t.Update(119);
    assert(slept == 10 && t.iLastTime == 19);
    DAT_011ac3a0 = 2;
    t.Update(300);
    assert(t.iLastTime == 200 && near(t.fDeltaUnmodified, .166f) && near(t.fDelta, .332f));
    t.cDisableCounter = 1;
    t.Update(310);
    assert(t.fDelta == 0 && near(t.fDeltaUnmodified, .166f) && t.iLastTime == 200);
    t = {};
    t.iLastTime = 0xfffffff6;
    t.Update(2);
    assert(t.iLastTime == 2 && near(t.fDeltaUnmodified, .012f) && slept == 10);
    t.fClamp = 3.5f;
    t.Update(99);
    assert(t.iLastTime == 5 && t.fClampRemainder == .5f && near(t.fDelta, .007f));
    t.Update(100);
    assert(t.iLastTime == 9 && !t.fClampRemainder && slept == 10);

    FrameUpdate::MainLoop loop;
    t = {};
    ticks = 10;
    DAT_011ac3a0 = 1;
    DAT_011ac3a4 = 1.05f;
    *g_01267b34.Float() = .04f;
    *g_011c5724.Float() = .5f;
    *FnvGame::Float807.Float() = 6;
    g_011dedbc.v = FnvFrame::MenuMode = true;
    DAT_011f2250.eMode = 4;
    DAT_011f91f0 = callback;
    loop.TESMain_OnIdle_UpdateTimer();
    assert(t.bUseGlobalTimeMultiplierTarget && DAT_011ac3a0 == 1 && DAT_011afe60 == 6);
    assert(samples == 1 && calls == 4 && DAT_011dea30 == .0625f);
    for (int i = 0; i != 4; ++i) assert(DAT_011f940c[i] == i + 1);
    DAT_011f91f0 = nullptr;
    DAT_011f2250.eMode = 3;
    g_011dedbc.v = false;
    ticks += 10;
    loop.TESMain_OnIdle_UpdateTimer();
    assert(!t.bUseGlobalTimeMultiplierTarget && DAT_011ac3a0 == 1.05f);
    assert(!DAT_012677b4 && near(DAT_012677b0, .0105f) && near(DAT_011dea30, .00525f));
    for (float x : DAT_011f940c) assert(!x);
    FnvFrame::MenuMode = true;
    DAT_011dea2a = 2;
    ticks += 150;
    loop.TESMain_OnIdle_UpdateTimer();
    assert(!DAT_011dea30 && DAT_012677b4 == 1 && samples == 3);
    DAT_011dea2a = 0;
    ticks += 150;
    loop.TESMain_OnIdle_UpdateTimer();
    assert(DAT_012677b4 == 3 && samples == 4);
}
''']), ('include/GameTimerRecord.h', 'include/GameTimerRecordGlobals.h'))


if __name__ == '__main__':
    run()
