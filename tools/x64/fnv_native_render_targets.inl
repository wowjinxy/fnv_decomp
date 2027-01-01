// Main's three owning references are also used by the menu and VATS paths.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiStream.h"
#include "fnv_render_cleanup.h"
#include "BSRenderedTexture.h"
#include "BSTextureManager.h"
#include "NiDepthStencilBuffer.h"
#include "NiRenderTargetGroup.h"
#include "NiRenderedCubeMap.h"
#include "NiRenderer.h"
#include "NiFixedString.h"
#include "fnv_dx9_pixel_format.h"
#include "NiDX9Renderer.h"
#include "NiDX9DepthStencilBufferData.h"
#include <memory>
#include <algorithm>

static Ni2DBuffer::MultiSamplePreference SampleMode(unsigned samples)
{
    switch (samples)
    {
    case 2: return Ni2DBuffer::MULTISAMPLE_2;
    case 4: return Ni2DBuffer::MULTISAMPLE_4;
    case 8: return Ni2DBuffer::MULTISAMPLE_8;
    default: return Ni2DBuffer::MULTISAMPLE_NONE;
    }
}

BSTextureManager* DAT_011f91a8 = nullptr;
unsigned char DAT_011f9183 = 0;
int DAT_011bf400 = 1; // Discard additional depth surfaces unless the target must preserve depth.
BSTextureManager* BSShaderManager_GetTextureManager() { return DAT_011f91a8; }

namespace FnvStartup {
namespace {
NiPointer<BSRenderedTexture> mainTargets[3];
}

BSRenderedTexture* GetMainTarget(MainTarget slot)
{
    return mainTargets[static_cast<unsigned>(slot)].m_pObject;
}

void SetMainTarget(MainTarget slot, BSRenderedTexture* target)
{
    mainTargets[static_cast<unsigned>(slot)] = target;
}

void ReturnMainTarget(MainTarget slot)
{
    auto* texture = GetMainTarget(slot);
    if (!texture)
        return;
    if (auto* manager = BSShaderManager_GetTextureManager())
        manager->ReturnRenderedTexture(texture);
    SetMainTarget(slot, nullptr);
}

void ReturnMainTargets()
{
    ReturnMainTarget(MainTarget::MenuBackground);
    ReturnMainTarget(MainTarget::RenderedMenu);
    ReturnMainTarget(MainTarget::Vats);
}

BSRenderedTexture* BorrowMainTarget(MainTarget slot, int kind)
{
    auto* manager = BSShaderManager_GetTextureManager();
    auto* target = manager ? manager->CreateRenderTargetTexture(NiRenderer::ms_pRenderer, kind, 0, nullptr, 0) : nullptr;
    SetMainTarget(slot, target);
    return target;
}
} // namespace FnvStartup

unsigned BSRenderedTexture::GetWidth(unsigned slot) const
{
    auto* t = GetTexture(slot);
    return t ? t->GetWidth() : 0;
}

unsigned BSRenderedTexture::GetHeight(unsigned slot) const
{
    auto* t = GetTexture(slot);
    return t ? t->GetHeight() : 0;
}
void* BSRenderedTexture::BSRenderedTexture_GetTexture() { return GetTexture(0); }

// A renderer created without automatic depth still needs a compatible
// depth surface. Prefer D24S8 and fall back to D16 when the device rejects it.
static NiDepthStencilBuffer* CreateTargetDepth(NiRenderer& renderer, unsigned w, unsigned h, unsigned sample)
{
    NiPixelFormat format;
    for (auto id : {D3DFMT_D24S8, D3DFMT_D16})
    {
        FnvStartup::InitDX9PixelFormat(id, format);
        if (auto* buffer = NiDepthStencilBuffer::Create(w, h, &renderer, format, sample))
            return buffer;
    }
    return nullptr;
}

// 0x00b6b180: cube faces use the size check, 2D targets also check MSAA.
static NiDepthStencilBuffer* DepthFor(NiRenderer& renderer, Ni2DBuffer& target,
                                      NiDepthStencilBuffer* shared, bool cube)
{
    auto samples = [](Ni2DBuffer& buffer) {
        auto* data = static_cast<Ni2DBuffer::RendererData*>(buffer.m_spRendererData);
        return data ? data->GetMSAAPref() : Ni2DBuffer::MULTISAMPLE_NONE;
    };
    if (shared && shared->GetWidth() >= target.GetWidth() && shared->GetHeight() >= target.GetHeight() &&
        (cube || samples(*shared) == samples(target)))
        return shared;
    auto* group = renderer.GetDefaultRT();
    auto* format = group ? group->GetPixelFormat() : nullptr;
    if (!format)
        return CreateTargetDepth(renderer, target.GetWidth(), target.GetHeight(), samples(target));
    return NiDepthStencilBuffer::Create(target.GetWidth(), target.GetHeight(), &renderer, *format, samples(target));
}

