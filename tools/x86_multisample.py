"""Restore the PC 004DD180 IDirect3D9 capability query in its sole native caller."""
from x86_doors import block, edit


CHECK = '''unsigned int __cdecl MapIndexToValue(unsigned int);

// PC 004DD180, after the renderer has taken its reference to the device.
// The two pushes before the fullscreen getter are arguments to D3D, not
// to the setting. Slot 0x2c is IDirect3D9::CheckDeviceMultiSampleType.
static bool CheckRendererMultisample(const FnvStartup::NativeRenderDevice& device,
                                     int samples, int requestedFormat)
{
    if (!Renderer_GetNIRenderer())
        return false;
    const auto format = requestedFormat ? static_cast<D3DFORMAT>(requestedFormat)
        : static_cast<D3DFORMAT>(MapIndexToValue(TESRenderer_GetFrameBufferFormat()));
    return SUCCEEDED(device.api->CheckDeviceMultiSampleType(
        TESRenderer_GetAdapterIndex(), device.caps.DeviceType, format,
        !g_011c77b4.GetBoolValue(), static_cast<D3DMULTISAMPLE_TYPE>(samples), nullptr));
}

'''


def multisample(text, path):
    if path == 'src/fallout_shared/renderer.cpp':
        text = edit(text, 'bool __cdecl DispatchFormValue(int, int);\n', '')
        text = edit(text, 'namespace fnv_004da670 {', CHECK + 'namespace fnv_004da670 {')
        text = edit(text, 'DispatchFormValue(*::g_011c73f4.Int(), 0x71)',
                    'CheckRendererMultisample(device, *::g_011c73f4.Int(), 0x71)')
    elif path == 'src/staging/blk_004c0000_od.cpp':
        # The old four-argument dispatch and private receiver types are now
        # replaced by the typed implementation in renderer.cpp.
        text = block(text, 'namespace fnv_004dd180 {\n', '}  // namespace fnv_004dd180', '')
        text = edit(text, '}  // namespace fnv_004dd180\n', '')
    return text
