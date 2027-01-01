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
        '#include "fnv_dx9_pixel_format.h"\n#include <utility>',
        method((ROOT / 'tools/x64/fnv_native_nipixelformat.inl').read_text(), 'NiPixelFormat::NiPixelFormat()'),
        ni[ni.index('Ni2DBuffer::RendererData::RendererData()'):ni.index('const NiRTTI* Ni2DBuffer::GetRTTI()')],
        dx[dx.index('namespace {\n#if defined(_M_IX86)\nconst NiRTTI onscreenType'):dx.index('template<class Buffer>')] + '}',
        dx[dx.index('const NiRTTI NiDX92DBufferData::ms_RTTI'):dx.index('NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(')],
        BINDINGS,
        method(lifecycle, 'void NiDX9Renderer::DropPresentedTargets()'),
        method(lifecycle, 'bool NiDX9Renderer::BeginScene()'),
        method(lifecycle, 'bool NiDX9Renderer::EndScene()'),
        method(lifecycle, 'bool NiDX9Renderer::DisplayFrame()'),
        method(lifecycle, 'bool NiDX9Renderer::EndUsingRenderTargetGroup()'),
        method(lifecycle, 'bool NiDX9Renderer::BeginOffScreenFrame()'),
        method(lifecycle, 'bool NiDX9Renderer::EndOffScreenFrame()'),
        TEST,
    ])


def run(tree=None):
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='presented-targets-') as folder:
        work = Path(folder)
        if tree is None:
            tree = work / 'sources'
            prepare_selected_tree(ROOT, tree, [], 'x86')
        allocator = compile_allocator(cl, env, work, tree)
        (work / 'targets.cpp').write_text(fixture(), encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = work / (mode + '.exe')
            try:
                subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/Gy', '/bigobj', '/std:c++17',
                                '/permissive', '/Zc:sizedDealloc-', '/' + mode,
                                '/I' + str(ROOT / 'tools/x64'), '/I' + str(tree / 'include'),
                                '/FI' + str(tree / 'include/fnv_x64.h'), 'targets.cpp', allocator,
                                '/Fe:' + str(exe), '/link', '/OPT:REF'],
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
struct RecordedGroup {
    NiDX92DBufferData* buffers[4];
    unsigned vf41() { return 4; }
    void* GetBufferRendererData(unsigned i) { return buffers[i]; }
};
static unsigned advanced;
struct NiDX9Renderer {
    IDirect3DDevice9* pD3DDevice;
    NiDX9LightManager* pLightManager;
    alignas(void*) unsigned char _undescribed_8CC[0x54];
    bool HandleDeviceLost() { return ready; }
    void PerformPrecache() { assert(!lights->cached); ++precaches; }
    bool m_deviceLost = false;
    unsigned m_targetBinding = 0, m_eFrameState = 0;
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
    native.m_targetBinding = 7;
    native.m_deviceLost = true;
    assert(native.EndUsingRenderTargetGroup() && !resolves && !list.m_pkHead);
    assert(native.pCurrentRenderTargetGroup == &group && native.m_targetBinding == 7);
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
}
'''


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, help='Reuse a prepared Win32 source tree read-only')
    args = parser.parse_args()
    run(args.tree.resolve() if args.tree else None)
