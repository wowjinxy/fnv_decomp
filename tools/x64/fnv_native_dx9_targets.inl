// Native instances of the stock Gamebryo buffer-data classes, using the
// actual D3D9 SDK interfaces and the matching Ni2DBuffer ownership contract.
#include "NiDepthStencilBuffer.h"
#include "NiDX9ImplicitBufferData.h"
#include "NiDX9ImplicitDepthStencilBufferData.h"
#include "NiRenderTargetGroup.h"
#include "NiRTTI.h"
#include "fnv_dx9_pixel_format.h"
#include <memory>
#include <utility>
#if defined(_M_IX86)
#include "fnv_win32_target_cache.inl"
#endif

namespace FnvStartup {
NiRenderTargetGroup* CreateDefaultRenderTargetGroup(const NativeRenderDevice&, ImplicitRenderTargets&&);
}

namespace {
#if defined(_M_IX86)
const NiRTTI onscreenType("NiDX9OnscreenBufferData", &NiDX92DBufferData::ms_RTTI);
const NiRTTI implicitColorType("NiDX9ImplicitBufferData", &onscreenType);
#else
const NiRTTI implicitColorType("NiDX9ImplicitBufferData", &NiDX92DBufferData::ms_RTTI);
#endif
const NiRTTI depthType("NiDX9DepthStencilBufferData", &NiDX92DBufferData::ms_RTTI);
const NiRTTI implicitDepthType("NiDX9ImplicitDepthStencilBufferData", &depthType);

template<class T> void ReleaseDX9(T*& value) noexcept
{
    if (value)
        std::exchange(value, nullptr)->Release();
}

void DescribeImplicitSurface(NiDX92DBufferData& data, const D3DSURFACE_DESC& desc)
{
    // The original obtains a fresh private copy of the format descriptor.
    auto format = std::make_unique<NiPixelFormat>();
    FnvStartup::InitDX9PixelFormat(desc.Format, *format);
    data.m_pkPixelFormat = format.release();
    if (data.m_pkBuffer)
    {
        data.m_pkBuffer->m_uiWidth = desc.Width;
        data.m_pkBuffer->m_uiHeight = desc.Height;
    }
}

template<class Buffer>
Buffer* AttachImplicitSurface(NiDX92DBufferData* data, IDirect3DSurface9* surface,
                              const D3DSURFACE_DESC& desc, Buffer* buffer)
{
    std::unique_ptr<NiDX92DBufferData> owner(data);
    if (!surface)
        return nullptr;
    surface->AddRef();
    data->m_pkSurface = surface;
    DescribeImplicitSurface(*data, desc);
    if (!buffer)
    {
        buffer = new Buffer;
        buffer->m_uiWidth = desc.Width;
        buffer->m_uiHeight = desc.Height;
    }
    data->m_pkBuffer = buffer; // non-owning backpointer until detached
    buffer->SetRendererData(owner.release());
    return buffer;
}
}

const NiRTTI NiDX92DBufferData::ms_RTTI("NiDX92DBufferData", nullptr);
const NiRTTI* NiDX92DBufferData::GetRTTI() const { return &ms_RTTI; }
const NiRTTI* NiDX9ImplicitBufferData::GetRTTI() const { return &implicitColorType; }
const NiRTTI* NiDX9ImplicitDepthStencilBufferData::GetRTTI() const { return &implicitDepthType; }

// The PC root's query slots 4 through 18 share one null implementation.
NiNode* NiDX92DBufferData::IsSceneNode() const { return nullptr; }
BSFadeNode* NiDX92DBufferData::IsFadeNode() const { return nullptr; }
BSMultiBoundNode* NiDX92DBufferData::IsMultiBoundNode() const { return nullptr; }
NiGeometry* NiDX92DBufferData::IsGeometry() const { return nullptr; }
NiTriBasedGeom* NiDX92DBufferData::IsTriBasedGeometry() const { return nullptr; }
NiTriStrips* NiDX92DBufferData::IsTriStrips() const { return nullptr; }
NiTriShape* NiDX92DBufferData::IsTriShape() const { return nullptr; }
BSSegmentedTriShape* NiDX92DBufferData::IsSegmentedTriShape() const { return nullptr; }
BSResizableTriShape* NiDX92DBufferData::IsResizableTriShape() const { return nullptr; }
NiParticles* NiDX92DBufferData::IsParticlesGeom() const { return nullptr; }
NiLines* NiDX92DBufferData::IsLineGeometry() const { return nullptr; }
bhkNiCollisionObject* NiDX92DBufferData::IsBhkNiCollisionObject() const { return nullptr; }
bhkBlendCollisionObject* NiDX92DBufferData::IsBhkBlendCollisionObject() const { return nullptr; }
bhkRigidBody* NiDX92DBufferData::IsBhkRigidBody() const { return nullptr; }
bhkLimitedHingeConstraint* NiDX92DBufferData::IsBhkLimitedHingeConstraint() const { return nullptr; }

