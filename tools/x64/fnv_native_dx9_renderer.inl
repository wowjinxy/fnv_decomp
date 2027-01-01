// Native object ownership and the factory chain starting at PC 0x00e73415.
#include "NiDX9Renderer.h"
#if defined(_M_IX86)
#include <atomic>
#include "fnv_win32_shader_system.h"
#include "fnv_win32_d3d9_loader.h"
#include "fnv_win32_registered_shaders.h"
#include "fnv_win32_geometry_manager.h"
#include "fnv_win32_light_manager.h"
#include "fnv_win32_texture_loaders.h"
#include "fnv_win32_precache.inl"
#include "fnv_win32_precache_upload.inl"
static_assert(offsetof(NiDX9Renderer, pRenderState) == 0x8b8);
static_assert(offsetof(NiDX9Renderer, pLightManager) == 0x8c8);

bool NiDX9Renderer::CreateLightManager()
{
    pLightManager = NiDX9LightManager::Create(pRenderState, pD3DDevice);
    return pLightManager != nullptr;
}

void NiDX9Renderer::PurgeEffect(NiDynamicEffect* effect)
{
    pLightManager->PurgeEffect(effect);
}
extern "C" void __cdecl RunRegistryHandlers() throw();
void __cdecl NiD3DPass_SetMaxTextureBlendStages(int);
void __cdecl NiD3DPass_SetMaxSimultaneousTextures(int);
void __cdecl NiD3DPass_SetMaxSamplers(int);
static_assert(offsetof(NiDX9Renderer, _undescribed_8CC) + 0x40 == 0x90c);
static_assert(offsetof(NiDX9Renderer, kD3DView) == 0x980);
static_assert(offsetof(NiDX9Renderer, pGeometryGroupManager) == 0x8ac);
static_assert(offsetof(NiDX9Renderer, m_unsharedGroup) == 0x8b0);
static_assert(offsetof(NiDX9Renderer, m_dynamicGroup) == 0x8b4);

// E7351F..E7357B. Borrow the vertex buffer manager, not the declaration manager.
bool NiDX9Renderer::CreateGeometryGroups()
{
    pGeometryGroupManager = NiD3DGeometryGroupManager::Create(pD3DDevice, m_vertexBuffers);
    pGeometryGroupManager->SetFlag((GetFlags() & 2) != 0);
    m_unsharedGroup = pGeometryGroupManager->CreateGroup(NiGeometryGroupManager::UNSHARED);
    m_dynamicGroup = pGeometryGroupManager->CreateGroup(NiGeometryGroupManager::DYNAMIC);
    return m_unsharedGroup && m_dynamicGroup;
}

// PC 010EE4BC slot 84 -> 00A89AF0 (ret 4). DX9 requires no palette data.
void NiDX9Renderer::CreatePaletteData(NiPalette*) {}
#endif
#include "BSShaderStage.h"
#include "NiColor.h"
#include "NiColorA.h"
#include "NiDepthStencilBuffer.h"
#include "NiD3DPass.h"
#include "NiDX92DBufferData.h"
#include "NiRTTI.h"
#include "fnv_d3d9_device.h"
#include "fnv_dx9_default_view.h"
#include "fnv_dx9_index_buffers.h"
#include "fnv_dx9_pixel_format.h"
#include "fnv_dx9_program_factory.h"
#include "fnv_dx9_render_state.h"
#include "fnv_dx9_render_state_bridge.h"
#include "fnv_file_finder.h"
#include "fnv_shader_package_bridge.h"
#include "fnv_native_dx9_source_textures.inl"
#include <cstdio>
#include <limits>
#include <memory>
#include <unordered_map>

struct FnvStartup::RendererDeviceState {
    DeviceRequest request;
    IDirect3D9* api;
    D3DPRESENT_PARAMETERS presentation;
    D3DCAPS9 caps;
    D3DADAPTER_IDENTIFIER9 adapter;
    D3DFORMAT adapterFormat;
    DWORD behavior;
    // The primary back buffer is held by the renderer. Swap-chain work can
    // register each additional window with the same typed lookup.
    std::unordered_map<HWND, NiRenderTargetGroup*> windowTargets;
    mutable char driverInfo[512]{};
    bool servicesStarted = false;
    std::unique_ptr<RendererTextureDefaults> textureDefaults;
    DX9DefaultView defaultView{};
    std::unique_ptr<DX9RenderState> renderState;
    std::unique_ptr<DX9ProgramFactory> programFactory;
};

