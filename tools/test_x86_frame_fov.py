"""Exercise Win32 camera gating and the actual shader scale in separate units."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_frame_fov import FRAME, SHADER, GETTER, INTERFACE


def run():
    main, shader, interface = map(source, (FRAME, SHADER, INTERFACE))
    idle = method(main, 'void MainLoop::Main_OnIdle()')
    end = idle.index('    ::g_processLists.kUpdateLock.Lock(0);')
    start = idle.rindex('    if (!FnvFrame::MenuMode && !paused)', 0, end)
    checks = (method(main, 'bool TES::CellTestRunning2()') + '\nnamespace FnvStartup {\n'
              + method(main, 'bool CellTestRunning(const void* world)') + '\n}\n')
    check('frame_distance', DISTANCE + checks + STEP + idle[start:end] + ORDER)
    start = main.index('    if (::DAT_011f2250.eMode != 4)', main.index('void MainLoop::Main_OnIdle()'))
    end = main.index('    void* replacement5', start)
    check('frame_fov', SHARED + TEST + main[start:end] + CASES, companions=[
        SHARED + method(interface, GETTER),
        '\n'.join([SHARED, *(l for l in shader.splitlines() if l.startswith((
            'extern const double DAT_01023128 =', 'extern const double DAT_010ad6d8 =',
            'float DAT_011adcc8 ='))), method(shader, 'void BSShaderManager::SetFOV(')])
    ])


DISTANCE = r'''
#include <cassert>
static int order;
namespace FnvFrame { bool MenuMode; }
struct Timer { float fDelta; } g_timeGlobal;
struct TES {
    char prefix[0x51];
    bool bRunningCellTests, bRunningCellTests2;
    bool CellTestRunning2();
} cell, *g_TES = &cell;
struct Service {
    void TES_TestAllCells(int value) {
        assert(this == reinterpret_cast<Service*>(g_TES) && !order && !value);
        order = 1;
    }
};
'''
STEP = r'''
struct Scene {
    virtual void SetViewDistanceBasedOnFrameRate(float dt) {
        assert(order == int(cell.bRunningCellTests && !cell.bRunningCellTests2) && dt == 0.25f);
        order = 2;
        g_timeGlobal.fDelta = 0.5f;
    }
} scene;
namespace FnvStartup { Scene* WorldScene() { return &scene; } }
namespace FnvTime { void Update(float dt) { assert(order == 2 && dt == 0.5f); order = 3; } }
struct Setting { int value; int* Int() { return &value; } } g_011c3ea4;
namespace FnvAI { void RunAnimations() { assert(order == 3); order = 4; } }
void run(bool paused) {
'''

ORDER = r'''
}
int main() {
    for (int state = 0; state != 32; ++state) {
        order = 0;
        g_timeGlobal.fDelta = 0.25f;
        FnvFrame::MenuMode = state & 1;
        g_011c3ea4.value = (state >> 2) & 1;
        cell.bRunningCellTests = state & 8;
        cell.bRunningCellTests2 = state & 16;
        assert(FnvStartup::CellTestRunning(g_TES) == bool(state & 24));
        assert(cell.CellTestRunning2() == bool(state & 16));
        run(state & 2);
        assert(order == ((state & 3) ? 0 : 3 + g_011c3ea4.value));
    }
}
'''

SHARED = r'''
#include <cassert>
#include <cmath>
struct PlayerCharacter { char prefix[0x670]; float worldFOV; };
float __fastcall PlayerCharacter_GetWorldFOV(PlayerCharacter*);
struct BSShaderManager { static void SetFOV(float); };
extern float DAT_011adcc8;
extern const double DAT_01023128, DAT_010ad6d8;
'''

TEST = r'''
PlayerCharacter player{}, nextPlayer{}, *_g_thePlayer = &player;
struct { int eMode; } DAT_011f2250;
struct Scene {
    int count = 0;
    float last = 0.f;
    int camera;
    void SetCameraFOV(float f, bool force, void* overrideCamera, bool lod) {
        assert(!force && !overrideCamera && lod);
        last = f;
        ++count;
        _g_thePlayer = &nextPlayer;
    }
    int* GetCamera() { return &camera; }
} scene;
namespace FnvStartup { Scene* WorldScene() { return &scene; } }
static void* frame() {
'''

CASES = r'''
    return sceneB;
}
static void expect(float degrees) {
    const double rad = std::acos(-1.0)/360;
    assert(std::fabs(DAT_011adcc8 - std::tan(degrees*rad)/std::tan(75*rad)) < 2e-6);
}
int main() {
    assert(DAT_011adcc8 == 1.0f);
    assert(DAT_01023128 == 0x1.1df46ap-6 && DAT_010ad6d8 == 0x1.4f1a6cp-1);
    player.worldFOV = 60;
    nextPlayer.worldFOV = 105;
    DAT_011f2250.eMode = 4;
    assert(frame() == &scene.camera && !scene.count);
    expect(60);
    DAT_011f2250.eMode = 3;
    assert(frame() == &scene.camera && scene.count == 1 && scene.last == 60);
    expect(105);
    nextPlayer.worldFOV = 75;
    DAT_011f2250.eMode = 5;
    assert(frame() == &scene.camera && scene.count == 2 && scene.last == 75);
    expect(75);
    BSShaderManager::SetFOV(0);
    expect(0);
}
'''

if __name__ == '__main__':
    run()
