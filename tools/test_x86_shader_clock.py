"""Win32 PC shader callback, menu guard and four cached timer slots."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    ui = source('src/fallout/interface/interface.cpp')
    clock = source('src/staging/blk_00860000_od.cpp')
    check('shader_clock', r'''
#include <cassert>
#include "fnv_win32_shader_clock.h"
#include "GameTimerRecordGlobals.h"
GameTimerRecord g_timeGlobal;
namespace FnvTime { float Hour() { return 12.25f; } }
struct InterfaceManager {
    bool bStateFlag0;
    unsigned uiCurrentMode;
    bool IsInMenuMode();
};
static InterfaceManager* manager;
static unsigned calls;
InterfaceManager* InterfaceManager_GetSingleton() { ++calls; return manager; }
ShaderClock DAT_011f91f0;
float DAT_011f940c[4];
''' + '\n'.join([
        method(ui, 'bool InterfaceManager::IsInMenuMode()'),
        method(ui, 'bool Interface_IsInMenuMode()\n{'),
        method(source('src/fallout_shared/animation.cpp'), 'unsigned int GameTimerRecord::GetTime()'),
        method(clock, 'void BSShaderManager_SetTimerFunc(ShaderClock fn)'),
        method(clock, 'float BSShaderManager_CalculateTime(int aiMode)'),
        method(source('src/fallout/misc/main.cpp'), 'void BSShaderManager_UpdateTimers()\n{'),
    ]) + r'''
void sample(unsigned expectedCalls, bool inMenu)
{
    calls = 0;
    BSShaderManager_UpdateTimers();
    assert(calls == expectedCalls);
    assert(DAT_011f940c[0] == 44100.f);
    assert(DAT_011f940c[1] == (inMenu ? 0.f : .125f));
    assert(DAT_011f940c[2] == (inMenu ? 0.f : float(0xffffffffu / 1000.0)));
    assert(DAT_011f940c[3] == .125f);
}

int main()
{
    g_timeGlobal.fDelta = .125f;
    g_timeGlobal.fDeltaUnmodified = 4.f;
    g_timeGlobal.iLastTime = 0xffffffffu;
    BSShaderManager_SetTimerFunc(BSShaderManager_CalculateTime);
    assert(DAT_011f91f0(-1) == 0 && DAT_011f91f0(4) == 0 && !calls);
    sample(2, false);
    InterfaceManager ui{false, 2};
    manager = &ui;
    sample(4, false);
    ui.bStateFlag0 = true;
    sample(6, true);
    ui.uiCurrentMode = 1;
    sample(6, false);
    g_timeGlobal.iLastTime = 1250;
    assert(DAT_011f91f0(2) == 1.25f);
    BSShaderManager_SetTimerFunc(nullptr);
    calls = 0;
    BSShaderManager_UpdateTimers();
    for (float value : DAT_011f940c) assert(value == 0);
    assert(!calls);
}
''')


if __name__ == '__main__':
    run()
