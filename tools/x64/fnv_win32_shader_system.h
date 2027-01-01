#pragma once

class GraphicsRenderer;
class NiDX9Renderer;

// The native and original render-state representations share E81940's
// owners. The E911E0 state step runs between device and library binding.
namespace FnvShaderSystem {
    void BindDevices(NiDX9Renderer*);
    void AttachLibraries(GraphicsRenderer*);
    void DetachPass();
    void DetachDevices();
}

int __cdecl NiD3DShaderInterface_ShutdownShaderSystem();
