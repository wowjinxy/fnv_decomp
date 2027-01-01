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
    // 0x00e7cd50 chooses the separate MSAA surface if one exists.
    // The driver knows the device's actual limit/current bindings.
    auto* surface = m_pkMSAASurface ? m_pkMSAASurface : m_pkSurface;
    return m_pkSurface && SUCCEEDED(device->SetRenderTarget(target, surface));
}

bool NiDX9DepthStencilBufferData::SetDepthTarget(IDirect3DDevice9* device)
{
    return m_pkSurface && SUCCEEDED(device->SetDepthStencilSurface(m_pkSurface)); // 0x00e7cdb0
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
    device->AddRef();
    ReleaseReferences();
    m_pkD3DDevice9 = device;
    D3DSURFACE_DESC desc{};
    if (FAILED(device->GetRenderTarget(0, &m_pkSurface)) || FAILED(m_pkSurface->GetDesc(&desc)))
    {
        ReleaseReferences();
        return false;
    }
    DescribeImplicitSurface(*this, desc);
    return true;
}

bool NiDX9ImplicitDepthStencilBufferData::Recreate(IDirect3DDevice9* device)
{
    ReleaseReferences();
    D3DSURFACE_DESC desc{};
    if (FAILED(device->GetDepthStencilSurface(&m_pkSurface)) || FAILED(m_pkSurface->GetDesc(&desc)))
    {
        ReleaseReferences();
        return false;
    }
    DescribeImplicitSurface(*this, desc);
    return true;
}

NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(IDirect3DDevice9* device,
    const D3DPRESENT_PARAMETERS& present, Ni2DBuffer*& buffer)
{
    auto data = std::make_unique<NiDX9ImplicitBufferData>();
    data->m_kD3DPresentParams = present;
    data->m_pkBuffer = buffer;
    if (!data->Recreate(device))
        return nullptr;
    if (buffer)
        buffer->SetRendererData(data.get());
    else
    {
        D3DSURFACE_DESC desc{};
        if (FAILED(data->m_pkSurface->GetDesc(&desc)))
            return nullptr;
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
    if (acquired.Depth())
    {
        auto* depth = AttachImplicitSurface<NiDepthStencilBuffer>(new NiDX9ImplicitDepthStencilBufferData,
            acquired.Depth(), acquired.DepthDescription(), nullptr);
        if (!depth)
            return nullptr;
        group->SetDepthStencilBuffer(depth);
    }
    return group.release();
}