extern "C" {
void* DAT_0126f710 = nullptr;
FnvStartup::DX9RenderState* DAT_0126f714 = nullptr;
}

namespace FnvStartup {
namespace {
NiDX9Renderer* shaderServiceRenderer = nullptr;
DX9ProgramFactory* shaderProgramFactory = nullptr;
}

bool OpenStartupShaderPackage(int index)
{
    // PC 0x00b7ff40: this is relative to the game directory, not the user's
    // profile directory, and package selection is made after GPU detection.
    char name[64]{};
    if (!shaderProgramFactory || index <= 0 || index > 19)
        return false;
    shaderProgramFactory->ClosePackage();
    std::snprintf(name, sizeof(name), "Data\\Shaders\\shaderpackage%03d.sdp", index);
    char path[260]{};
    return ResolveLooseFile(name, path, 0) && shaderProgramFactory->OpenPackage(path);
}

void CloseStartupShaderPackage()
{
    if (shaderProgramFactory)
        shaderProgramFactory->ClosePackage();
}
ShaderCode StartupVertexShaderCode(const char* name)
{
    return shaderProgramFactory ? shaderProgramFactory->Lookup(name, true) : ShaderCode{};
}
ShaderCode StartupPixelShaderCode(const char* name)
{
    return shaderProgramFactory ? shaderProgramFactory->Lookup(name, false) : ShaderCode{};
}

NiD3DVertexShader* BuildVertexProgram(const char* name, const char* profile, ShaderCode code)
{
    return shaderProgramFactory ? shaderProgramFactory->CreateVertex(name, profile, std::move(code)) : nullptr;
}
NiD3DPixelShader* BuildPixelProgram(const char* name, const char* profile, ShaderCode code)
{
    return shaderProgramFactory ? shaderProgramFactory->CreatePixel(name, profile, std::move(code)) : nullptr;
}
IDirect3DDevice9* ActiveProgramDevice() noexcept
{
    return shaderServiceRenderer ? shaderServiceRenderer->pD3DDevice : nullptr;
}
}

void _NiFree_00aa10f0(void*);
#if defined(_M_IX86)
#include "fnv_win32_world.inl"

void NiDX9LightManager::SetState(unsigned id, unsigned value)
{
    // Only the native renderer publishes this binding. Never index a
    // DX9RenderState as a retail virtual table (or vice versa).
    auto* renderer = FnvStartup::shaderServiceRenderer;
    if (renderer && renderer->pRenderState == state) {
        renderer->pRenderState->SetLightState(static_cast<D3DRENDERSTATETYPE>(id), value);
        return;
    }
    using Setter = void(__thiscall*)(void*, unsigned, unsigned, unsigned, unsigned);
    (*reinterpret_cast<Setter**>(state))[26](state, id, value, 0, 0);
}
#endif
void FnvStartup::FreeLegacyShaderCode(void* code) noexcept
{
    if (code)
        _NiFree_00aa10f0(code);
}

namespace FnvStartup {
void SetRenderState(DX9RenderState* state, unsigned id, unsigned value, bool save, bool lock) noexcept
{
    if (state)
        state->SetState(id, value, save, lock);
}

void SetBlend(DX9RenderState* state, unsigned source, unsigned destination) noexcept
{
    if (state)
        state->SetBlend(source, destination);
}

void RestoreRenderState(DX9RenderState* state, unsigned id) noexcept
{
    if (state)
        state->RestoreState(id);
}

void SetCullMode(DX9RenderState* state, unsigned mode) noexcept
{
    if (state)
        state->SetCullMode(mode);
}

void SetNonUnitScale(DX9RenderState* state, bool scaled) noexcept
{
    if (state)
        state->SetNonUnitScale(scaled);
}
}