// 0x00b6b380. Construct one target group per face, retaining both texture
// and shared depth until the last group has been released.
BSRenderedTexture::BSRenderedTexture(NiRenderer& renderer, NiRenderedTexture* texture, bool cube,
                                     bool needsDepth, NiDepthStencilBuffer* shared)
{
    spTexture[0] = texture;
    NiPointer<NiDepthStencilBuffer> depth;
    for (unsigned face = 0; face < (cube ? 6u : 1u); ++face)
    {
        auto* buffer = cube
            ? static_cast<NiRenderedCubeMap*>(texture)->m_ppCubeMapFaces[face].m_pObject
            : texture->m_spRenderTargetBuffer.m_pObject;
        if (!buffer)
            return;
        if (!face && needsDepth)
        {
            depth = DepthFor(renderer, *buffer, shared, cube);
            if (!depth.m_pObject)
                return;
        }
        auto* group = NiRenderTargetGroup::Create(1, renderer.GetMaxBuffersPerRenderTargetGroup());
        if (!group)
            return;
        NiPointer<NiRenderTargetGroup> owner(group);
        if (!group->SetColorBuffer(buffer, 0) || !group->SetDepthStencilBuffer(depth.m_pObject))
            return;
        spGroup[face] = group;
    }
}

BSRenderedTexture::~BSRenderedTexture() = default;

// 0x00b6d170: this is the unpooled allocation underneath both borrow paths.
BSRenderedTexture* BSTextureManager::CreateTarget(NiRenderer& renderer, unsigned width, unsigned height,
    int format, unsigned flags, unsigned samples, unsigned offset)
{
    if (!DAT_011f9183)
    {
        unsigned side = 1;
        while (side < width || side < height)
        {
            if (side > ~0u / 2)
                return nullptr;
            side *= 2;
        }
        width = height = side;
    }
    // The PC renderer reads these process-wide preferences in Create().
    // Restore the caller's values even if constructing the groups fails.
    struct Restore {
        bool force = NiRenderedTexture::ms_bUseDepthBuffer;
        D3DFORMAT format = NiRenderedTexture::ms_eDepthStencilFormat;
        bool mips = NiRenderedTexture::ms_bUseMipMaps;
        int depthFlag = DAT_011bf400;
        ~Restore()
        {
            NiRenderedTexture::ms_bUseDepthBuffer = force;
            NiRenderedTexture::ms_eDepthStencilFormat = format;
            NiRenderedTexture::ms_bUseMipMaps = mips;
            DAT_011bf400 = depthFlag;
        }
    } restore;
    if (format)
    {
        NiRenderedTexture::ms_bUseDepthBuffer = true;
        NiRenderedTexture::ms_eDepthStencilFormat = static_cast<D3DFORMAT>(format);
    }
    if (flags & 8)
        NiRenderedTexture::ms_bUseMipMaps = false;
    if (flags & 0x80)
        DAT_011bf400 = 0;
    using Prefs = NiTexture::TextureFormatPreferences;
    Prefs prefs{Prefs::TRUE_COLOR_32, Prefs::SMOOTH, Prefs::MIP_DEFAULT};
    auto msaa = (flags & 0x40) ? SampleMode(samples) : Ni2DBuffer::MULTISAMPLE_NONE;
    const bool cube = (flags & 0x10) != 0;
    auto* texture = cube ? NiRenderedCubeMap::Create_00ee8330(width, &renderer, prefs)
        : NiRenderedTexture::Create(NiFixedString(""), width, height, &renderer, prefs, msaa, nullptr, offset);
    if (!texture)
        return nullptr;
    auto* target = new BSRenderedTexture(renderer, texture, cube, cube || !(flags & 4),
                                         (flags & 0x100) ? nullptr : depth.m_pObject);
    if (!target->spGroup[cube ? 5 : 0].m_pObject)
    {
        delete target;
        return nullptr;
    }
    return target;
}

void GetRenderTargetDesc(NiRenderer*, unsigned, unsigned*, unsigned*, unsigned*, unsigned*, unsigned*, unsigned*);

