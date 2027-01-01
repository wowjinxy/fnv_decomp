"""E81940/E819F0: run the Win32 device bindings, state cache and library dispatch."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shader_devices import PASS, INTERFACE


def run():
    passes = source(PASS)
    shaders = source(INTERFACE)
    renderer = (ROOT / 'tools/x64/fnv_native_dx9_renderer.inl').read_text(encoding='latin1')
    code = '\n'.join([
        SETUP,
        method(passes, 'void __cdecl NiD3DPass_SetD3DRenderer('),
        method(passes, 'void NiD3DTextureStage_SetD3DRenderer('),
        method(passes, 'void NiD3DPass::SetActiveRenderer('),
        '#include "fnv_win32_shader_devices.inl"',
        method(shaders, 'void FnvShaderSystem::BindDevices('),
        method(shaders, 'void FnvShaderSystem::AttachLibraries('),
        method(shaders, 'void FnvShaderSystem::DetachPass('),
        method(shaders, 'void FnvShaderSystem::DetachDevices('),
        method(shaders, 'int NiD3DShaderInterface_ShutdownShaderSystem()'),
        method(renderer, 'bool NiDX9Renderer::BindShaderMaterialLibraries()'),
        TEST,
    ])
    check('shader_system', code)


SETUP = r'''
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <d3d9.h>
#include <cassert>
#include <cstring>
#include "fnv_win32_shader_system.h"
#include "fnv_win32_renderer_diagnostics.h"

static unsigned refs = 1, adds, drops, bound, released, unset, created, destroyed;
static bool fail;
static DWORD states[256], color[8], alpha[8], address[16];
static unsigned nStages, nSamplers;
struct Device {
    ULONG AddRef() { ++adds; return ++refs; }
    ULONG Release() { assert(refs > 1); ++drops; return --refs; }
    HRESULT SetRenderState(D3DRENDERSTATETYPE id, DWORD value) {
        if (fail && id == D3DRS_ZFUNC) return E_FAIL;
        states[id] = value;
        return S_OK;
    }
    HRESULT SetTextureStageState(unsigned i, D3DTEXTURESTAGESTATETYPE id, DWORD value) {
        assert(i < 8);
        if (id == D3DTSS_COLOROP) { color[i] = value; ++nStages; }
        if (id == D3DTSS_ALPHAOP) alpha[i] = value;
        return S_OK;
    }
    HRESULT SetSamplerState(unsigned i, D3DSAMPLERSTATETYPE id, DWORD value) {
        assert(i < 16);
        if (id == D3DSAMP_ADDRESSU) { address[i] = value; ++nSamplers; }
        return S_OK;
    }
};
#define IDirect3DDevice9 Device
#include "fnv_dx9_render_state.h"
#include "fnv_win32_shader_devices.h"
using State = FnvStartup::DX9RenderState;
struct Native { D3DCAPS9 caps; bool servicesStarted; };
class NiDX9Renderer {
public:
    unsigned char pad[0x288];
    Device* pD3DDevice;
    unsigned char rest[0x8b8 - 0x28c];
    State* pRenderState;
    Native* m_nativeDevice;
    bool BindShaderMaterialLibraries();
};
static NiDX9Renderer* passRenderer;
static Device* passDevice;
static State* passRenderState;
static void* DAT_0126f710;
static State* DAT_0126f714;
namespace BSStageState {
    static NiDX9Renderer* renderer;
    static Device* device;
    static State* renderState;
    static State* groupRenderer;
    static void* textures[16];
}
struct NiD3DPass { static void SetActiveRenderer(void*); };
static void CheckBound() {
    using namespace FnvShaderDevices;
    assert(refs == 5 && passDevice && passRenderer && passRenderState);
    assert(factoryRenderer == passRenderer && creatorRenderer == passRenderer);
    assert(BSStageState::renderer == passRenderer && DAT_0126f710 == passRenderer);
    assert(BSStageState::device == passDevice && factoryDevice == passDevice && creatorDevice == passDevice);
    assert(BSStageState::groupRenderer == passRenderState && BSStageState::renderState == passRenderState);
    assert(factoryState == passRenderState && DAT_0126f714 == passRenderState);
}
static void CheckDetached() {
    using namespace FnvShaderDevices;
    assert(refs == 1 && adds == drops && !passRenderer && !passDevice && !passRenderState);
    assert(!factoryRenderer && !factoryState && !factoryDevice && !creatorRenderer && !creatorDevice);
    assert(!BSStageState::renderer && !BSStageState::device && !BSStageState::renderState);
    assert(!BSStageState::groupRenderer && !DAT_0126f710 && !DAT_0126f714);
}
static bool available;
struct NiD3DShaderFactory {
    void SetRenderer(GraphicsRenderer* next) {
        CheckBound();
        if (next) {
            assert(next == DAT_0126f710 && states[D3DRS_ZFUNC] == D3DCMP_ALWAYS);
            ++bound;
        } else {
            assert(released == unset + 1);
            ++unset;
        }
    }
} factory;
static void* NiD3DShaderFactory_GetD3DShaderFactory() { return available ? &factory : nullptr; }
static void NiShaderFactory_ReleaseAllShaders() { CheckBound(); ++released; }
struct NiD3DShaderProgramFactory {
    NiD3DShaderProgramFactory() { CheckBound(); ++created; }
    ~NiD3DShaderProgramFactory() {
        assert(!passDevice && !BSStageState::device && !BSStageState::groupRenderer && refs == 3);
        assert(FnvShaderDevices::factoryDevice && FnvShaderDevices::creatorDevice && DAT_0126f710);
        ++destroyed;
    }
};
namespace FnvProgramCache { NiD3DShaderProgramFactory* instance; }
static void DestroyProgram() { delete FnvProgramCache::instance; FnvProgramCache::instance = nullptr; }
'''

TEST = r'''
int main() {
    Device device;
    Native data{};
    auto& caps = data.caps;
    caps.MaxTextureBlendStages = 8;
    caps.MaxSimultaneousTextures = 2;
    caps.PixelShaderVersion = D3DPS_VERSION(2, 0);
    caps.RasterCaps = D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_WFOG;
    State state(device);
    NiDX9Renderer r{};
    r.m_nativeDevice = &data;
    r.pD3DDevice = &device;
    r.pRenderState = &state;
    available = true;
    fail = true;
    data.servicesStarted = true;
    assert(!r.BindShaderMaterialLibraries() && adds == 4 && !bound && !created && !released);
    assert(!data.servicesStarted);
    CheckDetached();
    fail = false;
    data.servicesStarted = true;
    assert(r.BindShaderMaterialLibraries() && adds == 8 && bound == 1 && created == 1);
    assert(data.servicesStarted);
    CheckBound();
    assert(nSamplers == 16 && nStages == 8 && states[D3DRS_FOGTABLEMODE] == D3DFOG_LINEAR);
    for (unsigned i = 0; i < 16; ++i) assert(address[i] == D3DTADDRESS_CLAMP);
    assert(color[0] == D3DTOP_MODULATE && alpha[0] == D3DTOP_SELECTARG1);
    for (unsigned i = 1; i < 8; ++i) assert(color[i] == D3DTOP_DISABLE && alpha[i] == D3DTOP_DISABLE);
    DWORD value;
    assert(state.ReadState(D3DRS_SRCBLEND, value) && value == D3DBLEND_SRCALPHA && states[D3DRS_SRCBLEND] == value);
    assert(state.ReadState(D3DRS_DESTBLEND, value) && value == D3DBLEND_INVSRCALPHA && states[D3DRS_DESTBLEND] == value);
    assert(state.RestoreState(D3DRS_SRCBLEND) == S_OK && states[D3DRS_SRCBLEND] == D3DBLEND_ONE);
    assert(state.RestoreState(D3DRS_DESTBLEND) == S_OK && states[D3DRS_DESTBLEND] == D3DBLEND_ZERO);
    FnvShaderSystem::AttachLibraries(reinterpret_cast<GraphicsRenderer*>(&r));
    assert(created == 1 && bound == 2);
    assert(NiD3DShaderInterface_ShutdownShaderSystem() == 0);
    CheckDetached();
    assert(destroyed == 1 && released == 1 && unset == 1);
    available = false;
    nSamplers = nStages = 0;
    caps.PixelShaderVersion = D3DPS_VERSION(1, 4);
    caps.MaxTextureBlendStages = 4;
    caps.RasterCaps = D3DPRASTERCAPS_FOGTABLE;
    assert(r.BindShaderMaterialLibraries() && created == 2 && bound == 2);
    assert(nStages == 4 && nSamplers == 4 && states[D3DRS_FOGTABLEMODE] == D3DFOG_NONE);
    assert(NiD3DShaderInterface_ShutdownShaderSystem() == 0 && released == 1 && destroyed == 2);
    CheckDetached();
}
'''


if __name__ == '__main__':
    run()