namespace {
unsigned mipmapSkipLevel; // 0x0126efc0, engine-wide rather than per-renderer

unsigned RendererFlags(const D3DCAPS9& caps)
{
    // PC 0x00e6c2a8. 0x5d4/0x5d5 select a texture stage limit on an
    // alternate path; this factory uses the normal PC caps path.
    unsigned flags = (caps.TextureCaps & D3DPTEXTURECAPS_POW2)
        ? ((caps.TextureCaps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL) ? 4u : 0u) : 8u;
    if (caps.MaxVertexBlendMatrices >= 4)
        flags |= 2;
    return flags;
}

unsigned char PackColorChannel(float value)
{
    // 0x00e75840/0x00e758f0 truncate value*255 and keep the low byte.
    const double scaled = static_cast<double>(value) * 255.0;
    if (!(scaled >= (std::numeric_limits<int>::min)() && scaled <= (std::numeric_limits<int>::max)()))
        return 0; // the PC conversion's indefinite integer has a zero low byte
    return static_cast<unsigned char>(static_cast<int>(scaled));
}

bool DescribeSurface(const Ni2DBuffer* buffer, D3DSURFACE_DESC& desc)
{
    const auto* data = buffer ? static_cast<const NiDX92DBufferData*>(buffer->m_spRendererData) : nullptr;
    return data && data->m_pkSurface && SUCCEEDED(data->m_pkSurface->GetDesc(&desc));
}
}

const NiRTTI NiDX9Renderer::ms_RTTI("NiDX9Renderer", &NiRenderer::ms_RTTI);
const NiRTTI* NiDX9Renderer::GetRTTI() const { return &ms_RTTI; } // PC 0x00e757b0

NiDX9VertexBufferManager* NiDX9Renderer::GetVertexBufferManager() const { return m_vertexBuffers; }
unsigned int NiDX9Renderer::GetMaxStreams() const { return m_nativeDevice->caps.MaxStreams; }

bool NiDX9Renderer::UsesSoftwareVertexProcessing() const
{
    // 0x00e73380: +0x5d4 is !HWVP, including mixed mode. +0x5d5 is MIXED separately.
    return (m_nativeDevice->behavior & D3DCREATE_HARDWARE_VERTEXPROCESSING) == 0;
}

NiDX9Renderer::NiDX9Renderer(const FnvStartup::DeviceRequest& request,
    const FnvStartup::NativeRenderDevice& device, NiRenderTargetGroup& group)
    : pD3DDevice(device.device), eDevType(device.caps.DeviceType), aucBackgroundColor{0x80, 0x80, 0x80, 0xff},
      fDepthClear(1.0f), uiStencilClear(0), uiFlags(RendererFlags(device.caps)),
      pDefaultRenderTargetGroup(&group), pCurrentRenderTargetGroup(nullptr),
      uiMaxBuffersPerRenderTargetGroup(device.caps.NumSimultaneousRTs),
      bIndependentBufferBitDepths((device.caps.PrimitiveMiscCaps & D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS) != 0),
      pGeometryGroupManager(nullptr), pRenderState(nullptr), pLightManager(nullptr), kD3DView{}, kD3DProj{},
      // PC 0x00e73206: width / height < 0.75 (not merely portrait).
      bVerticalDisplay(4ull * device.presentation.BackBufferWidth < 3ull * device.presentation.BackBufferHeight),
      m_nativeDevice(new FnvStartup::RendererDeviceState{request, device.api, device.presentation, device.caps,
          device.adapterIdentity, device.adapterFormat, device.behavior, {{request.deviceWindow, &group}}}),
      m_useD3D9Ex(device.isEx)
{
#if defined(_M_IX86)
    m_adapterIndex = request.adapter;
    m_depthCheckFormat = FnvAdditionalDepth::DisplayFormat(group.vf39(0)->m_uiRendererHint);
    // Native device creation bypasses E69460. Publish the same sticky
    // selector before the legacy texture and vertex-buffer consumers run.
    if (device.isEx)
        DAT_0126f0d0 = true;
    FnvPresentedTargets::Initialize(_undescribed_8CC);
    FnvRendererShaders::Initialize(reinterpret_cast<GraphicsRenderer*>(this));
#endif
    m_nativeDevice->api->AddRef();
    pD3DDevice->AddRef();
    group.IncRefCount();
}

