"""Verify frame gates, buffer resolve/presentation, reference lifetimes and slot reuse."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import compile_allocator, is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from test_x86_light_manager import DX, MAIN, SETUP
from x64_sources import prepare_selected_tree
from x86_geometry_groups import CONSOLE


def fixture():
    binding = (ROOT / 'tools/x64/fnv_win32_target_binding.inl').read_text()
    renderer = (ROOT / 'tools/x64/fnv_native_dx9_renderer.inl').read_text()
    lifecycle = (ROOT / 'tools/x64/fnv_native_dx9_lifecycle.inl').read_text()
    console = source(CONSOLE + '.cpp')
    dx = (ROOT / 'tools/x64/fnv_native_dx9_targets.inl').read_text()
    ni = (ROOT / 'tools/x64/fnv_native_ni_targets.inl').read_text()
    legacy = method(console, 'bool Rend74::NiDX9Renderer_BeginScene()')
    assert 'FnvPresentedTargets::Drop(m_kList);' in legacy
    return '\n'.join([
        SETUP,
        '#include "fnv_native_nirefobject.inl"\n#include "fnv_win32_presented_targets.h"',
        method(source('src/staging/blk_00a40000_o2.cpp'), 'inline bool NiObject::IsKindOfType('),
        method(source(MAIN + 'niobject.h'), 'NiObject* NiObject::DynamicCast('),
        method(source(DX + 'niconsolefragmentshader.cpp'),
               'template <>\nvoid NiTPointerListBase<NiTPointerAllocator<unsigned int>, void*>::AddHead('),
        method(source('src/staging/blk_00e80000_o2.cpp'), 'int NiDX9LightManager::AllocateBitIndex('),
        method(renderer, 'void NiDX9LightManager::SetState('),
        method(console, 'void __stdcall ReleaseRefCountedNode('),
        console[console.index('struct Dev74 {'):console.index('// If HandleDeviceLost is true,')],
        'struct NiDX9Renderer; namespace FnvPrecache { void Perform(NiDX9Renderer*); }',
        legacy,
        '#include "NiDX9ImplicitBufferData.h"\n#include "NiDX9ImplicitDepthStencilBufferData.h"',
        '#include "fnv_dx9_pixel_format.h"\n#include <utility>\n#include "fnv_win32_target_cache.inl"',
        method((ROOT / 'tools/x64/fnv_native_nipixelformat.inl').read_text(), 'NiPixelFormat::NiPixelFormat()'),
        ni[ni.index('Ni2DBuffer::RendererData::RendererData()'):ni.index('const NiRTTI* Ni2DBuffer::GetRTTI()')],
        dx[dx.index('namespace {\n#if defined(_M_IX86)\nconst NiRTTI onscreenType'):dx.index('template<class Buffer>')] + '}',
        dx[dx.index('const NiRTTI NiDX92DBufferData::ms_RTTI'):dx.index('NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(')],
        '#include "NiRect.h"\n#include "fnv_win32_renderer_diagnostics.h"\n#include "fnv_win32_component_width.h"',
        BINDINGS,
        binding[binding.index('namespace FnvTargetBinding {'):],
        method(lifecycle, 'void NiDX9Renderer::DropPresentedTargets()'),
        method(lifecycle, 'bool NiDX9Renderer::BeginScene()'),
        method(lifecycle, 'bool NiDX9Renderer::EndScene()'),
        method(lifecycle, 'bool NiDX9Renderer::DisplayFrame()'),
        method(lifecycle, 'bool NiDX9Renderer::EndUsingRenderTargetGroup()'),
        method(lifecycle, 'bool NiDX9Renderer::BeginOffScreenFrame()'),
        method(lifecycle, 'bool NiDX9Renderer::EndOffScreenFrame()'),
        TEST,
    ])


def run(tree=None, *, device=False):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='presented-targets-') as folder:
        work = Path(folder)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        extras = []
        if device:
            from link_x64 import compile_support
            extras = ['/DFNV_TEST_TARGET_DEVICE', compile_support(cl, env, work, 'fnv_d3d9_device', cxx=True),
                      'd3d9.lib', 'user32.lib']
        (work / 'targets.cpp').write_text(fixture(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(ROOT / 'tools/x64'), '/I' + str(tree / 'include'),
                                '/FI' + str(tree / 'include/fnv_x64.h'), 'targets.cpp', allocator,
                                *extras, '/Fe:' + str(exe), '/link', '/OPT:REF'],
                               cwd=work, env=env, check=True)
                assert is_native_image(exe, 'x86')
                subprocess.run([exe], cwd=work, env=env, timeout=20, check=True)
                print('Win32', mode, 'presented target lifetimes passed', flush=True)
            finally:
                if exe.exists():
                    release_image(exe, timeout=60)


BINDINGS = r'''
namespace P = FnvPresentedTargets;
static NiDX9LightManager* lights;
static unsigned refs, precaches, begins;
static bool ready;
static HRESULT result;
static void* slots[58];
static void** device = slots;
static ULONG __stdcall add(void* self) { assert(self == &device); return ++refs; }
static ULONG __stdcall release(void* self) { assert(self == &device && refs); return --refs; }
static HRESULT __stdcall set(void* self, unsigned, DWORD) { assert(self == &device); return S_OK; }
static HRESULT __stdcall begin(void* self)
{
    assert(self == &device && lights->cached == lights->invalid);
    ++begins;
    assert(precaches == begins);
    return result;
}

bool Rend74::HandleDeviceLost() { return ready; }
void FnvPrecache::Perform(NiDX9Renderer*) { assert(!lights->cached); ++precaches; }
struct NiRenderTargetGroup {
    NiDX92DBufferData* buffers[4];
    NiDX92DBufferData* depth = nullptr;
    unsigned width = 640, height = 480;
    unsigned Unk_23(unsigned slot) { assert(!slot); return width; }
    unsigned vf36(unsigned slot) { assert(!slot); return height; }
    void* vf51() { return depth; }
    unsigned vf41() { return 4; }
    void* GetBufferRendererData(unsigned i) { return buffers[i]; }
};
using RecordedGroup = NiRenderTargetGroup;
static unsigned advanced;
struct NiDX9Renderer {
    IDirect3DDevice9* pD3DDevice;
    NiDX9LightManager* pLightManager;
    alignas(void*) unsigned char _undescribed_8CC[0x54];
    bool HandleDeviceLost() { return ready; }
    void PerformPrecache() { assert(!lights->cached); ++precaches; }
    bool m_deviceLost = false;
    unsigned m_eFrameState = 0;
    RecordedGroup *m_targetBinding = nullptr, *pDefaultRenderTargetGroup = nullptr;
    enum { CLEAR_ZBUFFER = 4, CLEAR_STENCIL = 2 };
    unsigned char aucBackgroundColor[4]{0xde,0xbc,0x9a,0x78};
    float fDepthClear = 0.5f;
    unsigned uiStencilClear = 11;
    struct { unsigned x,y,width,height; float minZ,maxZ; } m_clearViewport{2,3,1,1,0.25f,0.75f};
    bool BeginUsingRenderTargetGroup(RecordedGroup*, unsigned);
    void ClearBuffer(const NiRect<float>*, unsigned);
    RecordedGroup* pCurrentRenderTargetGroup = nullptr;
    bool BeginScene();
    bool EndScene();
    bool DisplayFrame();
    bool EndUsingRenderTargetGroup();
    bool BeginOffScreenFrame();
    bool EndOffScreenFrame();
    void AdvanceDynamicVertexBuffers() { ++advanced; }
    void DropPresentedTargets();
};
'''

TEST = r'''
struct Target : NiRefObject {
    unsigned released = 0;
    P::List* watch = nullptr;
    unsigned expectedCount = 0;
    P::Node* expectedHead = nullptr;
    void DeleteThis() override {
        assert(!GetRefCount() && !released);
        ++released;
        if (watch) {
            assert(watch->m_kItemCount.m_uiCount == expectedCount);
            assert(watch->m_pkHead == expectedHead);
            if (expectedHead)
                assert(!expectedHead->m_pkPrev);
            else
                assert(!watch->m_pkTail);
        }
    }
};

static P::Node* append(P::List& list, Target* target)
{
    if (target)
        target->IncRefCount();
    auto* node = ::new (list.m_kItemCount.Allocate()) P::Node{nullptr, list.m_pkTail, target};
    if (list.m_pkTail)
        list.m_pkTail->m_pkNext = node;
    else
        list.m_pkHead = node;
    ++list.m_kItemCount.m_uiCount;
    return list.m_pkTail = node;
}

static void recycled(P::Node* expected)
{
    NiTPointerAllocator<unsigned> pool;
    auto* slot = pool.Allocate();
    assert(slot == expected);
    pool.Deallocate(slot);
}

template<class Start> static void check(P::List& list, Start start)
{
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    Target first, shared, last;
    shared.IncRefCount();
    auto* head = append(list, &first);
    first.watch = &list;
    first.expectedCount = 4;
    first.expectedHead = append(list, nullptr);
    append(list, &shared);
    append(list, &shared);
    last.watch = &list;
    auto* tail = append(list, &last);
    ready = false;
    precaches = begins = 0;
    lights->cached = nullptr;
    assert(start() && !precaches && !begins && !lights->cached);
    assert(list.m_pkHead == head && list.m_pkTail == tail && list.m_kItemCount.m_uiCount == 5);
    ready = true;
    result = E_FAIL;
    assert(!start() && precaches == 1 && begins == 1);
    assert(list.m_pkHead == head && list.m_pkTail == tail && list.m_kItemCount.m_uiCount == 5);
    assert(first.GetRefCount() == 1 && shared.GetRefCount() == 3 && last.GetRefCount() == 1);
    result = S_OK;
    lights->cached = nullptr;
    assert(start() && precaches == 2 && begins == 2);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    assert(first.released == 1 && last.released == 1 && shared.GetRefCount() == 1);
    recycled(tail);
    lights->cached = nullptr;
    assert(start() && precaches == 3 && begins == 3);
    shared.DecRefCount();
    assert(shared.released == 1);
}

static P::List* watching;
static NiDX92DBufferData *firstBuffer, *lastBuffer, *resolveBuffer;
static unsigned presents, resolves, ends;

static HRESULT __stdcall recordPresent(void* self, const RECT* src, const RECT* dst,
                                        HWND window, const RGNDATA* dirty)
{
    assert(self == &device && !src && !dst && !window && !dirty);
    assert(presents < 2 && watching->m_kItemCount.m_uiCount == 1 - presents);
    assert(firstBuffer->GetRefCount() == 2 - presents && lastBuffer->GetRefCount() == 2);
    if (!presents)
        assert(watching->m_pkHead->m_element == lastBuffer && !watching->m_pkHead->m_pkPrev);
    else
        assert(!watching->m_pkHead && !watching->m_pkTail);
    ++presents;
    return E_FAIL; // A failed swap must not strand the next buffer.
}

static HRESULT __stdcall resolve(void* self, IDirect3DSurface9* src, const RECT* srcRect,
                                 IDirect3DSurface9* dst, const RECT* dstRect, D3DTEXTUREFILTERTYPE filter)
{
    assert(self == &device && !srcRect && !dstRect && filter == D3DTEXF_NONE);
    assert(src == resolveBuffer->m_pkMSAASurface && dst == resolveBuffer->m_pkSurface);
    ++resolves;
    return E_FAIL;
}

static HRESULT __stdcall finish(void* self)
{
    assert(self == &device);
    ++ends;
    return result;
}

static void checkOffscreen(NiDX9Renderer& native)
{
    ready = true;
    lights->cached = nullptr;
    precaches = begins = 0;
    result = E_FAIL;
    assert(!native.BeginOffScreenFrame() && !native.m_eFrameState);
    lights->cached = nullptr;
    result = S_OK;
    assert(native.BeginOffScreenFrame() && native.m_eFrameState == 2);
    assert(!native.BeginOffScreenFrame() && begins == 2);
    result = E_FAIL;
    assert(!native.EndOffScreenFrame() && native.m_eFrameState == 2 && !advanced);
    result = S_OK;
    assert(native.EndOffScreenFrame() && !native.m_eFrameState && advanced == 1);
    assert(!native.EndOffScreenFrame() && ends == 2);
    native.m_deviceLost = true;
    assert(native.EndScene() && ends == 2 && advanced == 1);
    native.m_deviceLost = false;
}

static void checkPresentation(NiDX9Renderer& native, P::List& list)
{
    watching = &list;
    auto* a = new NiDX9ImplicitBufferData;
    auto* b = new NiDX9ImplicitBufferData;
    auto* color = new NiDX92DBufferData;
    firstBuffer = a;
    lastBuffer = b;
    resolveBuffer = color;
    a->IncRefCount();
    b->IncRefCount();
    color->IncRefCount();
    a->m_pkD3DDevice9 = b->m_pkD3DDevice9 = native.pD3DDevice;
    native.pD3DDevice->AddRef();
    native.pD3DDevice->AddRef();
    color->m_uiMSAAType = 2;
    color->m_pkMSAASurface = reinterpret_cast<IDirect3DSurface9*>(&a);
    color->m_pkSurface = reinterpret_cast<IDirect3DSurface9*>(&b);
    RecordedGroup group{{a, color, a, b}};
    native.pCurrentRenderTargetGroup = &group;
    native.m_targetBinding = &group;
    native.m_deviceLost = true;
    assert(native.EndUsingRenderTargetGroup() && !resolves && !list.m_pkHead);
    assert(native.pCurrentRenderTargetGroup == &group && native.m_targetBinding == &group);
    native.m_deviceLost = false;
    for (unsigned i = 1; i <= 2; ++i) {
        native.pCurrentRenderTargetGroup = &group;
        assert(native.EndUsingRenderTargetGroup() && resolves == i);
        assert(!native.pCurrentRenderTargetGroup && !native.m_targetBinding);
        assert(list.m_kItemCount.m_uiCount == 2 && list.m_pkHead->m_element == a);
        assert(list.m_pkTail->m_element == b && list.m_pkTail->m_pkPrev == list.m_pkHead);
        assert(a->GetRefCount() == 2 && b->GetRefCount() == 2 && color->GetRefCount() == 1);
    }
    native.m_deviceLost = true;
    assert(native.DisplayFrame() && !presents && list.m_kItemCount.m_uiCount == 2);
    native.m_deviceLost = false;
    assert(native.DisplayFrame() && presents == 2 && !list.m_kItemCount.m_uiCount);
    assert(native.DisplayFrame() && presents == 2);
    assert(a->GetRefCount() == 1 && b->GetRefCount() == 1);
    color->m_pkSurface = color->m_pkMSAASurface = nullptr;
    color->DecRefCount();
    a->DecRefCount();
    b->DecRefCount();
    assert(refs == 1);
}

static unsigned colorWrites, depthWrites, viewportWrites, clears;
static IDirect3DSurface9 *lastColor, *lastDepth;
static unsigned lastIndex;
static HRESULT nextColor = S_OK, nextDepth = S_OK;
static D3DVIEWPORT9 view;
static D3DRECT rect;
static DWORD mask;
static void* surfaceSlots[13];
static void** failedSurface = surfaceSlots;
static bool failDescription;
static unsigned discarded;
static HRESULT __stdcall getDepth(void* self, IDirect3DSurface9** out)
{
    assert(self == &device && !*out);
    if (!failDescription)
        return E_FAIL;
    *out = reinterpret_cast<IDirect3DSurface9*>(&failedSurface);
    return S_OK;
}
static HRESULT __stdcall getColor(void* self, unsigned index, IDirect3DSurface9** out)
{
    assert(!index);
    return getDepth(self, out);
}
static HRESULT __stdcall noDescription(void* self, D3DSURFACE_DESC*)
{
    assert(self == &failedSurface);
    return E_FAIL;
}
static ULONG __stdcall discard(void* self)
{
    assert(self == &failedSurface);
    ++discarded;
    return 0;
}
static HRESULT __stdcall colorTarget(void* self, unsigned index, IDirect3DSurface9* value)
{
    assert(self == &device);
    ++colorWrites;
    lastColor = value;
    lastIndex = index;
    return std::exchange(nextColor, S_OK);
}
static HRESULT __stdcall depthTarget(void* self, IDirect3DSurface9* value)
{
    assert(self == &device);
    ++depthWrites;
    lastDepth = value;
    return std::exchange(nextDepth, S_OK);
}
static HRESULT __stdcall viewport(void* self, const D3DVIEWPORT9* v)
{
    assert(self == &device);
    ++viewportWrites;
    view = *v;
    return E_FAIL; // PC proceeds to Clear even on failure
}
static HRESULT __stdcall clear(void* self, DWORD count, const D3DRECT* r, DWORD flags,
                               D3DCOLOR color, float z, DWORD stencil)
{
    ++clears;
    assert(self == &device && count == 1 && viewportWrites == clears);
    assert(color == 0x789abcde && z == 0.5f && stencil == 11);
    mask = flags;
    rect = *r;
    return E_FAIL;
}

static void checkBindings(NiDX9Renderer& native)
{
    namespace B = FnvTargetBinding;
    auto& bound = B::bound;
    auto* dev = native.pD3DDevice;
    native.m_deviceLost = false;
    slots[37] = (void*)colorTarget;
    slots[38] = (void*)getColor;
    slots[39] = (void*)depthTarget;
    slots[40] = (void*)getDepth;
    surfaceSlots[2] = (void*)discard;
    surfaceSlots[12] = (void*)noDescription;
    slots[43] = (void*)clear;
    slots[47] = (void*)viewport;
    unsigned surfaces[5]{};
    auto* primary = reinterpret_cast<IDirect3DSurface9*>(&surfaces[0]);
    auto* secondary = reinterpret_cast<IDirect3DSurface9*>(&surfaces[1]);
    auto* msaa = reinterpret_cast<IDirect3DSurface9*>(&surfaces[2]);
    auto* ds = reinterpret_cast<IDirect3DSurface9*>(&surfaces[3]);
    auto* other = reinterpret_cast<IDirect3DSurface9*>(&surfaces[4]);
    NiDX9ImplicitBufferData screen;
    NiDX92DBufferData extra;
    NiDX9ImplicitDepthStencilBufferData depth;
    NiPixelFormat format;
    format.m_akComponents[0].m_eComponent = NiPixelFormat::COMP_DEPTH;
    format.m_akComponents[0].m_ucBits = 24;
    format.m_akComponents[1].m_eComponent = NiPixelFormat::COMP_STENCIL;
    format.m_akComponents[1].m_ucBits = 8;
    bound.Initialize(2, true);
    bound.Initialize(1, false);
    assert(bound.limit == 2 && bound.independent);
    for (int attempt = 0; attempt < 2; ++attempt) {
        failDescription = attempt != 0;
        bound.colors[0] = primary;
        bound.colors[2] = secondary;
        bound.depth = ds;
        assert(!depth.Recreate(dev) && !depth.m_pkSurface);
        assert(bound.depth == ds && bound.colors[0] == primary);
        assert(!screen.Recreate(dev) && !screen.m_pkSurface);
        assert(!bound.depth && !bound.colors[0] && bound.colors[2] == secondary);
        assert(refs == 2 && discarded == (failDescription ? 2u : 0u));
    }
    assert(screen.Shutdown() && refs == 1);
    depth.m_pkPixelFormat = &format;
    extra.m_pkMSAASurface = msaa;
    assert(!extra.SetRenderTarget(dev, 0) && !depth.SetDepthTarget(dev));
    extra.m_pkSurface = secondary;
    assert(!extra.SetRenderTarget(dev, 3) && !colorWrites);
    assert(extra.SetRenderTarget(dev, 2) && lastColor == msaa && lastIndex == 2);
    assert(extra.SetRenderTarget(dev, 2) && colorWrites == 1);
    nextColor = E_FAIL;
    B::ClearColor(dev, 2);
    B::ClearColor(dev, 2);
    assert(!bound.colors[2] && colorWrites == 2 && !lastColor);

    depth.m_pkSurface = ds;
    assert(depth.SetDepthTarget(dev) && depth.SetDepthTarget(dev));
    assert(depthWrites == 1 && lastDepth == ds && bound.depth == ds);
    nextDepth = E_FAIL;
    assert(!B::ClearDepth(dev) && bound.depth == ds);
    assert(B::ClearDepth(dev) && !bound.depth && depthWrites == 3);
    assert(B::ClearDepth(dev) && depthWrites == 3);
    bound.colors[0] = primary;
    bound.colors[2] = secondary;
    bound.depth = ds;
    B::ClearColor(dev, 0);
    assert(bound.colors[0] == primary && colorWrites == 2);
    bound.InvalidatePrimary();
    assert(!bound.colors[0] && !bound.depth && bound.colors[2] == secondary);

    screen.m_pkSurface = primary;
    RecordedGroup main{{&screen}, &depth}, off{{&extra}};
    native.pDefaultRenderTargetGroup = &main;
    native.pCurrentRenderTargetGroup = native.m_targetBinding = nullptr;
    native.ClearBuffer(nullptr, 7);
    native.m_deviceLost = true;
    assert(native.BeginUsingRenderTargetGroup(&main, 7) && !native.pCurrentRenderTargetGroup);
    assert(!clears && colorWrites == 2);
    native.m_deviceLost = false;
    assert(native.BeginUsingRenderTargetGroup(&main, 7));
    assert(clears == 1 && mask == 7 && lastColor == primary && lastDepth == ds);
    assert(!bound.colors[2] && colorWrites == 4 && depthWrites == 4);
    assert(native.m_targetBinding == &main && native.pCurrentRenderTargetGroup == &main);
    assert(view.X == 2 && view.Y == 3 && view.Width == 640 && view.Height == 480);
    assert(view.MinZ == 0.25f && view.MaxZ == 0.75f);
    assert(!rect.x1 && !rect.y1 && rect.x2 == 640 && rect.y2 == 480);
    assert(native.BeginUsingRenderTargetGroup(&main, 0));
    assert(colorWrites == 4 && depthWrites == 4 && clears == 1);
    NiRect<float> area{0.25f,0.75f,0.875f,0.375f};
    native.ClearBuffer(&area, 4);
    assert(mask == D3DCLEAR_ZBUFFER && rect.x1 == 160 && rect.x2 == 480);
    assert(rect.y1 == 60 && rect.y2 == 300);
    native.ClearBuffer(nullptr, 2);
    assert(mask == D3DCLEAR_STENCIL);
    format.m_akComponents[1].m_ucBits = 0;
    native.ClearBuffer(nullptr, 7);
    assert(mask == 3);
    depth.m_pkSurface = nullptr;
    native.ClearBuffer(nullptr, 7);
    assert(mask == 1);
    depth.m_pkSurface = ds;

    nextColor = E_FAIL;
    assert(!native.BeginUsingRenderTargetGroup(&off, 4));
    assert(native.pCurrentRenderTargetGroup == &main && mask == 2 && bound.colors[0] == primary);
    nextDepth = E_FAIL;
    assert(!native.BeginUsingRenderTargetGroup(&off, 1));
    assert(native.pCurrentRenderTargetGroup == &main && bound.depth == ds && lastColor == primary);
    assert(native.BeginUsingRenderTargetGroup(&off, 7));
    assert(!bound.depth && lastColor == msaa && mask == D3DCLEAR_TARGET);
    assert(native.pCurrentRenderTargetGroup == &off && native.m_targetBinding == &main);
    depth.m_pkSurface = other;
    nextDepth = E_FAIL;
    assert(!depth.SetDepthTarget(dev) && !bound.depth);
    depth.m_pkSurface = screen.m_pkSurface = nullptr;
    depth.m_pkPixelFormat = nullptr;
    extra.m_pkSurface = extra.m_pkMSAASurface = nullptr;
    native.pCurrentRenderTargetGroup = native.m_targetBinding = native.pDefaultRenderTargetGroup = nullptr;
    bound = {};
}

#ifdef FNV_TEST_TARGET_DEVICE
#include <cstdio>
#include "fnv_d3d9_device.h"
static void checkPixels(HWND window, bool ex)
{
    FnvStartup::DeviceRequest request{64,64,1,window,window,D3DADAPTER_DEFAULT,1,3,
                                      D3DFMT_UNKNOWN,3,0,0,0,60,ex};
    FnvStartup::NativeRenderDevice real;
    assert(SUCCEEDED(FnvStartup::CreateD3D9Device(request, real)));
    auto* dev = real.device;
    NiDX9Renderer native{dev, nullptr};
    native.m_clearViewport = {0,0,0,0,0.0f,1.0f};
    NiDX9ImplicitBufferData color;
    assert(color.Recreate(dev));
    auto& bound = FnvTargetBinding::bound;
    bound.Initialize(real.caps.NumSimultaneousRTs, false);
    RecordedGroup group{{&color}, nullptr, 64, 64};
    native.pDefaultRenderTargetGroup = &group;
    assert(native.BeginUsingRenderTargetGroup(&group, 1));
    assert(native.m_targetBinding == &group && bound.colors[0] == color.m_pkSurface);
    const D3DCOLOR fill = 0xff113355;
    std::memcpy(native.aucBackgroundColor, &fill, sizeof fill);
    NiRect<float> area{0.25f,0.75f,0.875f,0.625f};
    native.ClearBuffer(&area, 1);
    D3DSURFACE_DESC desc{};
    assert(SUCCEEDED(color.m_pkSurface->GetDesc(&desc)));
    assert(desc.Width == 64 && desc.Height == 64 && desc.Format == D3DFMT_X8R8G8B8);
    IDirect3DSurface9* copy = nullptr;
    assert(SUCCEEDED(dev->CreateOffscreenPlainSurface(64, 64, desc.Format,
                                                       D3DPOOL_SYSTEMMEM, &copy, nullptr)));
    assert(SUCCEEDED(dev->GetRenderTargetData(color.m_pkSurface, copy)));
    D3DLOCKED_RECT lock{};
    assert(SUCCEEDED(copy->LockRect(&lock, nullptr, D3DLOCK_READONLY)));
    for (int y = 0; y < 64; ++y) {
        auto* row = reinterpret_cast<const DWORD*>(static_cast<const char*>(lock.pBits) + y * lock.Pitch);
        for (int x = 0; x < 64; ++x) {
            const bool inside = y >= 8 && y < 24 && x >= 16 && x < 48;
            assert((row[x] & 0xffffff) == (inside ? 0x113355u : 0x9abcdeu));
        }
    }
    assert(SUCCEEDED(copy->UnlockRect()));
    copy->Release();
    bound = {};
    printf("D3D9%s: all 4096 Win32 clear pixels passed\n", ex ? "Ex" : "");
}
#endif

int main()
{
    slots[1] = (void*)add;
    slots[2] = (void*)release;
    slots[17] = (void*)recordPresent;
    slots[34] = (void*)resolve;
    slots[41] = (void*)begin;
    slots[42] = (void*)finish;
    slots[57] = (void*)set;
    auto* dev = reinterpret_cast<IDirect3DDevice9*>(&device);
    FnvStartup::DX9RenderState state(*dev);
    FnvStartup::RendererBinding binding{&state};
    FnvStartup::shaderServiceRenderer = &binding;
    lights = NiDX9LightManager::Create(&state, dev);
    assert(lights && refs == 1);
    NiDX9Renderer native{dev, lights};
    auto& storage = native._undescribed_8CC;
    memset(storage, 0xa5, sizeof(storage));
    P::Initialize(storage);
    auto& list = P::Get(storage);
    check(list, [&] { return native.BeginScene(); });

    Rend74 legacy{};
    legacy.m_8c8 = lights;
    legacy.m_pDirect3DDevice = reinterpret_cast<Dev74*>(dev);
    check(legacy.m_kList, [&] { return legacy.NiDX9Renderer_BeginScene(); });
    checkOffscreen(native);
    checkPresentation(native, list);
    checkBindings(native);

    Target first, last, standalone;
    first.watch = &list;
    first.expectedCount = 3;
    first.expectedHead = append(list, &first);
    append(list, nullptr);
    auto* tail = append(list, &last);
    P::Destroy(storage);
    assert(first.released == 1 && last.released == 1);
    assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
    recycled(tail);
    P::Destroy(storage);
    for (unsigned i = 0; i < sizeof(storage); ++i)
        if (i < 0x34 || i >= 0x40) assert(storage[i] == 0xa5);
    standalone.IncRefCount();
    auto* node = ::new (list.m_kItemCount.Allocate()) P::Node{nullptr, nullptr, &standalone};
    ReleaseRefCountedNode(node);
    assert(standalone.released == 1);
    recycled(node);
    delete lights;
    assert(!refs);
#ifdef FNV_TEST_TARGET_DEVICE
    HWND window = CreateWindowExW(0,L"STATIC",L"Win32 clear test",WS_OVERLAPPEDWINDOW,
                                  0,0,128,128,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    assert(window);
    checkPixels(window, false);
    checkPixels(window, true);
    DestroyWindow(window);
#endif
}
'''


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, help='Reuse a prepared Win32 source tree read-only')
    parser.add_argument('--device', action='store_true', help='Run D3D9/9Ex hidden-window clear readback')
    args = parser.parse_args()
    run(args.tree.resolve() if args.tree else None, device=args.device)
