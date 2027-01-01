#include "NiRect.h"
#include "fnv_win32_renderer_diagnostics.h"

static_assert(offsetof(NiDX9Renderer, pDefaultRenderTargetGroup) == 0x884);
static_assert(offsetof(NiDX9Renderer, m_clearViewport) == 0x6CC);
static_assert(offsetof(NiDX9Renderer, aucBackgroundColor) == 0x5E0);
static_assert(offsetof(NiDX9Renderer, fDepthClear) == 0x5E4);
static_assert(offsetof(NiDX9Renderer, uiStencilClear) == 0x5E8);
static_assert(offsetof(NiPixelFormat, m_akComponents) == 0x14);
static_assert(sizeof(NiPixelFormat::NiComponentSpec) == 12);

namespace FnvTargetBinding {
NiDX92DBufferData* AsBuffer(void* data, const NiRTTI& expected)
{
    auto* buffer = static_cast<NiDX92DBufferData*>(data);
    const auto* type = buffer ? buffer->GetRTTI() : nullptr;
    while (type && type != &expected)
        type = type->m_pkBaseRTTI;
    return type ? buffer : nullptr;
}

// E7CDF0/E7CE10 -> A77980 returns the bit count of the first match,
// including zero. A stored format alone isn't enough after Shutdown.
bool HasComponent(NiDX92DBufferData* depth, NiPixelFormat::Component component)
{
    if (!depth || !depth->m_pkPixelFormat || !depth->m_pkSurface)
        return false;
    for (const auto& item : depth->m_pkPixelFormat->m_akComponents)
        if (item.m_eComponent == component)
            return item.m_ucBitsPerComponent != 0;
    return false;
}
}

// E6F310, virtual slot 98. The game's depth and stencil flag bits are
// reversed relative to the D3D9 values. Keep the original viewport origin.
void NiDX9Renderer::ClearBuffer(const NiRect<float>* area, unsigned flags)
{
    using namespace FnvTargetBinding;
    if (!flags || m_deviceLost || !pCurrentRenderTargetGroup)
        return;
    auto width = pCurrentRenderTargetGroup->Unk_23(0);
    auto height = pCurrentRenderTargetGroup->vf36(0);
    D3DRECT rect{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
    if (area) {
        rect.x1 = static_cast<LONG>(area->m_fMinimumU * static_cast<double>(width));
        rect.y1 = static_cast<LONG>((1.0 - area->m_fMinimumV) * height);
        rect.x2 = static_cast<LONG>(area->m_fMaximumU * static_cast<double>(width));
        rect.y2 = static_cast<LONG>((1.0 - area->m_fMaximumV) * height);
    }
    DWORD mask = flags & D3DCLEAR_TARGET;
    auto* depth = AsBuffer(pCurrentRenderTargetGroup->vf51(), depthType);
    if ((flags & CLEAR_ZBUFFER) && HasComponent(depth, NiPixelFormat::COMP_DEPTH))
        mask |= D3DCLEAR_ZBUFFER;
    if ((flags & CLEAR_STENCIL) && HasComponent(depth, NiPixelFormat::COMP_STENCIL))
        mask |= D3DCLEAR_STENCIL;
    auto& v = m_clearViewport;
    v.width = pCurrentRenderTargetGroup->Unk_23(0);
    v.height = pCurrentRenderTargetGroup->vf36(0);
    D3DVIEWPORT9 viewport{v.x, v.y, v.width, v.height, v.minZ, v.maxZ};
    pD3DDevice->SetViewport(&viewport);
    D3DCOLOR color;
    std::memcpy(&color, aucBackgroundColor, sizeof(color));
    pD3DDevice->Clear(1, &rect, mask, color, fDepthClear, uiStencilClear);
}

// E6EEA0, virtual slot 101. A driver failure re-enters slot 101 on
// the default group with the original mode, then reports failure.
bool NiDX9Renderer::BeginUsingRenderTargetGroup(NiRenderTargetGroup* group, unsigned mode)
{
    using namespace FnvTargetBinding;
    if (m_deviceLost)
        return true;
    auto fallback = [&](const char* reason) {
        BeginUsingRenderTargetGroup(pDefaultRenderTargetGroup, mode);
        FnvDX9::Diagnostic("NiDX9Renderer::BeginUsingRenderTargetGroup> Failed - %s", reason);
        return false;
    };
    for (unsigned i = 1; i < 4; ++i)
        ClearColor(pD3DDevice, i);
    for (unsigned i = 0; i < group->vf41(); ++i) {
        auto* data = AsBuffer(group->GetBufferRendererData(i), NiDX92DBufferData::ms_RTTI);
        if (data && !data->SetRenderTarget(pD3DDevice, i))
            return fallback("Setting an output target failed. Resetting to default target.");
    }
    if (auto* depth = AsBuffer(group->vf51(), depthType)) {
        if (!depth->SetDepthTarget(pD3DDevice))
            return fallback("Setting the depth/stencil buffer failed. Resetting to default target.");
    } else if (!ClearDepth(pD3DDevice)) {
        return fallback("Setting the depth/stencil buffer to NULL failed. Resetting to default target.");
    }
    auto* onscreen = AsBuffer(group->GetBufferRendererData(0), onscreenType);
    pCurrentRenderTargetGroup = group;
    if (onscreen)
        m_targetBinding = group;
    ClearBuffer(nullptr, mode);
    return true;
}
