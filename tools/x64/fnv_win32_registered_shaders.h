#pragma once
class NiD3DShaderInterface;
class GraphicsRenderer;

namespace FnvRendererShaders {
    void Initialize(GraphicsRenderer*);
    void Register(GraphicsRenderer*, NiD3DShaderInterface*);
    void Detach(GraphicsRenderer*, NiD3DShaderInterface*);
    void Purge(GraphicsRenderer*);
}
