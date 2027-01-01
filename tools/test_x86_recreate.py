"""Win32 window resize, renderer retry and per-owner camera/accumulator state."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    folder = ROOT / 'tools/x64'
    body = (folder / 'fnv_win32_recreate.inl').read_text()
    setter = (folder / 'fnv_win32_renderer_accumulator.h').read_text()
    scene = (folder / 'fnv_native_scene.inl').read_text()
    assert source('src/fallout/misc/main.cpp').count('::RecreateRenderDevice();') == 1
    assert 'DAT_011c70e0' not in source('src/staging/blk_004c0000_od.cpp')
    check('renderer_resize', '\n'.join((
        PRELUDE, 'namespace FnvAccumulator {',
        method(setter, 'inline void SetRendererAccumulator('), '}',
        method(scene, 'void BSSceneGraph::UpdateCameraFOV()'),
        body[body.index('// 011C70E0'):], CASES)))


PRELUDE = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <string>
std::string trace;
struct NiRefObject {
    int refs = 1;
    void DecRefCount() { assert(refs > 0); --refs; trace += '-'; }
    void IncRefCount() { ++refs; trace += '+'; }
};
struct NiObject : NiRefObject {} oldAccum, newAccum, otherAccum;
struct NiRenderer {
    unsigned prefix[2]{};
    NiObject* m_spAccum;
    static NiRenderer* ms_pRenderer;
};
NiRenderer unrelated{{}, &otherAccum}, *NiRenderer::ms_pRenderer = &unrelated;
namespace FnvAccumulator {
    NiObject* manager = &oldAccum;
    NiObject* Get() { return manager; }
    void ClearQueries(NiObject* a) { assert(a == &oldAccum); trace += 'q'; }
}
struct NiRTTI { const NiRTTI* m_pkBaseRTTI; } onscreenType{}, derived{&onscreenType};
struct D3DPRESENT_PARAMETERS {
    unsigned BackBufferWidth, BackBufferHeight;
    unsigned rest[12];
} original{800,600,{7,8,9,10,11,12,13,14,15,16,17,18}};
struct NiDX92DBufferData {
    int pad[8];
    const NiRTTI* GetRTTI() { return &derived; }
};
struct NiDX9OnscreenBufferData : NiDX92DBufferData {
    D3DPRESENT_PARAMETERS m_kD3DPresentParams;
} target;
struct Ni2DBuffer { int pad[4]; NiDX92DBufferData* m_spRendererData; } buffer{{}, &target};
struct TargetGroup {
    Ni2DBuffer* GetBuffer_00ee84f0(int slot) { assert(!slot); return &buffer; }
} group;
int attempts, succeedOn;
struct NiDX9Renderer : NiRenderer {
    TargetGroup* pDefaultRenderTargetGroup = &group;
    bool RestoreLostDevice();
    int Recreate(unsigned, unsigned);
} renderer, *current;
NiDX9Renderer* Renderer_GetNIRenderer() { return current; }
namespace FnvDX9 { void Diagnostic(const char*) { trace += 'd'; } }
struct Setting {
    int value;
    int* Int() { return &value; }
    void ProcessAndReturnValue_0045ce80(int v) { value = v; trace += 's'; }
} g_011c73dc, g_011c718c, g_011c7654{19}, g_011c75d4{31};
bool DAT_011c70eb;
using HWND = void*;
using BOOL = int;
using DWORD = unsigned long;
struct RECT { long left,top,right,bottom; };
int outer, child;
HWND DAT_011c6fbc = &child;
constexpr HWND HWND_TOP = nullptr;
constexpr int SWP_SHOWWINDOW = 64, GWL_STYLE = -16, GCL_MENUNAME = -8;
DWORD GetClassLongA(HWND h, int key) { assert(h == &child && key == -8); return 1; }
long GetWindowLongA(HWND h, int key) { assert(h == &outer && key == -16); return 42; }
void AdjustWindowRect(RECT* r, DWORD style, BOOL menu) {
    assert(style == 42 && menu && !r->left && !r->right && !r->top && !r->bottom);
    *r = {-5,-27,5,5};
}
void SetWindowPos(HWND h, HWND after, int x, int y, int w, int height, int flags) {
    assert(h == &outer && !after && x == 31 && y == 19 && flags == 64);
    assert(w == g_011c73dc.value + 5 && height == g_011c718c.value + 27);
    trace += 'w';
}
struct Port { float left, right, top, bottom; };
struct NiCamera { char prefix[256]; Port m_kPort; } camera;
struct BSSceneGraph {
    float cameraFov = 73;
    NiCamera* GetCamera() { return &camera; }
    void UpdateCameraFOV();
    void SetCameraFOV(float v, bool force, NiCamera* c, bool flag) {
        const auto& p = camera.m_kPort;
        assert(v == 73 && force && !c && !flag);
        assert(!p.left && p.right == 1 && p.top == 1 && !p.bottom);
        trace += 'v';
    }
} scene;
namespace FnvStartup {
    constexpr Port WorldViewport{0,1,1,0};
    void* MainInstance() { return &scene; }
    HWND MainWindow(void* p) { assert(p == &scene); return &outer; }
    void StopMoviesForDeviceReset() { trace += 'm'; }
    BSSceneGraph* WorldScene() { return &scene; }
}
namespace fnv_00702330 { void Interface_Free() { trace += 'f'; } }
namespace fnv_007053f0 { void Interface_CreateMainMenu() { trace += 'M'; } }
void InterfaceSceneGraph_Destroy() { trace += 'a'; }
void Interface3DSceneGraph_Destroy() { trace += 'b'; }
void CopyStringToGlobal(const char*) { trace += '!'; }
void BSTexturePalette_RemoveAll() { trace += 'p'; }
void BSShaderManager_Reinitialize() { FnvAccumulator::manager = &newAccum; trace += 'r'; }
void TESMain_CreateMenuRootNode() { trace += 'A'; }
void CreateMenuRootNode3D() { trace += 'B'; }
struct InterfaceInterfaceView {
    static void Init(bool flag) { assert(!flag); trace += 'i'; }
    static void RefreshInterfaceState() { trace += 'u'; }
};
'''

CASES = r'''
bool NiDX9Renderer::RestoreLostDevice() {
    auto& p = target.m_kD3DPresentParams;
    assert(this == &renderer && !m_spAccum);
    trace += 'R';
    ++attempts;
    auto expected = original;
    if (attempts == 1) {
        expected.BackBufferWidth = DAT_011c70e0;
        expected.BackBufferHeight = DAT_011c70e4;
    }
    assert(!memcmp(&p,&expected,sizeof p));
    if (attempts == succeedOn) return true;
    memset(&p,0xff,sizeof p);
    return false;
}
int main() {
    DAT_011c70e0 = 640; DAT_011c70e4 = 480;
    RecreateRenderDevice();
    current = &renderer;
    DAT_011c70e0 = 0;
    RecreateRenderDevice();
    DAT_011c70e0 = 640; DAT_011c70e4 = 0;
    RecreateRenderDevice();
    assert(trace.empty());
    for (succeedOn = 1; succeedOn <= 3; ++succeedOn) {
        DAT_011c70e0 = succeedOn == 1 ? 640 : 1280;
        DAT_011c70e4 = succeedOn == 1 ? 480 : 720;
        attempts = 0;
        target.m_kD3DPresentParams = original;
        renderer.m_spAccum = nullptr;
        int result = renderer.Recreate(DAT_011c70e0, DAT_011c70e4);
        assert(result == 3 - succeedOn);
        attempts = 0;
        target.m_kD3DPresentParams = original;
        camera.m_kPort = {2,3,4,5};
        FnvAccumulator::manager = renderer.m_spAccum = &oldAccum;
        oldAccum.refs = 2; newAccum.refs = 1;
        trace.clear();
        RecreateRenderDevice();
        assert(g_011c73dc.value == DAT_011c70e0 && g_011c718c.value == DAT_011c70e4);
        assert(DAT_011c70eb == (succeedOn != 1));
        assert(trace == std::string("qssmfab-") +
               (succeedOn == 1 ? "Rw" : succeedOn == 2 ? "RdRw" : "RdRd!") + "pr+vABiuM");
        assert(renderer.m_spAccum == &newAccum && newAccum.refs == 2 && oldAccum.refs == 1);
        assert(unrelated.m_spAccum == &otherAccum && otherAccum.refs == 1);
    }
}
'''


if __name__ == '__main__':
    run()