NiDX92DBufferData::~NiDX92DBufferData() { NiDX92DBufferData::ReleaseReferences(); }
NiDX9DepthStencilBufferData::~NiDX9DepthStencilBufferData() = default;
NiDX9ImplicitDepthStencilBufferData::~NiDX9ImplicitDepthStencilBufferData() = default;
NiDX9ImplicitBufferData::~NiDX9ImplicitBufferData() { NiDX9ImplicitBufferData::ReleaseReferences(); }

bool NiDX92DBufferData::CanDisplayFrame() { return false; }
bool NiDX92DBufferData::DisplayFrame() { return false; }
bool NiDX92DBufferData::Recreate(IDirect3DDevice9*) { return false; }
bool NiDX92DBufferData::SetDepthTarget(IDirect3DDevice9*) { return false; }
unsigned NiDX92DBufferData::GetMSAAType() { return m_uiMSAAType; }

bool NiDX92DBufferData::Shutdown() { ReleaseReferences(); return true; }
void NiDX92DBufferData::ReleaseReferences()
{
    ReleaseDX9(m_pkMSAASurface);
    ReleaseDX9(m_pkSurface);
    delete std::exchange(m_pkPixelFormat, nullptr);
}

bool NiDX92DBufferData::SetRenderTarget(IDirect3DDevice9* device, unsigned target)
{
#if defined(_M_IX86)
    return FnvTargetBinding::SetColor(device, target, m_pkSurface, m_pkMSAASurface);
#else
    // 0x00e7cd50 chooses the separate MSAA surface if one exists.
    // The driver knows the device's actual limit/current bindings.
    auto* surface = m_pkMSAASurface ? m_pkMSAASurface : m_pkSurface;
    return m_pkSurface && SUCCEEDED(device->SetRenderTarget(target, surface));
#endif
}

bool NiDX9DepthStencilBufferData::SetDepthTarget(IDirect3DDevice9* device)
{
#if defined(_M_IX86)
    if (!m_pkSurface)
        return false;
    auto& current = FnvTargetBinding::bound.depth;
    if (current != m_pkSurface) {
        if (FAILED(device->SetDepthStencilSurface(m_pkSurface)))
            return false;
        current = m_pkSurface;
    }
    return true;
#else
    return m_pkSurface && SUCCEEDED(device->SetDepthStencilSurface(m_pkSurface)); // 0x00e7cdb0
#endif
}

bool NiDX9ImplicitBufferData::CanDisplayFrame() { return true; }
bool NiDX9ImplicitBufferData::DisplayFrame()
{
    return m_pkD3DDevice9 && SUCCEEDED(m_pkD3DDevice9->Present(nullptr, nullptr, nullptr, nullptr));
}

void NiDX9ImplicitBufferData::ReleaseReferences()
{
    NiDX92DBufferData::ReleaseReferences();
    ReleaseDX9(m_pkD3DDevice9);
}

bool NiDX9ImplicitBufferData::Recreate(IDirect3DDevice9* device)
{
    D3DSURFACE_DESC desc{};
#if defined(_M_IX86)
    // E7D0A0 keeps the new device reference even if acquisition fails.
    if (m_pkSurface)
        Shutdown();
    FnvTargetBinding::bound.InvalidatePrimary();
    ReleaseDX9(m_pkD3DDevice9);
    m_pkD3DDevice9 = device;
    device->AddRef();
    if (FAILED(device->GetRenderTarget(0, &m_pkSurface)))
        return false;
    if (FAILED(m_pkSurface->GetDesc(&desc))) {
        ReleaseDX9(m_pkSurface);
        return false;
    }
#else
    device->AddRef();
    ReleaseReferences();
    m_pkD3DDevice9 = device;
    if (FAILED(device->GetRenderTarget(0, &m_pkSurface)) || FAILED(m_pkSurface->GetDesc(&desc)))
    {
        ReleaseReferences();
        return false;
    }
#endif
    DescribeImplicitSurface(*this, desc);
    return true;
}

bool NiDX9ImplicitDepthStencilBufferData::Recreate(IDirect3DDevice9* device)
{
    D3DSURFACE_DESC desc{};
#if defined(_M_IX86)
    // E7CE30 does not own a device reference or invalidate color bindings.
    if (m_pkSurface)
        Shutdown();
    if (FAILED(device->GetDepthStencilSurface(&m_pkSurface)))
        return false;
    if (FAILED(m_pkSurface->GetDesc(&desc))) {
        ReleaseDX9(m_pkSurface);
        return false;
    }
#else
    ReleaseReferences();
    if (FAILED(device->GetDepthStencilSurface(&m_pkSurface)) || FAILED(m_pkSurface->GetDesc(&desc)))
    {
        ReleaseReferences();
        return false;
    }
#endif
    DescribeImplicitSurface(*this, desc);
    return true;
}

NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(IDirect3DDevice9* device,
    const D3DPRESENT_PARAMETERS& present, Ni2DBuffer*& buffer)
{
    auto data = std::make_unique<NiDX9ImplicitBufferData>();
    data->m_kD3DPresentParams = present;
    data->m_pkBuffer = buffer;
#if defined(_M_IX86)
    // E7D6B0 creates without E7D0A0's invalidation of existing bindings.
    device->AddRef();
    data->m_pkD3DDevice9 = device;
    D3DSURFACE_DESC desc{};
    if (FAILED(device->GetRenderTarget(0, &data->m_pkSurface)) ||
        FAILED(data->m_pkSurface->GetDesc(&desc)))
        return nullptr;
    DescribeImplicitSurface(*data, desc);
    if (!FnvTargetBinding::bound.limit) {
        auto* renderer = NiRenderer::ms_pRenderer;
        const unsigned limit = renderer->GetMaxBuffersPerRenderTargetGroup();
        FnvTargetBinding::bound.Initialize(limit, renderer->GetIndependentBufferBitDepths());
    }
#else
    if (!data->Recreate(device))
        return nullptr;
#endif
    if (buffer)
        buffer->SetRendererData(data.get());
    else
    {
#if !defined(_M_IX86)
        D3DSURFACE_DESC desc{};
        if (FAILED(data->m_pkSurface->GetDesc(&desc)))
            return nullptr;
#endif
        buffer = Ni2DBuffer::Create(desc.Width, desc.Height, data.get());
        if (!buffer)
            return nullptr;
        data->m_pkBuffer = buffer;
    }
    return data.release();
}

NiDX9ImplicitDepthStencilBufferData* NiDX9ImplicitDepthStencilBufferData::Create(IDirect3DDevice9* device,
    NiDepthStencilBuffer*& buffer)
{
    auto data = std::make_unique<NiDX9ImplicitDepthStencilBufferData>();
    data->m_pkBuffer = buffer;
    if (!data->Recreate(device))
        return nullptr;
    if (!buffer)
    {
        D3DSURFACE_DESC desc{};
        if (FAILED(data->m_pkSurface->GetDesc(&desc)))
            return nullptr;
        buffer = new NiDepthStencilBuffer;
        buffer->m_uiWidth = desc.Width;
        buffer->m_uiHeight = desc.Height;
        data->m_pkBuffer = buffer;
    }
    buffer->SetRendererData(data.get());
#if defined(_M_IX86)
    FnvTargetBinding::bound.depth = data->m_pkSurface;
#endif
    return data.release();
}

NiRenderTargetGroup* FnvStartup::CreateDefaultRenderTargetGroup(const NativeRenderDevice& device,
    ImplicitRenderTargets&& targets)
{
    // 0x00e733b9..0x00e73415: two separate typed buffers, in one RT group.
    // Build privately so a failed allocation can't publish a partial group.
    ImplicitRenderTargets acquired(std::move(targets));
    auto group = std::unique_ptr<NiRenderTargetGroup>(NiRenderTargetGroup::Create(1, device.caps.NumSimultaneousRTs));
    if (!group || !acquired.Color())
        return nullptr;
    auto* colorData = new NiDX9ImplicitBufferData;
    colorData->m_kD3DPresentParams = device.presentation;
    colorData->m_pkD3DDevice9 = device.device;
    device.device->AddRef();
    auto* color = AttachImplicitSurface<Ni2DBuffer>(colorData, acquired.Color(), acquired.ColorDescription(), nullptr);
    if (!color)
        return nullptr;
    group->SetColorBuffer(color, 0);
#if defined(_M_IX86)
    FnvTargetBinding::bound.Initialize(device.caps.NumSimultaneousRTs,
        (device.caps.PrimitiveMiscCaps & D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS) != 0);
#endif
    if (acquired.Depth())
    {
        auto* depth = AttachImplicitSurface<NiDepthStencilBuffer>(new NiDX9ImplicitDepthStencilBufferData,
            acquired.Depth(), acquired.DepthDescription(), nullptr);
        if (!depth)
            return nullptr;
        group->SetDepthStencilBuffer(depth);
#if defined(_M_IX86)
        FnvTargetBinding::bound.depth = acquired.Depth();
#endif
    }
    return group.release();
}