NiDX9Renderer::~NiDX9Renderer()
{
#if defined(_M_IX86)
    FnvPrecache::Purge(m_prepack);
#endif
    // Managers must go before the device and before the counted target.
    if (m_nativeDevice->servicesStarted)
    {
#if defined(_M_IX86)
        // E75C91..E75CA2. Unload the borrowed shaders while the renderer,
        // program cache and all four device bindings are still live.
        RunRegistryHandlers();
        FnvRendererShaders::Purge(reinterpret_cast<GraphicsRenderer*>(this));
        NiD3DShaderInterface_ShutdownShaderSystem();
#endif
        // Remaining non-shader services still require their own cleanup.
        ReleaseRendererServices();
    }
#if defined(_M_IX86)
    // E75E9D..E75F0B. Remove empty groups before destroying the manager.
    delete m_vertexBuffers;
    m_vertexBuffers = nullptr;
    delete m_indexBuffers;
    m_indexBuffers = nullptr;
    if (pGeometryGroupManager)
    {
        pGeometryGroupManager->RemoveGroup(m_unsharedGroup);
        pGeometryGroupManager->RemoveGroup(m_dynamicGroup);
        delete pGeometryGroupManager;
        pGeometryGroupManager = nullptr;
    }
    delete m_textureManager;
#else
    delete m_textureManager;
    delete m_indexBuffers;
    delete m_vertexBuffers;
#endif
    DestroyNotifications();
    if (FnvStartup::shaderServiceRenderer == this)
    {
#if !defined(_M_IX86)
        NiD3DTextureStage_SetD3DRenderer(nullptr);
        BSStageState::groupRenderer = nullptr;
#endif
        FnvStartup::shaderProgramFactory = nullptr;
        FnvStartup::shaderServiceRenderer = nullptr;
    }
    if (DAT_0126f710 == this)
        NiD3DPass::SetActiveRenderer(nullptr);
    m_nativeDevice->programFactory.reset();
    pRenderState = nullptr;
    m_nativeDevice->renderState.reset();
#if defined(_M_IX86)
    // E75F47. The render-state object has already gone away.
    delete pLightManager;
    pLightManager = nullptr;
#endif
    m_nativeDevice->textureDefaults.reset();
    pDefaultRenderTargetGroup->DecRefCount();
    pD3DDevice->Release();
    m_nativeDevice->api->Release();
#if defined(_M_IX86)
    // E76004/E76011 also run when the renderer failed partway through Create.
    FnvTextures::RestoreDefaultLoader();
    FnvPresentedTargets::Destroy(_undescribed_8CC);
#endif
    delete m_nativeDevice;
}

NiDX9Renderer* FnvStartup::FinishRendererResources(const DeviceRequest& request,
    const NativeRenderDevice& device, NiRenderTargetGroup& group)
{
#if defined(_M_IX86)
    // The base constructor publishes a borrowed pointer. Reject concurrent
    // or reentrant creation before it can replace a live renderer, including
    // while an unsuccessful creation is still unwinding its device bindings.
    static std::atomic_flag creating = ATOMIC_FLAG_INIT;
    if (creating.test_and_set())
        return nullptr;
    struct CreationGuard { ~CreationGuard() { creating.clear(); } } guard;
    if (NiRenderer::ms_pRenderer || shaderServiceRenderer || HasRenderer())
        return nullptr;
#endif
    if (!device.api || !device.device || !group.GetBuffer_00ee84f0(0))
        return nullptr;
    std::unique_ptr<NiDX9Renderer> renderer(new NiDX9Renderer(request, device, group));
    if (!renderer->CreateTextureFormatTablesAndErrorTexture() || !renderer->CreateRenderState() ||
        !renderer->BindShaderProgramFactory())
        return nullptr;
    renderer->m_nativeDevice->servicesStarted = true;
    if (!renderer->BindShaderMaterialLibraries() || !renderer->CreateVertexBufferManager())
        return nullptr;
    renderer->m_indexBuffers = new NiDX9IndexBufferManager(device.device); // PC 0x00e734d9
    if (!renderer->CreateTextureManager() || !renderer->CreateGeometryGroups() || !renderer->CreateLightManager())
        return nullptr;
    renderer->pCurrentRenderTargetGroup = &group;
    const bool viewReady = renderer->InitializeDefaultView();
    renderer->pCurrentRenderTargetGroup = nullptr;
    if (!viewReady || !renderer->CreateErrorShader())
        return nullptr;
#if defined(_M_IX86)
    FnvTextures::RegisterDX9Loader(); // E762CF: only after successful creation
#else
    if (!renderer->RegisterPersistentTextureLoader())
        return nullptr;
#endif
    return renderer.release(); // Renderer_Init takes the game's counted reference.
}

