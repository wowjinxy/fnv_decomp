#pragma once

class GraphicsRenderer;
struct IDirect3DDevice9;
class NiDX9Renderer;
namespace FnvStartup { class DX9RenderState; }

namespace FnvShaderDevices {
extern IDirect3DDevice9* factoryDevice;       // 0126FA18
extern NiDX9Renderer* factoryRenderer;        // 0126FA1C
extern FnvStartup::DX9RenderState* factoryState; // 0126FA20
extern IDirect3DDevice9* creatorDevice;       // 0126FA28
extern NiDX9Renderer* creatorRenderer;        // 0126FA2C
}

void __cdecl NiD3DShaderProgramFactory_SetD3DRenderer(GraphicsRenderer*);
void __cdecl NiD3DShaderProgramCreator_SetD3DRenderer(GraphicsRenderer*);
