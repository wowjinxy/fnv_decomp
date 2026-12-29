"""Win32 live viewport: renderer, screen extents and camera copy behavior."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_viewport import DATA


def run():
    renderer = source('src/fallout_shared/renderer.cpp')
    interface = source('src/fallout/interface/interfacemanager.cpp')
    camera = source('src/gamebryo2.2/corelibs/nimain/nicamera.cpp')
    main = source('src/fallout/misc/main.cpp')
    hud = source('src/fallout/interface/menus/hudmainmenu.cpp')
    start = renderer.index('        float rf = (float)(((double)(unsigned int)::DAT_01189480')
    adjust = renderer[start:renderer.index('        DAT_011f9430 =', start)]
    start = interface.index('            kViewportb.X = ')
    project = interface[start:interface.index('            Renderer::GetSingleton()', start)]
    assert main.count('FnvStartup::WorldScene()->GetCamera()->FUN_00712e60(FnvStartup::WorldDisplayPort);') == 4
    assert 'camera->FUN_00712e60(FnvStartup::WorldDisplayPort);' in main
    check('viewport', '\n'.join([
        '#include <cassert>\n#include <cstddef>\n#include "fnv_win32_viewport.h"',
        DATA, FIXTURE, method(camera, 'void NiCamera::FUN_00712e60('),
        method(main, 'struct Rect\n{') + ';',
        method(hud, 'struct CamRect\n{') + ';',
        'void adjust() {', adjust, '}',
        'Pixels project(unsigned uiWidth, unsigned uiHeighth) { Pixels kViewportb{};',
        project, 'return kViewportb; }',
        TEST,
    ]))


FIXTURE = r'''
struct NiCamera {
    unsigned before[64];
    NiRect<float> m_kPort;
    unsigned after;
    void FUN_00712e60(const NiRect<float>&);
};
static_assert(offsetof(NiCamera, m_kPort) == 0x100);
struct Pixels { unsigned X, Width, Y, Height; };
unsigned DAT_01189480;
struct Setting { int height; int* Int() { return &height; } } g_011c718c;
'''

TEST = r'''
int main() {
    using namespace FnvStartup;
    auto full = project(1920, 1080);
    assert(!full.X && !full.Y && full.Width == 1920 && full.Height == 1080);
    DAT_01189480 = 1024;
    g_011c718c.height = 768;
    adjust();
    auto crop = project(1280, 1024);
    assert(!crop.X && crop.Width == 1280 && crop.Y == 128 && crop.Height == 768);
    WorldDisplayPort = {0.25f, 0.75f, 0.875f, 0.125f};
    auto rect = DisplayPortAs<Rect>();
    auto hud = DisplayPortAs<CamRect>();
    assert(rect.left == .25f && rect.right == .75f && rect.top == .875f && rect.bottom == .125f);
    assert(hud.l == rect.left && hud.r == rect.right && hud.t == rect.top && hud.b == rect.bottom);
    NiCamera camera{};
    camera.before[63] = 0x12345678;
    camera.after = 0x87654321;
    camera.FUN_00712e60(WorldDisplayPort);
    g_011c718c.height = 1024;
    adjust();
    auto& p = camera.m_kPort;
    assert(p.m_fMinimumU == .25f && p.m_fMaximumU == .75f);
    assert(p.m_fMinimumV == .875f && p.m_fMaximumV == .125f);
    camera.FUN_00712e60(WorldDisplayPort);
    assert(!p.m_fMinimumU && p.m_fMaximumU == 1 && p.m_fMinimumV == 1 && !p.m_fMaximumV);
    assert(camera.before[63] == 0x12345678 && camera.after == 0x87654321);
}
'''


if __name__ == '__main__':
    run()