bool NiDX9Renderer::CreateTextureFormatTablesAndErrorTexture()
{
    auto& state = *m_nativeDevice;
    state.textureDefaults = FnvStartup::CreateRendererTextureDefaults(*state.api, *pD3DDevice,
        state.request.adapter, state.caps.DeviceType, state.presentation.BackBufferFormat, m_useD3D9Ex);
    return state.textureDefaults != nullptr;
}

bool NiDX9Renderer::CreateTextureManager()
{
    m_textureManager = new NiDX9TextureManager(*pD3DDevice, m_useD3D9Ex);
    return m_textureManager != nullptr;
}

bool NiDX9Renderer::CreateRenderState() // PC 0x00e91590, state setup of 0x00e81940
{
    auto next = std::make_unique<FnvStartup::DX9RenderState>(*pD3DDevice);
#if !defined(_M_IX86)
    if (FAILED(next->Initialize(m_nativeDevice->caps)))
        return false;
#endif
    m_nativeDevice->renderState = std::move(next);
    pRenderState = m_nativeDevice->renderState.get();
    return true;
}

bool NiDX9Renderer::BindShaderProgramFactory()
{
    // Native package/bytecode ownership is independent of the PC program maps.
    if (FnvStartup::shaderServiceRenderer || !pRenderState)
        return false;
    m_nativeDevice->programFactory = std::make_unique<FnvStartup::DX9ProgramFactory>(*pD3DDevice);
#if defined(_M_IX86)
    const auto& caps = m_nativeDevice->caps;
    NiD3DPass_SetMaxTextureBlendStages(caps.MaxTextureBlendStages);
    NiD3DPass_SetMaxSimultaneousTextures(caps.MaxSimultaneousTextures);
    NiD3DPass_SetMaxSamplers(FnvStartup::DX9RenderState::SamplerCount(caps));
#endif
    BSStageState::InitializeTables();
    BSStageState::InitializeSamplers(m_nativeDevice->caps.TextureFilterCaps, m_nativeDevice->caps.TextureCaps);
#if !defined(_M_IX86)
    NiD3DTextureStage_SetD3DRenderer(this);
    BSStageState::groupRenderer = pRenderState;
    NiD3DPass::SetActiveRenderer(this);
#endif
    FnvStartup::shaderProgramFactory = m_nativeDevice->programFactory.get();
    FnvStartup::shaderServiceRenderer = this;
    return true;
}

#if defined(_M_IX86)
bool NiDX9Renderer::BindShaderMaterialLibraries()
{
    // E7349D -> E81940. The PC calls +100 on +8B8 (render state), not
    // on +288 (D3D device). The native cache has no virtual method table.
    FnvShaderSystem::BindDevices(this);
    if (FAILED(pRenderState->Initialize(m_nativeDevice->caps)))
    {
        FnvShaderSystem::DetachPass();
        FnvShaderSystem::DetachDevices();
        m_nativeDevice->servicesStarted = false;
        return false; // No library callback or program allocation took place.
    }
    FnvShaderSystem::AttachLibraries(reinterpret_cast<GraphicsRenderer*>(this));
    return true;
}
#endif

bool NiDX9Renderer::CreateVertexBufferManager() // PC 0x00e734a2..0x00e734c7
{
    m_vertexBuffers = new NiDX9VertexBufferManager(*pD3DDevice);
    return m_vertexBuffers != nullptr;
}

void NiDX9Renderer::AdvanceDynamicVertexBuffers()
{
    if (m_vertexBuffers)
        m_vertexBuffers->EndFrame();
}

bool NiDX9Renderer::InitializeDefaultView()
{
    const auto* target = pCurrentRenderTargetGroup ? pCurrentRenderTargetGroup->GetBuffer_00ee84f0(0) : nullptr;
    if (!target)
        return false;
    auto& view = m_nativeDevice->defaultView;
#if defined(_M_IX86)
    FnvWorld::ResetCamera(*this);
#endif
    if (!FnvStartup::InitializeDX9DefaultView(*pD3DDevice, target->GetWidth(), target->GetHeight(), view))
        return false;
    std::memcpy(kD3DView, view.view.m, sizeof(kD3DView));
    std::memcpy(kD3DProj, view.projection.m, sizeof(kD3DProj));
    return true;
}

