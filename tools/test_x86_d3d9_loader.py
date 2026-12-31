"""Win32 E69410/E69460/E6EC20: real D3D9 loader, recorded renderer boundaries."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_d3d9_loader import RENDERER, STATE, DECLS


def run():
    check('d3d9_loader', '\n'.join([
        r'''
#include <d3d9.h>
#include <cassert>
#include <type_traits>
#include "fnv_win32_d3d9_loader.inl"
#include "niconsolerenderstate_decls.h"
static_assert(std::is_same_v<decltype(&Direct3DCreate9), FnvD3D9::Create9>);
static_assert(std::is_same_v<decltype(&Direct3DCreate9Ex), FnvD3D9::Create9Ex>);
static_assert(std::is_same_v<decltype(&::GetProcAddress), decltype(&FnvD3D9::GetProcAddress)>);
static_assert(std::is_same_v<decltype(&::LoadLibraryA), decltype(&FnvD3D9::LoadLibraryA)>);
static_assert(std::is_same_v<decltype(&::FreeLibrary), decltype(&FnvD3D9::FreeLibrary)>);

DepthDevice* DAT_0126f0d8;
bool DAT_0126f0d0;
namespace FnvDX9 {
    static int reports;
    void Diagnostic(const char*) { ++reports; }
}
static int plain, extended, clears;
static IDirect3D9* __stdcall ordinary(unsigned sdk) {
    assert(sdk == D3D_SDK_VERSION);
    ++plain;
    return reinterpret_cast<IDirect3D9*>(&plain);
}
static long __stdcall unavailable(unsigned sdk, IDirect3D9Ex** p) {
    assert(sdk == D3D_SDK_VERSION);
    ++extended;
    *p = nullptr;
    return E_FAIL;
}
static long __stdcall available(unsigned sdk, IDirect3D9Ex** p) {
    assert(sdk == D3D_SDK_VERSION);
    ++extended;
    *p = reinterpret_cast<IDirect3D9Ex*>(&extended);
    return S_OK;
}
static IDirect3D9* g_pkE6EC20Device;
struct Cache { ~Cache() { assert(!g_pkE6EC20Device); } };
static Cache* g_pkE6EC20Cache;
static struct List {
    void RemoveAll() {
        assert(!g_pkE6EC20Device && !g_pkE6EC20Cache && !FnvD3D9::create);
        ++clears;
    }
} g_adapterFormats;
''',
        method(source(STATE), 'unsigned int ShaderPassRenderer::NiXenonRenderer_CreateDirect3D9('),
        method(source(RENDERER), 'void ShutdownE6EC20()\n{'),
        r'''
int main() {
    using namespace FnvD3D9;
    auto start = ShaderPassRenderer::NiXenonRenderer_CreateDirect3D9;
    create = &ordinary;
    createEx = &unavailable;
    assert(start(1) == ~0u && extended == 1 && plain == 1 && !DAT_0126f0d0);
    assert(start(1) == 0 && extended == 1 && plain == 1);
    DAT_0126f0d8 = nullptr;
    createEx = &available;
    assert(start(0x100) == 0 && extended == 1 && plain == 2);
    DAT_0126f0d8 = nullptr;
    assert(start(1) == 0 && extended == 2 && plain == 2 && DAT_0126f0d0);
    assert(FnvDX9::reports == 4);
    DAT_0126f0d8 = nullptr;
    create = nullptr;
    createEx = nullptr;

    // Use the actual loader and ordinary factory, but don't create a device.
    for (int pass = 0; pass < 2; ++pass) {
        assert(InitD3D9CreateFunctions());
        auto dll = library;
        auto regular = create;
        auto optional = createEx;
        assert(dll == ::GetModuleHandleA("d3d9.dll"));
        assert(reinterpret_cast<FARPROC>(regular) == ::GetProcAddress(dll, "Direct3DCreate9"));
        assert(reinterpret_cast<FARPROC>(optional) == ::GetProcAddress(dll, "Direct3DCreate9Ex"));
        assert(InitD3D9CreateFunctions() && dll == library && regular == create && optional == createEx);
        g_pkE6EC20Device = regular(D3D_SDK_VERSION);
        assert(g_pkE6EC20Device);
        g_pkE6EC20Cache = new Cache;
        ShutdownE6EC20();
        assert(!create && createEx == optional && library == dll && clears == pass + 1);
    }
}
''']), headers=(DECLS,))


if __name__ == '__main__':
    run()
