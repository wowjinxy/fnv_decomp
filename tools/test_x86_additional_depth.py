"""Win32 additional depth surfaces: use stock buffer, format, pool and reset methods."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, compile_support, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x64_sources import prepare_selected_tree
from x86_geometry_groups import DX


def fixture():
    native = ROOT / 'tools/x64'
    data = (native / 'fnv_native_dx9_targets.inl').read_text()
    ops = (native / 'fnv_native_ni2dbuffer_ops.inl').read_text()
    targets = (native / 'fnv_native_render_targets.inl').read_text()
    # Keep the game classes for buffers and the production implementation
    # of the factory. Supply only the renderer fields used by this path.
    return '\n'.join([
        SETUP,
        data[data.index('namespace {\n#if defined(_M_IX86)\nconst NiRTTI onscreenType'):data.index('template<class Buffer>')] + '}',
        data[data.index('const NiRTTI NiDX92DBufferData::ms_RTTI'):data.index('NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(')],
        method(source('src/staging/blk_00a60000_o2.cpp'), 'unsigned int NiPixelFormat::GetMask(int eComp) const'),
        '#define FNV_USE_SDK_D3DFORMAT',
        source(DX + 'niconsolepixelformat_pc_types.h').replace('../../../../include/', ''),
        method(source(DX + 'niconsolepixelformat.cpp'),
               'D3DFORMAT __cdecl NiD3DTextureData::ConvertPixelFormatToD3DFormat('),
        RENDERER,
        ops[ops.index('extern NiRTTI NiDepthStencilBuffer_ms_RTTI;'):],
        'namespace FnvStartup {',
        method(targets, 'bool CreateAdditionalDepthBuffer('), '}',
        '#include "fnv_win32_additional_depth.inl"',
        TEST,
    ])


SETUP = r'''
#include <cassert>
#include <memory>
#include <cstdio>
#include <utility>
#include "fnv_d3d9_device.h"
#include "fnv_dx9_pixel_format.h"
#include "fnv_win32_component_width.h"
#include "fnv_win32_renderer_diagnostics.h"
#include "fnv_win32_target_cache.inl"
#include "fnv_native_pointer_pool.inl"
#include "NiDX9ImplicitBufferData.h"
#include "NiDX9ImplicitDepthStencilBufferData.h"
#include "NiDX9AdditionalDepthStencilBufferData.h"
#include "fnv_native_nipixelformat.inl"
#include "fnv_native_nirtti.inl"
#include "fnv_native_nistream_group.inl"
#include "fnv_native_nirefobject.inl"
#include "fnv_native_niobject.inl"
#include "niviewerstrings.cpp"
#include "fnv_native_ni_targets.inl"
#include "NiRect.h"
'''

RENDERER = r'''
struct RecordedState { IDirect3D9* api; };
struct RecordedRenderer {
    static inline RecordedRenderer* ms_pRenderer;
    unsigned char beforeDevice[0x288];
    IDirect3DDevice9* pD3DDevice;
    unsigned char beforeAdapter[0x5c4-0x28c];
    unsigned m_adapterIndex, eDevType, reserved, m_depthCheckFormat;
    RecordedState* m_nativeDevice;
    unsigned lookups;
    void GetDefaultRT() { ++lookups; }
    bool FastCopy(...) { std::abort(); }
    bool Copy(...) { std::abort(); }
    bool CreateDepthStencilBuffer(Ni2DBuffer*, const NiPixelFormat*, unsigned);
};
#define NiRenderer RecordedRenderer
#define NiDX9Renderer RecordedRenderer
int DAT_011bf400 = 1;
static unsigned failed;
const char* __cdecl GetHResultName(unsigned hr) {
    assert(FAILED(static_cast<HRESULT>(hr)));
    ++failed;
    return "recorded failure";
}
'''

TEST = r'''
using namespace FnvAdditionalDepth;
static unsigned sequence[8], visits;
static IDirect3DDevice9* sentinel;
struct Watch : Data {
    unsigned id;
    bool remove = false;
    explicit Watch(unsigned value) : id(value) {}
    bool Shutdown() override {
        sequence[visits++] = id;
        if (remove)
            delete this;
        return false;
    }
    bool Recreate(IDirect3DDevice9* device) override {
        assert(device == sentinel);
        sequence[visits++] = id;
        return false;
    }
};
static void verifyRegistry()
{
    auto& list = Registered().list;
    auto* a = new Watch(1);
    auto* b = new Watch(2);
    auto* c = new Watch(3);
    assert(list.m_kItemCount.m_uiCount == 3 && list.m_pkTail->m_element == a);
    assert(list.m_pkHead->m_element == c && !a->GetRefCount());
    b->remove = true;
    ShutdownAll();
    assert(visits == 3 && sequence[0] == 3 && sequence[1] == 2 && sequence[2] == 1);
    assert(list.m_pkHead->m_pkNext == list.m_pkTail && list.m_pkTail->m_pkPrev == list.m_pkHead);
    sentinel = reinterpret_cast<IDirect3DDevice9*>(&sequence);
    RecreateAll(sentinel);
    assert(visits == 5 && sequence[3] == 3 && sequence[4] == 1);
    delete a;
    assert(list.m_pkHead == list.m_pkTail && !list.m_pkHead->m_pkNext);
    delete c;
    assert(!list.m_kItemCount.m_uiCount && !list.m_pkHead && !list.m_pkTail);
}

static unsigned checks, creates, releases, descriptions, sample, discard;
static HRESULT supported, acquired, described;
static void* apiSlots[11], *devSlots[30], *surfaceSlots[13];
static void **api = apiSlots, **dev = devSlots, **surface = surfaceSlots;
static HRESULT __stdcall check(void* self, UINT index, D3DDEVTYPE type, D3DFORMAT display,
                               DWORD usage, D3DRESOURCETYPE resource, D3DFORMAT id)
{
    assert(self == &api && index == 7 && type == D3DDEVTYPE_REF && display == D3DFMT_X8R8G8B8);
    assert(usage == 2 && resource == D3DRTYPE_SURFACE && id == D3DFMT_D24S8);
    ++checks;
    return std::exchange(supported, S_OK);
}
static HRESULT __stdcall create(void* self, UINT w, UINT h, D3DFORMAT id, D3DMULTISAMPLE_TYPE msaa,
                               DWORD quality, BOOL drop, IDirect3DSurface9** out, HANDLE* shared)
{
    assert(self == &dev && w == 45 && h == 26 && id == D3DFMT_D24S8 && !quality && !shared);
    assert(!*out);
    ++creates;
    sample = msaa;
    discard = drop;
    if (SUCCEEDED(acquired)) *out = reinterpret_cast<IDirect3DSurface9*>(&surface);
    return std::exchange(acquired, S_OK);
}
static HRESULT __stdcall describe(void* self, D3DSURFACE_DESC* desc)
{
    assert(self == &surface);
    ++descriptions;
    desc->Format = D3DFMT_D16;
    return std::exchange(described, S_OK);
}
static ULONG __stdcall release(void* self)
{
    assert(self == &surface);
    ++releases;
    return 0;
}

static void verifyFactory()
{
    apiSlots[10] = (void*)check;
    devSlots[29] = (void*)create;
    surfaceSlots[2] = (void*)release;
    surfaceSlots[12] = (void*)describe;
    RecordedState state{reinterpret_cast<IDirect3D9*>(&api)};
    RecordedRenderer renderer{};
    renderer.m_nativeDevice = &state;
    renderer.pD3DDevice = reinterpret_cast<IDirect3DDevice9*>(&dev);
    renderer.m_adapterIndex = 7;
    renderer.eDevType = D3DDEVTYPE_REF;
    renderer.m_depthCheckFormat = DisplayFormat(D3DFMT_A8R8G8B8);
    NiPixelFormat format;
    for (auto id : { D3DFMT_D16, D3DFMT_D15S1, D3DFMT_D32, D3DFMT_D24X4S4,
                     D3DFMT_D24X8, D3DFMT_D24S8 }) {
        FnvStartup::InitDX9PixelFormat(id, format);
        format.m_uiRendererHint = ~0u;
        assert(NiD3DTextureData::ConvertPixelFormatToD3DFormat(format) == id);
    }
    NiDepthStencilBuffer buffer;
    buffer.m_uiWidth = 45;
    buffer.m_uiHeight = 26;
    assert(buffer.CreateRendererData(format, 1u) && !buffer.m_spRendererData);
    NiRenderer::ms_pRenderer = &renderer;
    assert(!renderer.CreateDepthStencilBuffer(nullptr, &format, 0));
    assert(!renderer.CreateDepthStencilBuffer(&buffer, nullptr, 0));
    NiPixelFormat empty = format;
    empty.m_uiRendererHint = 0;
    assert(!buffer.CreateRendererData(empty, 1u) && !checks);
    supported = E_FAIL;
    assert(!buffer.CreateRendererData(format, 1u) && !creates && failed == 1);
    acquired = E_FAIL;
    assert(!buffer.CreateRendererData(format, 1u) && !descriptions && failed == 2);
    described = E_FAIL;
    assert(!buffer.CreateRendererData(format, 1u) && releases == 1 && failed == 2);
    assert(!buffer.m_spRendererData && !Registered().list.m_pkHead);
    const unsigned modes[] = {0, 2, 4, 8, 0};
    for (unsigned i = 0; i < 5; ++i) {
        DAT_011bf400 = 0;
        assert(buffer.CreateRendererData(format, i));
        auto* data = static_cast<Data*>(buffer.m_spRendererData);
        assert(data && data->GetRefCount() == 1 && data->m_pkBuffer == &buffer);
        assert(data->GetRTTI()->m_pkBaseRTTI == &depthType && data->m_eCreateFormat == D3DFMT_D24S8);
        assert(sample == modes[i] && !discard && data->m_pkPixelFormat->m_uiRendererHint == D3DFMT_D16);
        unsigned before = creates;
        assert(buffer.CreateRendererData(format, i) && creates == before);
        DAT_011bf400 = 1;
        ShutdownAll();
        assert(!data->m_pkSurface && !data->m_pkPixelFormat && data->GetRefCount() == 1);
        described = E_FAIL;
        assert(!data->Recreate(renderer.pD3DDevice) && !data->m_pkSurface);
        assert(!discard && sample == modes[i]);
        acquired = E_FAIL;
        assert(!data->Recreate(renderer.pD3DDevice) && !data->m_pkSurface);
        RecreateAll(renderer.pD3DDevice);
        assert(data->m_pkSurface && data->m_pkPixelFormat->m_uiRendererHint == D3DFMT_D16);
        assert(!discard && sample == modes[i] && buffer.GetWidth() == 45 && buffer.GetHeight() == 26);
        buffer.SetRendererData(nullptr);
        assert(!Registered().list.m_pkHead && releases == descriptions);
    }
    assert(renderer.lookups == checks && failed == 7);
    NiRenderer::ms_pRenderer = nullptr;
}

#ifdef FNV_TEST_DEPTH_DEVICE
static void verifyDevice(HWND window, bool ex)
{
    FnvStartup::DeviceRequest request{64,64,1,window,window,D3DADAPTER_DEFAULT,1,3,
                                      D3DFMT_UNKNOWN,3,0,0,0,60,ex};
    FnvStartup::NativeRenderDevice real;
    assert(SUCCEEDED(FnvStartup::CreateD3D9Device(request, real)));
    RecordedState state{real.api};
    RecordedRenderer renderer{};
    renderer.pD3DDevice = real.device;
    renderer.m_nativeDevice = &state;
    renderer.m_adapterIndex = request.adapter;
    renderer.eDevType = real.caps.DeviceType;
    renderer.m_depthCheckFormat = DisplayFormat(real.presentation.BackBufferFormat);
    NiRenderer::ms_pRenderer = &renderer;
    NiDepthStencilBuffer buffer;
    buffer.m_uiWidth = buffer.m_uiHeight = 64;
    NiPixelFormat format;
    FnvStartup::InitDX9PixelFormat(D3DFMT_D24S8, format);
    assert(buffer.CreateRendererData(format, 0u));
    auto* data = static_cast<Data*>(buffer.m_spRendererData);
    assert(data && data->SetDepthTarget(real.device) && FnvTargetBinding::ClearDepth(real.device));
    ShutdownAll();
    assert(!data->m_pkSurface);
    auto params = real.presentation;
    assert(SUCCEEDED(real.device->Reset(&params)));
    RecreateAll(real.device);
    assert(data->m_pkSurface && data->m_pkPixelFormat && data->m_pkPixelFormat->m_uiRendererHint == D3DFMT_D24S8);
    D3DSURFACE_DESC desc{};
    assert(SUCCEEDED(data->m_pkSurface->GetDesc(&desc)));
    assert(desc.Width == 64 && desc.Height == 64 && desc.Format == D3DFMT_D24S8);
    assert(data->SetDepthTarget(real.device) && FnvTargetBinding::ClearDepth(real.device));
    buffer.SetRendererData(nullptr);
    NiRenderer::ms_pRenderer = nullptr;
    assert(!Registered().list.m_pkHead);
    printf("D3D9%s additional depth reset passed\n", ex ? "Ex" : "");
}
#endif

int main()
{
    auto initial = NiRefObject::ms_lObjectCount;
    verifyRegistry();
    verifyFactory();
#ifdef FNV_TEST_DEPTH_DEVICE
    HWND window = CreateWindowExW(0,L"STATIC",L"Win32 depth test",WS_OVERLAPPEDWINDOW,
                                  0,0,128,128,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    assert(window);
    verifyDevice(window, false);
    verifyDevice(window, true);
    DestroyWindow(window);
#endif
    assert(NiRefObject::ms_lObjectCount == initial);
}
'''


def run(tree=None, *, device=False):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='additional-depth-') as tmp:
        work = Path(tmp)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        extra = []
        if device:
            extra = ['/DFNV_TEST_DEPTH_DEVICE', compile_support(cl, env, work, 'fnv_d3d9_device', cxx=True),
                     'd3d9.lib', 'user32.lib']
        (work / 'depth.cpp').write_text(fixture(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(ROOT / 'tools/x64'), '/I' + str(tree / 'include'),
                                '/I' + str(ROOT / 'src/gamebryo2.2/corelibs/nimain'),
                                '/FI' + str(tree / 'include/fnv_x64.h'), 'depth.cpp', allocator,
                                *extra, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=25, check=True)
                print('Win32', mode, 'additional depth lifecycle passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--device', action='store_true', help='Reset hidden-window D3D9/9Ex devices')
    run(device=parser.parse_args().device)
