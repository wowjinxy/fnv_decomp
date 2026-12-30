"""Exercise the separate Win32 per-frame step and accumulated cell clock across translation units."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    main = source('src/fallout/misc/main.cpp')
    world = source('src/fallout_shared/tes.cpp')
    getter = source('src/staging/blk_00440000_od.cpp')
    header = '#include "fnv_win32_animation_clocks.h"'
    assert all(header in unit for unit in (main, world, getter))
    frame = '\n'.join([header, next(l for l in main.splitlines() if l.startswith('float DAT_011dea30 =')), r'''
namespace FnvFrame { bool MenuMode; }
struct Timer {
    float fDelta;
    void SetVersion(int) {}
    void Update() {}
    float GetStoredFloatValue() { return fDelta; }
} g_timeGlobal;
using BGSLoadFormBuffer = Timer;
using GameTimerRecord = Timer;
using Twin_0084d030 = Timer;
struct Flag { int v; int* GetLifeStateControlFlag() { return &v; } } g_011dedbc;
struct Scalar { float v; float* Float() { return &v; } } g_011c5724;
namespace FnvGame { Scalar Float807; }
float DAT_011afe60;
int DAT_011f2250;
int ReferenceFlags(int*) { return 4; }
void FUN_00aa4e40() {}
bool Main_GetSceneIsComplex() { return false; }
void bhkWorld_SetDeltaTime(float, bool, bool) {}
void BSShaderManager_UpdateTimers() {}
struct Mover { void TESMain_OnIdle_UpdateTimer(); };
''', method(main, 'void Mover::TESMain_OnIdle_UpdateTimer('), r'''
void advance(float dt, bool menu) {
    FnvFrame::MenuMode = menu;
    g_timeGlobal.fDelta = dt;
    g_011c5724.v = 0.5f;
    Mover().TESMain_OnIdle_UpdateTimer();
}
'''])
    check('animation_clocks', '\n'.join([header, next(l for l in world.splitlines() if l.startswith('float DAT_011c3c08 =')), r'''
#include <cassert>
void advance(float, bool);
float __cdecl Main_QFrameAnimTime();
static struct Setting {
    int i = 0; float f = 1;
    int* Int() { return &i; }
    float* Float() { return &f; }
} g_011c3ea4, g_011c5724;
static struct { float fDelta; } g_timeGlobal;
struct Sky {
    float fWindSpeed = 2, fWindAngle = 1;
    float GetFieldCC() { return fWindSpeed; }
    void Update(float) { assert(false); }
} sky;
struct Zt5Cell {
    float last;
    void TESObjectCELL_UpdateManagedNodes(float time, bool mode) {
        assert(!mode && time == DAT_011c3c08); last = time;
    }
} cell;
struct Grid {
    float last;
    void UpdateManagedNodes(float time) { assert(time == DAT_011c3c08); last = time; }
} grid;
struct World { Zt5Cell* pInteriorCell; Sky* pSky; Grid* pGridCellA; } w{&cell,&sky,&grid}, *g_TES = &w;
namespace FnvAI {
    struct WorldUpdateGuard {};
    void UpdateCellAnimations(float);
    void UpdateCellMainThread() { assert(false); }
}
struct TaskQueueInterface {
    static TaskQueueInterface* GetInstance() { return nullptr; }
    void QueueParallelTaskProcessing() { assert(false); }
};
struct Listener { void ProcessRequests() {} } listener;
Listener* FOCollisionListener_GetSingleton() { return &listener; }
namespace DialogH { bool IsInDialog() { return false; } }
struct ProcessLists { char prefix[0x70]; } g_processLists;
static int projectiles;
void ProcessLists_PostProcessProjectiles(char* self) {
    assert(self == reinterpret_cast<char*>(&g_processLists));
    ++projectiles;
}
static int calls;
void BSWindModifier_SetWind(float s,float a) {
    assert(s == (w.pInteriorCell ? 0 : sky.fWindSpeed));
    assert(a == (w.pInteriorCell ? 0 : sky.fWindAngle));
    ++calls;
}
void bhkWindListener_SetWind(float s,float a) { BSWindModifier_SetWind(s,a); }
''', method(world, 'void FnvAI::UpdateCellAnimations('), r'''
int main() {
    assert(Main_QFrameAnimTime()==0 && DAT_011c3c08==0);
    advance(0.5f, false);
    assert(Main_QFrameAnimTime()==0.25f && DAT_011c3c08==0);
    FnvAI::UpdateCellAnimations(Main_QFrameAnimTime());
    assert(cell.last==0.25f);
    advance(7, true);
    assert(Main_QFrameAnimTime()==0 && DAT_011c3c08==0.25f);
    w.pInteriorCell=nullptr;
    advance(1, false);
    FnvAI::UpdateCellAnimations(Main_QFrameAnimTime());
    assert(grid.last==0.75f && cell.last==0.25f && calls==4);
    assert(Main_QFrameAnimTime()==0.5f && DAT_011c3c08==0.75f);
    sky.fWindAngle = -0.75f;
    FnvAI::UpdateCellAnimations(0);
    assert(calls == 6 && grid.last == 0.75f && projectiles == 3);
}
''']), companions=[frame, header + '\n' + method(getter, 'float __cdecl Main_QFrameAnimTime(')])


if __name__ == '__main__':
    run()
