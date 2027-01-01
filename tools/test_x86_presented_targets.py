"""Verify E74F40 / E74D40 reference lifetimes, device gates and slot reuse."""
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
        legacy,
        BINDINGS,
        method(lifecycle, 'void NiDX9Renderer::DropPresentedTargets()'),
        method(lifecycle, 'bool NiDX9Renderer::BeginScene()'),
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
void Rend74::NiDX9Renderer_PerformPrecache() { assert(!lights->cached); ++precaches; }
struct NiDX9Renderer {
    IDirect3DDevice9* pD3DDevice;
    NiDX9LightManager* pLightManager;
    alignas(void*) unsigned char _undescribed_8CC[0x54];
    bool HandleDeviceLost() { return ready; }
    void PerformPrecache() { assert(!lights->cached); ++precaches; }
    bool BeginScene();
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

int main()
{
    slots[1] = (void*)add;
    slots[2] = (void*)release;
    slots[41] = (void*)begin;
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