bool NiDX9Renderer::CreateSourceTexture(NiSourceTexture* source)
{
    if (!source)
        return false;
    // 0x00e6dc40 serializes renderer-specific data creation on this lock.
    auto& lock = *reinterpret_cast<CRITICAL_SECTION*>(m_kSourceDataCriticalSection);
    struct Hold {
        CRITICAL_SECTION& lock;
        explicit Hold(CRITICAL_SECTION& value) : lock(value) { ::EnterCriticalSection(&lock); }
        ~Hold() { ::LeaveCriticalSection(&lock); }
    } hold(lock);
    if (source->m_pkRendererData)
        return true;
    source->LoadPixelDataFromFile();
    return m_textureManager && m_textureManager->Prepare(*source);
}

// PC 00e90b10: the stage borrows a texture. Create missing source data under
// the same recursive lock as CreateSourceTexture. Only source images report
// their mip count to the stage. Render targets have a separate data owner.
IDirect3DBaseTexture9* BSStageState::GetTextureData(NiDX9Renderer& renderer, NiTexture& texture,
    bool& hasMipmaps, bool& nonPowerOfTwo)
{
    hasMipmaps = nonPowerOfTwo = false;
    auto& lock = *reinterpret_cast<CRITICAL_SECTION*>(renderer.m_kSourceDataCriticalSection);
    struct Hold {
        CRITICAL_SECTION& lock;
        explicit Hold(CRITICAL_SECTION& value) : lock(value) { ::EnterCriticalSection(&lock); }
        ~Hold() { ::LeaveCriticalSection(&lock); }
    } hold(lock);
    auto* source = dynamic_cast<NiSourceTexture*>(&texture);
    if (!texture.m_pkRendererData && (!source || !renderer.CreateSourceTexture(source)))
        return nullptr;
    auto* data = texture.m_pkRendererData;
    if (!data)
        return nullptr;
    auto powerOfTwo = [](unsigned n) { return n && !(n & (n - 1)); };
    nonPowerOfTwo = !powerOfTwo(data->unk0C) || !powerOfTwo(data->unk10);
    if (auto* uploaded = dynamic_cast<FnvStartup::NativeDX9SourceTextureData*>(data))
    {
        if (source && !uploaded->Refresh(*renderer.pD3DDevice, *source))
            return nullptr;
        auto* image = uploaded->Texture();
        hasMipmaps = image && image->GetLevelCount() > 1;
        return image;
    }
    return GetRenderTarget(texture);
}

namespace FnvStartup {
bool UploadSourceTextureOnCurrentRenderer(NiSourceTexture& source)
{
    auto* renderer = ::Renderer_GetNIRenderer();
    return renderer && renderer->CreateSourceTexture(&source);
}
}

const char* NiDX9Renderer::GetDriverInfo() const // PC 0x00e6c690
{
    auto& state = *m_nativeDevice;
    const char* deviceType = eDevType == D3DDEVTYPE_HAL ? "HAL" : eDevType == D3DDEVTYPE_REF ? "REF" :
                             eDevType == D3DDEVTYPE_SW ? "SW" : "???";
    std::snprintf(state.driverInfo, sizeof(state.driverInfo), "%s (%s-%s%s%s%s%s)", state.adapter.Description,
        deviceType, state.behavior & D3DCREATE_PUREDEVICE ? "PURE" : "",
        state.behavior & D3DCREATE_MULTITHREADED ? " MT" : "",
        state.behavior & D3DCREATE_HARDWARE_VERTEXPROCESSING ? " HWVP" : "",
        state.behavior & D3DCREATE_MIXED_VERTEXPROCESSING ? " MIXVP" : "",
        state.behavior & D3DCREATE_SOFTWARE_VERTEXPROCESSING ? " SWVP" : "");
    return state.driverInfo;
}

unsigned NiDX9Renderer::GetFlags() const { return uiFlags; }
void NiDX9Renderer::SetDepthClear(float value) { fDepthClear = value; }
float NiDX9Renderer::GetDepthClear() const { return fDepthClear; }
void NiDX9Renderer::SetStencilClear(unsigned value) { uiStencilClear = value; }
unsigned NiDX9Renderer::GetStencilClear() const { return uiStencilClear; }

void NiDX9Renderer::SetBackgroundColor(const NiColor& color)
{
    aucBackgroundColor[0] = PackColorChannel(color.b);
    aucBackgroundColor[1] = PackColorChannel(color.g);
    aucBackgroundColor[2] = PackColorChannel(color.r);
    aucBackgroundColor[3] = 0xff;
}

