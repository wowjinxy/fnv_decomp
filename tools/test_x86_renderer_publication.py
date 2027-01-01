"""Win32 A62B42/004DAA55: a borrowed renderer during setup, a counted owner on success."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    renderer = source('src/fallout_shared/renderer.cpp')
    locks = (ROOT / 'tools/x64/fnv_native_renderer_lock.inl').read_text(encoding='latin1')
    dx9 = (ROOT / 'tools/x64/fnv_native_dx9_renderer.inl').read_text(encoding='latin1')
    start = renderer.index('namespace {\nNiDX9Renderer* renderer;')
    end = renderer.index('long FnvStartup::TestRendererDevice()', start)
    publish = renderer.index('auto* initialized = FnvStartup::FinishRendererResources(')
    published = renderer.index('        ::DAT_01189468 = device.caps.', publish)
    check('renderer_publication', '\n'.join([
        SETUP,
        method(locks, 'NiRenderer::NiRenderer()'),
        method(locks, 'NiRenderer::~NiRenderer()'),
        renderer[start:end],
        method(dx9, 'NiDX9Renderer* FnvStartup::FinishRendererResources('),
        'static bool Start() {',
        renderer[publish:published],
        '    return true;\n}',
        TEST,
    ]))


SETUP = r'''
#include <atomic>
#include <cassert>
#include <memory>
#include <thread>

struct NiDX9Renderer;
static int locks, stage, failAt, destroyed, registrations;
static bool reenter;
struct CRITICAL_SECTION {};
static void InitializeCriticalSection(CRITICAL_SECTION*);
static void DeleteCriticalSection(CRITICAL_SECTION*);
struct NiRefObject {
    void DecRefCount();
};
struct NiObject : NiRefObject {};
struct NiShader : NiRefObject {};
struct NiRenderer {
    static NiRenderer* ms_pRenderer;
    NiObject* m_spAccum;
    void *m_pkCurrProp, *m_pkCurrEffects;
    NiShader* m_spErrorShader;
    unsigned m_eFrameState, m_uiFrameID;
    bool m_bRenderTargetGroupActive, m_bBatchRendering;
    CRITICAL_SECTION m_kRendererLock[1], m_kPrecacheCriticalSection[1], m_kSourceDataCriticalSection[1];
    NiRenderer();
    ~NiRenderer();
};
NiRenderer* NiRenderer::ms_pRenderer;
struct NiRenderTargetGroup {
    bool GetBuffer_00ee84f0(unsigned);
} target;
static auto* defaultGroup = &target;
struct NiDX9IndexBufferManager { explicit NiDX9IndexBufferManager(int) {} };
namespace FnvStartup {
    struct DeviceRequest {};
    struct NativeRenderDevice { int api, device; };
    static NiDX9Renderer* shaderServiceRenderer;
    bool HasRenderer() noexcept;
    NiDX9Renderer* FinishRendererResources(const DeviceRequest&, const NativeRenderDevice&, NiRenderTargetGroup&);
}
static FnvStartup::DeviceRequest request;
static FnvStartup::NativeRenderDevice device{1, 1};
namespace FnvTextures { void RegisterDX9Loader(); }
struct NiDX9Renderer : NiRenderer {
    struct State { bool servicesStarted = false; } state;
    State* m_nativeDevice = &state;
    NiDX9IndexBufferManager* m_indexBuffers = nullptr;
    NiRenderTargetGroup* pCurrentRenderTargetGroup = nullptr;
    unsigned refs = 0;
    NiDX9Renderer(const FnvStartup::DeviceRequest&, const FnvStartup::NativeRenderDevice&, NiRenderTargetGroup&);
    ~NiDX9Renderer();
    void IncRefCount();
    void DecRefCount() { assert(refs); if (!--refs) delete this; }
    bool Step();
    bool CreateTextureFormatTablesAndErrorTexture() { return Step(); }
    bool CreateRenderState() { return Step(); }
    bool BindShaderProgramFactory() {
        if (!Step()) return false;
        FnvStartup::shaderServiceRenderer = this;
        return true;
    }
    bool BindShaderMaterialLibraries() { assert(state.servicesStarted); return Step(); }
    bool CreateVertexBufferManager() { return Step(); }
    bool CreateTextureManager() { return Step(); }
    bool CreateGeometryGroups() { return Step(); }
    bool CreateLightManager() { return Step(); }
    bool InitializeDefaultView() { assert(pCurrentRenderTargetGroup == &target); return Step(); }
    bool CreateErrorShader();
};
'''

TEST = r'''
static NiShader shader;
static NiObject accumulator;
static int releases;
static bool expectOwner;
static void InitializeCriticalSection(CRITICAL_SECTION*) {
    assert(!NiRenderer::ms_pRenderer && !FnvStartup::HasRenderer());
    ++locks;
}
static void DeleteCriticalSection(CRITICAL_SECTION*) {
    assert(!NiRenderer::ms_pRenderer && locks > 0);
    --locks;
}
void NiRefObject::DecRefCount() {
    assert(!locks && !NiRenderer::ms_pRenderer && FnvStartup::HasRenderer() == expectOwner);
    if (!releases) assert(this == &shader);
    else assert(this == &accumulator && releases == 1);
    ++releases;
}
bool NiRenderTargetGroup::GetBuffer_00ee84f0(unsigned) {
    if (reenter) {
        reenter = false;
        // No global pointer is set yet. Concurrent setup must still fail.
        std::thread concurrent([] { assert(!Start()); });
        concurrent.join();
    }
    return true;
}
NiDX9Renderer::NiDX9Renderer(const FnvStartup::DeviceRequest&, const FnvStartup::NativeRenderDevice&,
                             NiRenderTargetGroup&) {
    assert(ms_pRenderer == this && locks == 3 && !FnvStartup::HasRenderer());
    if (failAt == -1) throw 17;
}
bool NiDX9Renderer::Step() {
    assert(!FnvStartup::HasRenderer() && !refs && ms_pRenderer == this && locks == 3);
    return ++stage != failAt;
}
bool NiDX9Renderer::CreateErrorShader() {
    assert(!pCurrentRenderTargetGroup && FnvStartup::shaderServiceRenderer == this);
    m_spErrorShader = &shader;
    m_spAccum = &accumulator;
    return Step();
}
void FnvTextures::RegisterDX9Loader() {
    assert(!FnvStartup::HasRenderer() && NiRenderer::ms_pRenderer && stage == 10);
    ++registrations;
}
void NiDX9Renderer::IncRefCount() {
    assert(ms_pRenderer == this && renderer == this && registrations);
    ++refs;
}
NiDX9Renderer::~NiDX9Renderer() {
    assert(ms_pRenderer == this && locks == 3 && !refs);
    assert(Renderer_GetNIRenderer() == (expectOwner ? this : nullptr));
    FnvStartup::shaderServiceRenderer = nullptr;
    delete m_indexBuffers;
    ++destroyed;
}
static void Empty() {
    assert(!FnvStartup::HasRenderer() && !NiRenderer::ms_pRenderer);
    assert(!FnvStartup::shaderServiceRenderer && !locks);
}
int main() {
    device.device = 0;
    assert(!Start());
    device.device = 1;
    failAt = -1;
    try { Start(); assert(false); }
    catch (int error) { assert(error == 17); }
    Empty();
    for (failAt = 1; failAt <= 10; ++failAt) {
        stage = 0;
        assert(!Start() && stage == failAt && destroyed == failAt && !registrations);
        Empty();
    }
    assert(releases == 2);
    reenter = true;
    for (int extra = 0; extra <= 1; ++extra) {
        stage = releases = 0;
        assert(Start() && !reenter);
        auto* current = Renderer_GetNIRenderer();
        assert(current && current == NiRenderer::ms_pRenderer && current->refs == 1);
        SetNativeRenderer(current);
        assert(!Start() && current->refs == 1 && Renderer_GetNIRenderer() == current);
        expectOwner = !extra;
        if (extra) current->IncRefCount();
        SetNativeRenderer(nullptr);
        if (extra) {
            assert(!FnvStartup::HasRenderer() && NiRenderer::ms_pRenderer == current);
            assert(!Start() && !releases && current->refs == 1);
            current->DecRefCount();
        }
        Empty();
        assert(releases == 2 && destroyed == 11 + extra && registrations == extra + 1);
    }
}
'''


if __name__ == '__main__':
    run()
