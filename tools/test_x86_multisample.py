"""Compare PC 004DD180 against actual D3D9 checks without creating a window."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    renderer = source('src/fallout_shared/renderer.cpp')
    unit = source('src/staging/blk_004c0000_od.cpp')
    assert 'DispatchFormValue' not in renderer + unit
    assert 'CheckRendererMultisample(device, *::g_011c73f4.Int(), 0x71)' in renderer
    check('multisample', '\n'.join([
        DEVICE,
        method(unit, 'int __cdecl TESRenderer_GetFrameBufferFormat()'),
        method(unit, 'unsigned int __cdecl MapIndexToValue('),
        method(renderer, 'static bool CheckRendererMultisample('),
        TEST,
    ]))


DEVICE = r'''
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <d3d9.h>
#include <cassert>
#pragma comment(lib, "d3d9.lib")
namespace FnvStartup {
    struct NativeRenderDevice { IDirect3D9* api; D3DCAPS9 caps; };
}
int DAT_01189470;
int adapter;
int TESRenderer_GetAdapterIndex() { return adapter; }
bool ready;
bool Renderer_GetNIRenderer() { return ready; }
struct Prefs { bool full; bool GetBoolValue() { return full; } } g_011c77b4;
'''


TEST = r'''
int main() {
    FnvStartup::NativeRenderDevice d{};
    assert(!CheckRendererMultisample(d, 4, 0x71));
    d.api = Direct3DCreate9(D3D_SDK_VERSION);
    assert(d.api && d.api->GetAdapterCount());
    ready = true;
    const int codes[] = {0,20,21,22,23,24,25,26,27,28,29,30,111,112,36,113,114,115,116};
    for (int i = 0; i < 19; ++i) assert(MapIndexToValue(i) == codes[i]);
    assert(!MapIndexToValue(19) && !MapIndexToValue(~0u));
    const int indices[] = {2, 3, 15};
    const int samples[] = {1, 2, 3, 4, 8, 16};
    for (adapter = 0; adapter < static_cast<int>(d.api->GetAdapterCount()); ++adapter) {
        d.caps.DeviceType = D3DDEVTYPE_HAL;
        for (int windowed = 0; windowed < 2; ++windowed) {
            g_011c77b4.full = !windowed;
            for (int count : samples) {
                for (int idx : indices) {
                    DAT_01189470 = idx;
                    auto direct = [&](int fmt) {
                        return SUCCEEDED(d.api->CheckDeviceMultiSampleType(
                            adapter, D3DDEVTYPE_HAL, static_cast<D3DFORMAT>(fmt), windowed,
                            static_cast<D3DMULTISAMPLE_TYPE>(count), nullptr));
                    };
                    assert(CheckRendererMultisample(d, count, 0) == direct(codes[idx]));
                    assert(CheckRendererMultisample(d, count, 0x71) == direct(0x71));
                }
            }
        }
    }
    d.api->Release();
}
'''


if __name__ == '__main__':
    run()
