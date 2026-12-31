"""DX9 shader program owners: reference callbacks and shader creation boundaries."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_shader_devices import GPU, PASS, STOP, CREATOR, INTERFACE


def run():
    assert '#include "fnv_win32_shader_devices.inl"' in source(PASS)
    assert source(INTERFACE).count('NiD3DShaderProgramCreator_SetD3DRenderer(') == 2
    assert 'NiD3DShaderProgramCreator_SetD3DRenderer(0);' in source(STOP)
    hlsl = source(CREATOR + 'hlsl.cpp')
    for profile in ('Vertex', 'Pixel'):
        assert hlsl.count(f'D3DXGet{profile}ShaderProfile(FnvShaderDevices::creatorDevice)') == 3
    gpu = source(GPU)
    check('shader_devices', SETUP + gpu[gpu.index('// @fnv 0x00e98890'):] + TEST)


SETUP = r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_shader_devices.h"
using namespace FnvShaderDevices;

using DWORD = unsigned long;
struct IDirect3DVertexShader9 {};
struct IDirect3DPixelShader9 {};
IDirect3DVertexShader9 vs;
IDirect3DPixelShader9 ps;
DWORD token = 27;
static unsigned errors;
int __cdecl NiShaderFactory_ReportError(int code, int recoverable, const char* message, ...)
{
    assert(code == 1 && !recoverable && strstr(message, "shader"));
    ++errors;
    return 0;
}
struct IDirect3DDevice9 {
    unsigned refs = 1;
    unsigned adds = 0, drops = 0;
    bool fail = false;
    IDirect3DDevice9** active;
    FnvStartup::DX9RenderState* expected;
    unsigned AddRef() {
        assert(*active == this && expected == factoryState);
        ++adds;
        return ++refs;
    }
    unsigned Release() {
        assert(*active == this && expected == factoryState && refs > 1);
        ++drops;
        return --refs;
    }
    long CreateVertexShader(const DWORD* code, IDirect3DVertexShader9** out) {
        assert(this == creatorDevice && code == &token);
        *out = &vs;
        return fail ? -1 : 0;
    }
    long CreatePixelShader(const DWORD* code, IDirect3DPixelShader9** out) {
        assert(this == creatorDevice && code == &token);
        *out = &ps;
        return fail ? -1 : 0;
    }
};
class FnvStartup::DX9RenderState {};
class NiDX9Renderer {
public:
    unsigned char pad[0x288];
    IDirect3DDevice9* pD3DDevice;
    unsigned char tail[0x8b8 - 0x28c];
    FnvStartup::DX9RenderState* pRenderState;
};
#include "fnv_win32_shader_devices.inl"
'''

TEST = r'''
int main()
{
    auto factory = NiD3DShaderProgramFactory_SetD3DRenderer;
    auto creator = NiD3DShaderProgramCreator_SetD3DRenderer;
    assert(!factoryDevice && !creatorDevice && !factoryState && !factoryRenderer && !creatorRenderer);
    NiDX9Renderer a{}, b{};
    FnvStartup::DX9RenderState first, second;
    IDirect3DDevice9 device{}, other{};
    a.pD3DDevice = &device;
    b.pD3DDevice = &other;
    a.pRenderState = &first;
    b.pRenderState = &second;
    auto* x = reinterpret_cast<GraphicsRenderer*>(&a);
    auto* y = reinterpret_cast<GraphicsRenderer*>(&b);
    device.active = &factoryDevice;
    factory(x);
    assert(factoryState == &first && factoryRenderer == &a && device.refs == 2);
    device.expected = &first;
    device.active = &creatorDevice;
    creator(x);
    creator(x);
    assert(device.refs == 3 && device.adds == 3 && device.drops == 1);
    other.active = &factoryDevice;
    device.active = &factoryDevice;
    other.expected = &first;
    factory(y);
    assert(device.refs == 2 && other.refs == 2 && factoryState == &second && creatorRenderer == &a);
    for (int i = 0; i < 2; ++i) {
        device.fail = i != 0;
        assert(CreateVertexShaderChecked(&token, nullptr, 0, nullptr, 0, 0) == (i ? nullptr : &vs));
        assert((void*)NiD3DShaderProgramCreator_CreatePixelShader(&token) == (i ? nullptr : &ps));
    }
    assert(errors == 2);
    other.expected = nullptr;
    factory(nullptr);
    assert(!factoryState && !factoryRenderer && !factoryDevice && other.refs == 1 && creatorDevice == &device);
    device.expected = nullptr;
    device.active = &creatorDevice;
    creator(nullptr);
    creator(nullptr);
    assert(device.refs == 1 && device.drops == 3 && !creatorRenderer && !creatorDevice);
    a.pD3DDevice = nullptr;
    factory(x);
    creator(x);
    assert(!creatorDevice && !factoryDevice && factoryState == &first);
    factory(nullptr);
    creator(nullptr);
}
'''

if __name__ == '__main__':
    run()
