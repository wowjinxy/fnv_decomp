// Included with the renderer port, after the Windows and D3D9 SDK headers.
#include "fnv_device_notifications.h"
#if defined(_M_IX86)
#include "fnv_win32_light_manager.h"
#include "fnv_win32_presented_targets.h"
#include "NiDX92DBufferData.h"
#include "NiRenderTargetGroup.h"
#include "NiRTTI.h"
static_assert(offsetof(NiDX9Renderer, _undescribed_8CC) + FnvPresentedTargets::Offset == 0x900);
static_assert(offsetof(NiDX9Renderer, m_deviceLost) == 0x6fc);
static_assert(offsetof(NiDX9Renderer, pCurrentRenderTargetGroup) == 0x888);
static_assert(offsetof(NiDX9Renderer, m_targetBinding) == 0x88c);
static_assert(offsetof(NiDX92DBufferData, m_pkSurface) == 0x14);
static_assert(offsetof(NiDX92DBufferData, m_pkMSAASurface) == 0x18);

// E74DC0: group slots 41 and 50, buffer-data slots 3, 25 and 19.
bool NiDX9Renderer::EndUsingRenderTargetGroup()
{
    if (m_deviceLost)
        return true;
    auto& pending = FnvPresentedTargets::Get(_undescribed_8CC);
    for (unsigned i = 0; i < pCurrentRenderTargetGroup->vf41(); ++i) {
        auto* data = static_cast<NiDX92DBufferData*>(pCurrentRenderTargetGroup->GetBufferRendererData(i));
        const NiRTTI* type = data ? data->GetRTTI() : nullptr;
        while (type && type != &NiDX92DBufferData::ms_RTTI)
            type = type->m_pkBaseRTTI;
        // The PC expects a valid DX9 buffer for each active color slot.
        if (!type)
            data = nullptr;
        if (data->GetMSAAType())
            pD3DDevice->StretchRect(data->m_pkMSAASurface, nullptr, data->m_pkSurface, nullptr, D3DTEXF_NONE);
        if (data->CanDisplayFrame())
            FnvPresentedTargets::Queue(pending, data);
    }
    pCurrentRenderTargetGroup = nullptr;
    m_targetBinding = 0;
    return true;
}

// E75000. DisplayFrame (slot 20) runs after removal and before release;
// failure of one swap does not prevent subsequent buffers from presenting.
bool NiDX9Renderer::DisplayFrame()
{
    if (!m_deviceLost)
        FnvPresentedTargets::Drain(FnvPresentedTargets::Get(_undescribed_8CC), [](NiRefObject* item) {
            static_cast<NiDX92DBufferData*>(item)->DisplayFrame();
        });
    return true;
}

void NiDX9Renderer::DropPresentedTargets()
{
    FnvPresentedTargets::Drop(FnvPresentedTargets::Get(_undescribed_8CC));
}
#endif

struct FnvStartup::RendererNotifications {
    DeviceNotifications<ResetDeviceCallback> reset;
    DeviceNotifications<LostDeviceCallback> lost;
};

void NiDX9Renderer::DestroyNotifications()
{
    delete std::exchange(m_notifications, nullptr);
}

// The actual callback (0x005d4a40) ignores all its arguments.
namespace fnv_005d4a40 { char Cmd_Default_Execute(); }

bool FnvStartup::TESMain_LostDeviceCallback(void*)
{
    return fnv_005d4a40::Cmd_Default_Execute() != 0;
}

unsigned NiDX9Renderer::AddResetDeviceCallback(FnvStartup::ResetDeviceCallback callback, void* data)
{
    if (!m_notifications)
        m_notifications = new FnvStartup::RendererNotifications;
    return m_notifications->reset.Add(callback, data); // PC 0x0086bae0
}

unsigned NiDX9Renderer::AddLostDeviceCallback(FnvStartup::LostDeviceCallback callback, void* data)
{
    if (!m_notifications)
        m_notifications = new FnvStartup::RendererNotifications;
    return m_notifications->lost.Add(callback, data); // PC 0x0086bbd0
}

bool NiDX9Renderer::RemoveResetDeviceCallback(FnvStartup::ResetDeviceCallback callback)
{
    return m_notifications && m_notifications->reset.Remove(callback); // PC 0x0086bb20
}

bool NiDX9Renderer::RemoveLostDeviceCallback(FnvStartup::LostDeviceCallback callback)
{
    return m_notifications && m_notifications->lost.Remove(callback); // PC 0x0086bc10
}

// PC 0x00e73a19 and 0x00e73e41 bracket the device reset and resource recreation.
bool NiDX9Renderer::RunResetDeviceCallbacks(bool beforeReset)
{
    return !m_notifications || m_notifications->reset.Notify(beforeReset);
}

bool NiDX9Renderer::HandleDeviceLost()
{
    // PC 0x00e74c00. CheckDeviceState is the Ex call at slot 128. The original
    // tests the earlier cooperative-level result, not the Ex call's result.
    const HRESULT status = pD3DDevice->TestCooperativeLevel();
    if (m_useD3D9Ex)
        static_cast<IDirect3DDevice9Ex*>(pD3DDevice)->CheckDeviceState(nullptr);
    if (status == D3DERR_DEVICENOTRESET)
        return RestoreLostDevice();
    if (status != D3DERR_DEVICELOST)
        return true;
    if (!m_deviceLost)
    {
        m_deviceLost = true;
        if (m_notifications)
            m_notifications->lost.Notify();
    }
    return false;
}

bool NiDX9Renderer::BeginScene()
{
    // PC 0x00e74f40 considers a lost device a logical frame without GPU work.
    if (!HandleDeviceLost())
        return true;
    PerformPrecache();
#if defined(_M_IX86)
    pLightManager->ClearActive(); // E74F5C -> E8B560
#else
    FlushQueuedDraws();
#endif
    if (FAILED(pD3DDevice->BeginScene()))
        return false;
    DropPresentedTargets();
    return true;
}

bool NiDX9Renderer::EndScene()
{
    // PC 0x00e69660, paired with BeginScene above.
    if (!m_deviceLost)
    {
        if (FAILED(pD3DDevice->EndScene()))
            return false;
        AdvanceDynamicVertexBuffers();
    }
    return true;
}

bool NiDX9Renderer::BeginOffScreenFrame()
{
    // PC 0x0086ba10/0x0086ba90. A failed transition leaves the state intact.
    if (m_eFrameState != 0 || !BeginScene())
        return false;
    m_eFrameState = 2;
    return true;
}

bool NiDX9Renderer::EndOffScreenFrame()
{
    if (m_eFrameState != 2 || !EndScene())
        return false;
    m_eFrameState = 0;
    return true;
}
