#include "fnv_win32_shader_devices.h"
#include <cstddef>

// The shared DX9 renderer layout, not the reversed labels on the
// private GraphicsRenderer view. Only the devices are COM references.
static_assert(offsetof(NiDX9Renderer, pD3DDevice) == 0x288);
static_assert(offsetof(NiDX9Renderer, pRenderState) == 0x8b8);

namespace FnvShaderDevices {
IDirect3DDevice9* factoryDevice = nullptr;
NiDX9Renderer* factoryRenderer = nullptr;
FnvStartup::DX9RenderState* factoryState = nullptr;
IDirect3DDevice9* creatorDevice = nullptr;
NiDX9Renderer* creatorRenderer = nullptr;

// In both PC routines the old slot is visible during Release. Even
// reinstalling the same device executes both callbacks.
static void Replace(IDirect3DDevice9*& slot, IDirect3DDevice9* next)
{
    if (slot)
        slot->Release();
    slot = next;
    if (next)
        next->AddRef();
}
}

// @fnv 0x00e92f70
void __cdecl NiD3DShaderProgramFactory_SetD3DRenderer(GraphicsRenderer* renderer)
{
    using namespace FnvShaderDevices;
    factoryRenderer = reinterpret_cast<NiDX9Renderer*>(renderer);
    if (!factoryRenderer) {
        factoryState = nullptr;
        Replace(factoryDevice, nullptr);
        return;
    }
    Replace(factoryDevice, factoryRenderer->pD3DDevice);
    factoryState = factoryRenderer->pRenderState;
}

// @fnv 0x00e93f50
void __cdecl NiD3DShaderProgramCreator_SetD3DRenderer(GraphicsRenderer* renderer)
{
    using namespace FnvShaderDevices;
    creatorRenderer = reinterpret_cast<NiDX9Renderer*>(renderer);
    Replace(creatorDevice, creatorRenderer ? creatorRenderer->pD3DDevice : nullptr);
}