// PC 0x00b6dd80: the main group usually already has a device-owned depth buffer.
BSTextureManager::BSTextureManager()
{
    auto* renderer = NiRenderer::ms_pRenderer;
    auto* group = renderer ? renderer->GetDefaultRT() : nullptr;
    if (!group)
        return;
    depth = group->GetDepthStencilBuffer();
    if (depth.m_pObject)
        return;
    unsigned w{}, h{}, format{}, usage{}, flags{}, samples{};
    GetRenderTargetDesc(renderer, 43, &w, &h, &format, &usage, &flags, &samples);
    auto mode = SampleMode(samples);
    auto* surface = group->GetBuffer_00ee84f0(0);
    if (!surface)
        return;
    const auto create = [&](unsigned width, unsigned height, unsigned msaa) {
        return CreateTargetDepth(*renderer, width, height, msaa);
    };
    unsigned screenW = surface->GetWidth(), screenH = surface->GetHeight();
    if (mode != Ni2DBuffer::MULTISAMPLE_NONE)
    {
        if (auto* msaa = create(screenW, screenH, mode))
            group->SetDepthStencilBuffer(msaa);
        GetRenderTargetDesc(renderer, 4, &screenW, &screenH, &format, &usage, &flags, &samples);
    }
    depth = create((std::max)(w, screenW), (std::max)(h, screenH), Ni2DBuffer::MULTISAMPLE_NONE);
    if (mode == Ni2DBuffer::MULTISAMPLE_NONE && depth.m_pObject)
        group->SetDepthStencilBuffer(depth.m_pObject);
}

BSTextureManager::~BSTextureManager()
{
    active.clear();
    pending.clear();
    pool.Clear();
    depth = nullptr;
    other = nullptr;
}

void BSTextureManager::ReturnRenderedTexture(BSRenderedTexture* target) { pool.Return(target); }
void BSTextureManager::Update(bool menuMode) { pool.Update(menuMode); }

BSRenderedTexture* BSTextureManager::CreateRenderTargetTexture(NiRenderer* renderer, int type, unsigned flags,
                                                             BSRenderedTexture* alias, unsigned offset)
{
    if (alias || !renderer || !renderer->GetDefaultRT() || !renderer->GetDefaultBackBuffer())
        return nullptr;
    if (auto* target = pool.TakeNamed(type))
        return target;
    unsigned width{}, height{}, format{}, usage{}, defaults{}, samples{};
    GetRenderTargetDesc(renderer, type, &width, &height, &format, &usage, &defaults, &samples);
    return Borrow(*renderer, width, height, defaults | flags, format, usage, type, samples, offset);
}

// These two names are the paired operations on the 0x90/0x9c shadow lists.
BSRenderedTexture* BSTextureManager::ActivatePending()
{
    if (pending.empty())
        return nullptr;
    active.splice(active.end(), pending, pending.begin());
    return active.back().m_pObject;
}

void BSTextureManager::BSTextureManager_ReturnFrustumShadowTexture(NiRefObject* texture)
{
    if (!texture)
        return;
    for (auto it = active.begin(); it != active.end(); ++it)
        if (it->m_pObject == texture)
        {
            pending.splice(pending.end(), active, it);
            return;
        }
}

void BSTextureManager::RemoveRenderedTexture(BSRenderedTexture* target)
{
    BSTextureManager_ReturnFrustumShadowTexture(target);
}

void BSTextureManager::AddRenderedTexture(BSRenderedTexture* target)
{
    ReturnRenderedTexture(target);
}

// 0x00e7d9d0: use the current device, not the matching renderer's x86 fields.
namespace FnvStartup {
bool CreateAdditionalDepthBuffer(NiDepthStencilBuffer& buffer, const NiPixelFormat& format, unsigned preference)
{
#if defined(_M_IX86)
    // A8F238: the caller has checked the type, renderer and empty data slot.
    auto* renderer = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
    return renderer->CreateDepthStencilBuffer(&buffer, &format, preference);
#else
    if (!NiRenderer::ms_pRenderer || buffer.m_spRendererData || preference > 3 ||
        format.GetFormat() != NiPixelFormat::FORMAT_DEPTH_STENCIL)
        return false;
    auto* device = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer)->pD3DDevice;
    if (!device)
        return false;
    static constexpr D3DMULTISAMPLE_TYPE msaa[] = {
        D3DMULTISAMPLE_NONE, D3DMULTISAMPLE_2_SAMPLES, D3DMULTISAMPLE_4_SAMPLES, D3DMULTISAMPLE_8_SAMPLES
    };
    auto data = std::make_unique<NiDX9DepthStencilBufferData>();
    const auto id = static_cast<D3DFORMAT>(format.m_uiRendererHint);
    if (FAILED(device->CreateDepthStencilSurface(buffer.GetWidth(), buffer.GetHeight(), id,
                                                 msaa[preference], 0, DAT_011bf400 != 0, &data->m_pkSurface, nullptr)))
        return false;
    data->m_uiMSAAType = msaa[preference];
    data->m_eMSAAPref = static_cast<Ni2DBuffer::MultiSamplePreference>(preference);
    data->m_pkPixelFormat = new NiPixelFormat(format);
    data->m_pkBuffer = &buffer;
    buffer.SetRendererData(data.release());
    return true;
#endif
}
} // namespace FnvStartup
