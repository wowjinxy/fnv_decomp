// The real shader vtable with fail-fast boundaries for unrelated draw slots.
#include "NiD3DShaderConstantMap.h"
#include "NiRenderTargetGroup.h"
#include "NiD3DPixelShader.h"
#include "NiD3DVertexShader.h"
#include "fnv_win32_error_shader.inl"
void StartPools();
void StopPools();
NiRenderer* NiRenderer::ms_pRenderer;
static unsigned lookups, factories;
static void* factorySlots[8];
static void** factory = factorySlots;
static NiShader* __fastcall findShader(void*, int, const char* name, unsigned index)
{
    assert(!DAT_0126f74c && !strcmp(name, "NiDX9ErrorShader"));
    assert(index == (lookups % 2 ? ~0u : 0));
    ++lookups;
    return nullptr;
}
void* NiD3DShaderFactory_GetD3DShaderFactory() { return &factory; }
NiShaderFactory* NiShaderFactory::GetInstance()
{
    ++factories;
    return reinterpret_cast<NiShaderFactory*>(&factory);
}

struct GeometryQ;
struct SkinPartitionQ;
struct GeomBufferDataQ;
static bool SetupGeometry(...) { std::abort(); }
static unsigned SetupGeometryShader(...) { std::abort(); }
static unsigned UpdateGeometryEffects(...) { std::abort(); }
static int GetPassCount(...) { std::abort(); }
static void UnloadShader(...) { std::abort(); }
static void* PrepareShaderAndStreams(...) { std::abort(); }
namespace fnv_00e811d0 { static unsigned RenderPartitionedSkinGeometry(...) { std::abort(); } }
void NiD3DShader::ResetPasses() { std::abort(); }
void NiD3DShader::RecreateRendererData() { std::abort(); }

static const NiTransform* original;
static unsigned transforms;
static unsigned SetupTransformations(NiD3DShader*, void*, NiGeometry*, NiSkinInstance* skin,
    NiSkinPartition::Partition* partition, NiGeometryBufferData*, NiPropertyState*, NiDynamicEffectState*,
    NiTransform* world, NiBound* bound)
{
    assert(!skin && !partition && world != original && world->m_fScale == 3 && bound->m_fRadius == 10);
    assert(!memcmp(&world->m_Rotate, &original->m_Rotate, sizeof(world->m_Rotate)));
    assert(world->m_Translate.x == 0.6174809933f && world->m_Translate.y == 0.1700186133f &&
           world->m_Translate.z == -0.0402539149f);
    ++transforms;
    return 0;
}
#include "fnv_win32_shader_dispatch.inl"

// Supply the private factory's existing friend boundary, not an alternate
// CreateErrorShader or a reimplementation of its call order.
namespace FnvStartup {
struct DeviceRequest {};
struct NativeRenderDevice { NiDX9Renderer* renderer; };
NiDX9Renderer* FinishRendererResources(const DeviceRequest&, const NativeRenderDevice& arg, NiRenderTargetGroup&)
{
    return arg.renderer->CreateErrorShader() ? arg.renderer : nullptr;
}
}

