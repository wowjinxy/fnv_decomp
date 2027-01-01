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

static unsigned transforms;
static unsigned states, worldIndex;
static D3DMATRIX submitted;
static unsigned stateIDs[32], stateValues[32];
static HRESULT __stdcall recordState(Handle* h, D3DRENDERSTATETYPE key, DWORD value)
{
    assert(h == &device && states < 32);
    stateIDs[states] = key;
    stateValues[states++] = value;
    return S_OK;
}
static HRESULT __stdcall recordTransform(Handle* h, D3DTRANSFORMSTATETYPE key, const D3DMATRIX* input)
{
    assert(h == &device && key == D3DTS_WORLDMATRIX(worldIndex));
    if (input->_44 == -1) {
        assert(input->_11 == float(3 - worldIndex));
        ++worldIndex;
    }
    submitted = *input;
    ++transforms;
    return E_FAIL; // PC continues even if SetTransform fails.
}
#include "fnv_win32_shader_dispatch.inl"

static unsigned legacyStage;
static void __fastcall legacyBlend(void*, void*, unsigned count)
{
    assert(!legacyStage && !count);
    ++legacyStage;
}
static void __fastcall legacyNormalize(void*, void*, NiTransform& world)
{
    assert(legacyStage == 1 && submitted._11 == world.m_fScale);
    ++legacyStage;
    world.m_fScale = 4; // the camera vectors must use the post-callback value
}

static void checkWorld(NiD3DShader* shader, NiDX9Renderer* renderer)
{
    auto& r = *renderer;
    assert(transforms == 4 && states == 2 && stateIDs[0] == D3DRS_VERTEXBLEND && !stateValues[0]);
    assert(stateIDs[1] == D3DRS_NORMALIZENORMALS && stateValues[1]);
    NiTransform world;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            world.m_Rotate.m_pEntry[row][col] = row == col ? 1.f : 0.f;
    world.m_fScale = 1;
    world.m_Translate.x = 9;
    world.m_Translate.y = 12;
    world.m_Translate.z = 24;
    DAT_011f474c.x = 5;
    DAT_011f474c.y = 6;
    DAT_011f474c.z = 17;
    FnvWorld::SetModelTransform(renderer, nullptr, &world, false);
    assert(r.kD3DWorld[12] == 4 && r.kD3DWorld[13] == 6 && r.kD3DWorld[14] == 7);
    assert(transforms == 4 && states == 3 && stateIDs[2] == D3DRS_NORMALIZENORMALS && !stateValues[2]);
    shader->m_uiCurrentPass = 1;
    auto apply = [&](void* skin, void* part) {
        assert(!SetupTransformations(shader, nullptr, nullptr, skin, part,
            nullptr, nullptr, nullptr, &world, nullptr));
    };
    world.m_Translate.x = 18;
    apply(nullptr, nullptr);
    assert(transforms == 4 && r.kD3DWorld[12] == 4);
    r.m_bBatchRendering = true;
    apply(nullptr, nullptr);
    assert(transforms == 5 && submitted._41 == 13);
    r.m_bBatchRendering = false;
    Packet<NiSkinPartition::Partition> partition;
    auto* part = partition.get();
    part->m_usBonesPerVertex = 3;
    part->m_usBones = 5;
    world.m_Translate.z = 27;
    apply(nullptr, part);
    assert(transforms == 5 && states == 4 && stateIDs[3] == D3DRS_VERTEXBLEND &&
           stateValues[3] == D3DVBF_2WEIGHTS && r.kD3DWorld[14] == 10);
    unsigned short palette[] = {3, 2, 1, 0};
    D3DMATRIX matrices[4]{};
    for (unsigned i = 0; i < 4; ++i) {
        matrices[i]._11 = float(i);
        matrices[i]._44 = -1;
    }
    struct Skin { unsigned pad[10]; D3DMATRIX* data; } skin{{}, matrices};
    part->m_usBones = 2;
    part->m_pusBones = palette;
    apply(&skin, part);
    assert(transforms == 9 && worldIndex == 4 && states == 4);
    worldIndex = 0;
    void* slots[13]{};
    slots[11] = reinterpret_cast<void*>(&legacyBlend);
    slots[12] = reinterpret_cast<void*>(&legacyNormalize);
    void** table = slots;
    auto* old = r.pRenderState;
    r.pRenderState = reinterpret_cast<FnvStartup::DX9RenderState*>(&table);
    shader->m_pkD3DRenderState = reinterpret_cast<ShaderPassRenderer*>(&table);
    FnvStartup::shaderServiceRenderer = nullptr;
    shader->m_uiCurrentPass = 0;
    apply(nullptr, nullptr);
    assert(legacyStage == 2 && transforms == 10 && states == 4);
    assert(r.modelRight[2] == 4 && r.modelUp[1] == 4 && r.kD3DWorld[0] == 1);
    r.pRenderState = old;
    shader->m_pkD3DRenderState = reinterpret_cast<ShaderPassRenderer*>(old);
    FnvStartup::shaderServiceRenderer = renderer;
}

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
    FnvWorld::ResetCamera(*renderer);
    assert(!DAT_011f474c.x && !DAT_011f474c.y && !DAT_011f474c.z);
    const unsigned before = transforms;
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
        assert(transforms == before + i + 1 && submitted._44 == 1);
        assert(submitted._41 == 0.6174809933f && submitted._42 == 0.1700186133f &&
               submitted._43 == -0.0402539149f);
        for (int j = 0; j < 3; ++j) {
            assert(renderer->modelRight[j] == 3 * (7 + j) && renderer->modelUp[j] == 3 * (4 + j));
            for (int k = 0; k < 3; ++k)
                assert(submitted.m[j][k] == 3 * (3 * k + j + 1));
            assert(submitted.m[j][3] == 0);
        }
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
    devSlots[44] = reinterpret_cast<void*>(&recordTransform);
    devSlots[57] = reinterpret_cast<void*>(&recordState);
    Packet<NiDX9Renderer> rp;
    Packet<NiRenderTargetGroup> target;
    auto* renderer = rp.get();
    renderer->pD3DDevice = reinterpret_cast<IDirect3DDevice9*>(&device);
    FnvStartup::DX9RenderState state(*renderer->pD3DDevice);
    FnvStartup::shaderServiceRenderer = renderer;
    renderer->pRenderState = &state;
    FnvRendererShaders::Initialize(reinterpret_cast<GraphicsRenderer*>(renderer));
    NiD3DShaderDeclaration__SDMInit();
    {
        NiDX9VertexBufferManager buffers(*renderer->pD3DDevice);
        manager = &buffers;
        for (bool retry : {false, true}) {
            NiRenderer::ms_pRenderer = retry ? nullptr : renderer;
            assert(FnvStartup::FinishRendererResources({}, {renderer}, *target.get()) == renderer);
            checkShader(renderer->m_spErrorShader, renderer, retry);
            if (retry)
                checkWorld(static_cast<NiD3DShader*>(renderer->m_spErrorShader), renderer);
            NiRenderer::ms_pRenderer = nullptr;
            renderer->m_spErrorShader->DecRefCount();
            renderer->m_spErrorShader = nullptr;
            assert(!DAT_0126f74c && device.refs == 1 && !decl.refs);
            NiGlobalStringTable_FreeUnusedStrings();
        }
    }
    DestroyBucketTable();
    StopPools();
    assert(factories == 2 && lookups == 4 && transforms == 10 && created == 2);
    assert(!device.refs && !decl.refs && !NiRefObject::ms_lObjectCount);
}