void NiDX9Renderer::SetBackgroundColor(NiVector4* color)
{
    const auto& rgba = *reinterpret_cast<const NiColorA*>(color); // slot 43's actual argument type
    aucBackgroundColor[0] = PackColorChannel(rgba.b);
    aucBackgroundColor[1] = PackColorChannel(rgba.g);
    aucBackgroundColor[2] = PackColorChannel(rgba.r);
    aucBackgroundColor[3] = PackColorChannel(rgba.a);
}

void NiDX9Renderer::GetBackgroundColor(NiVector4* color)
{
    auto& rgba = *reinterpret_cast<NiColorA*>(color);
    constexpr double reciprocal255 = 0.003921568859368563;
    rgba.b = static_cast<float>(aucBackgroundColor[0] * reciprocal255);
    rgba.g = static_cast<float>(aucBackgroundColor[1] * reciprocal255);
    rgba.r = static_cast<float>(aucBackgroundColor[2] * reciprocal255);
    rgba.a = static_cast<float>(aucBackgroundColor[3] * reciprocal255);
}

NiRenderTargetGroup* NiDX9Renderer::GetDefaultRT() { return pDefaultRenderTargetGroup; }
NiRenderTargetGroup* NiDX9Renderer::GetCurrentRT() { return pCurrentRenderTargetGroup; }
NiDepthStencilBuffer* NiDX9Renderer::GetDefaultDepthStencilBuffer() const
{
    return pDefaultRenderTargetGroup->GetDepthStencilBuffer();
}
Ni2DBuffer* NiDX9Renderer::GetDefaultBackBuffer() const { return pDefaultRenderTargetGroup->GetBuffer_00ee84f0(0); }
unsigned NiDX9Renderer::GetMaxBuffersPerRenderTargetGroup() const { return uiMaxBuffersPerRenderTargetGroup; }
bool NiDX9Renderer::GetIndependentBufferBitDepths() const { return bIndependentBufferBitDepths; }

bool NiDX9Renderer::ValidateRenderTargetGroup(NiRenderTargetGroup* group) // PC 0x00e6f100
{
    if (!group || group->vf41() > GetMaxBuffersPerRenderTargetGroup())
        return false;
    for (unsigned i = 0; i < group->vf41(); ++i)
    {
        D3DSURFACE_DESC current{};
        if (!DescribeSurface(group->GetBuffer_00ee84f0(i), current))
            return false;
        for (unsigned j = 0; j < i; ++j)
        {
            D3DSURFACE_DESC prev{};
            if (!DescribeSurface(group->GetBuffer_00ee84f0(j), prev) || prev.MultiSampleType != D3DMULTISAMPLE_NONE ||
                prev.Width != current.Width || prev.Height != current.Height ||
                (!GetIndependentBufferBitDepths() &&
                 FnvStartup::DescribeDX9PixelFormat(prev.Format).bits != FnvStartup::DescribeDX9PixelFormat(current.Format).bits))
                return false;
        }
    }
    auto* depth = group->GetDepthStencilBuffer();
    D3DSURFACE_DESC ignored{};
    return !depth || DescribeSurface(depth, ignored);
}

bool NiDX9Renderer::IsDepthBufferCompatible(Ni2DBuffer* color, NiDepthStencilBuffer* depth) // PC 0x00e6f260
{
    D3DSURFACE_DESC rt{}, ds{};
    const auto& state = *m_nativeDevice;
    return DescribeSurface(color, rt) && DescribeSurface(depth, ds) && rt.Width <= ds.Width && rt.Height <= ds.Height &&
           rt.MultiSampleType == ds.MultiSampleType && rt.MultiSampleQuality == ds.MultiSampleQuality &&
           SUCCEEDED(state.api->CheckDepthStencilMatch(state.request.adapter, static_cast<D3DDEVTYPE>(eDevType),
                      state.presentation.BackBufferFormat, rt.Format, ds.Format));
}

bool NiDX9Renderer::SetMipmapSkipLevel(unsigned value) { mipmapSkipLevel = value; return true; } // PC 0x00e6c760
unsigned NiDX9Renderer::GetMipmapSkipLevel() const { return mipmapSkipLevel; }