__declspec(noinline) static void checkShader(NiShader* base, NiDX9Renderer* renderer, bool retry)
{
    auto* shader = static_cast<NiDX9ErrorShader*>(base);
    assert(base->GetRTTI() == &NiDX9ErrorShader::ms_RTTI);
    assert(base->GetRTTI()->m_pkBaseRTTI == &FnvShaderTypes::d3d);
    assert(!strcmp(base->GetRTTI()->m_pcName, "NiDX9ErrorShader"));
    assert(!strcmp(base->GetFilename().m_kHandle, base->GetRTTI()->m_pcName));
    assert(shader->m_bIsBestImplementation && !shader->m_uiImplementation);
    assert(shader->m_pkPass && shader->m_pkPass == DAT_0126f74c && !shader->m_pkPass->m_uiRefCount);
    assert(base->GetRefCount() == 1 && base->IsFormInitialized() != retry);
    if (retry) {
        assert(device.refs == 1 && !shader->m_spShaderDecl.m_pObject && !base->Initialize());
        NiRenderer::ms_pRenderer = renderer;
        assert(base->Initialize());
    }
    auto* declaration = shader->SelectVertexDeclaration();
    assert(declaration && declaration->GetRefCount() == 1 && device.refs == 3);
    assert(base->Initialize() && declaration == shader->SelectVertexDeclaration() && device.refs == 3);
    assert(shader->m_pkD3DRenderer == reinterpret_cast<GraphicsRenderer*>(renderer));
    assert(shader->m_pkD3DRenderState == reinterpret_cast<ShaderPassRenderer*>(renderer->pRenderState));
    assert(declaration->GetVertexStride(0) == 12 && size == 2);
    assert(elements[0].Usage == D3DDECLUSAGE_POSITION && elements[0].Type == D3DDECLTYPE_FLOAT3);
    assert(elements[1].Stream == 0xff && elements[1].Type == D3DDECLTYPE_UNUSED);
    BindErrorShader(renderer->m_spErrorShader, nullptr);
    BindErrorShader(renderer->m_spErrorShader, shader);
    assert(renderer->m_spErrorShader == shader && base->GetRefCount() == 1);

    NiBound bound;
    bound.m_kCenter.x = bound.m_kCenter.y = bound.m_kCenter.z = 0;
    bound.m_fRadius = 10;
    NiTransform world;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            world.m_Rotate.m_pEntry[i][j] = float(i * 3 + j + 1);
    world.m_Translate.x = world.m_Translate.y = world.m_Translate.z = 0;
    world.m_fScale = 3;
    original = &world;
    for (int i = 0; i < 2; ++i) {
        std::srand(1);
        assert(!base->SetupGeometryShader(nullptr, nullptr, nullptr, nullptr, nullptr, world, bound));
        auto* group = shader->m_pkPass->m_pkRenderStateGroup;
        assert(!shader->m_pkRenderStateGroup && group && group->savedCount == 5 && !group->ordinaryCount);
        auto* entry = group->saved;
        for (unsigned id : {52u, 15u, 27u, 29u, 60u}) {
            assert(entry && entry->state == id && entry->value == (id == 60 ? 0xff80c798 : 0));
            entry = entry->older;
        }
        assert(!entry);
        assert(!base->RenderPartitionedSkinGeometry(nullptr, reinterpret_cast<NiSkinInstance*>(1),
            reinterpret_cast<NiSkinPartition::Partition*>(1), nullptr, nullptr, nullptr, world, bound));
        assert(!world.m_Translate.x && !world.m_Translate.y && !world.m_Translate.z);
        assert(std::rand() == 11478);
    }
    D3DRenderStateGroup::ReleaseRenderStateGroup(shader->m_pkPass->m_pkRenderStateGroup);
    shader->m_pkPass->m_pkRenderStateGroup = nullptr;
}

int main()
{
    StartPools();
    factorySlots[3] = reinterpret_cast<void*>(&findShader);
    devSlots[1] = declSlots[1] = reinterpret_cast<void*>(&retain);
    devSlots[2] = declSlots[2] = reinterpret_cast<void*>(&drop);
    devSlots[86] = reinterpret_cast<void*>(&createDecl);
    Packet<NiDX9Renderer> rp;
    Packet<NiRenderTargetGroup> target;
    auto* renderer = rp.get();
    renderer->pD3DDevice = reinterpret_cast<IDirect3DDevice9*>(&device);
    renderer->pRenderState = reinterpret_cast<FnvStartup::DX9RenderState*>(0x100);
    FnvRendererShaders::Initialize(reinterpret_cast<GraphicsRenderer*>(renderer));
    NiD3DShaderDeclaration__SDMInit();
    {
        NiDX9VertexBufferManager buffers(*renderer->pD3DDevice);
        manager = &buffers;
        for (bool retry : {false, true}) {
            NiRenderer::ms_pRenderer = retry ? nullptr : renderer;
            assert(FnvStartup::FinishRendererResources({}, {renderer}, *target.get()) == renderer);
            checkShader(renderer->m_spErrorShader, renderer, retry);
            NiRenderer::ms_pRenderer = nullptr;
            renderer->m_spErrorShader->DecRefCount();
            renderer->m_spErrorShader = nullptr;
            assert(!DAT_0126f74c && device.refs == 1 && !decl.refs);
            NiGlobalStringTable_FreeUnusedStrings();
        }
    }
    DestroyBucketTable();
    StopPools();
    assert(factories == 2 && lookups == 4 && transforms == 4 && created == 2);
    assert(!device.refs && !decl.refs && !NiRefObject::ms_lObjectCount);
}
