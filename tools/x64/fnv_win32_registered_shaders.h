#pragma once
class NiD3DShaderInterface;
class GraphicsRenderer;

namespace FnvRendererShaders {
    void Register(GraphicsRenderer*, NiD3DShaderInterface*);
    void Purge(GraphicsRenderer*);
}
