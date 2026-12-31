#pragma once

class NiD3DShaderFactory;
namespace FnvShaderFactory {
    // 0126FA0C is cleared after the deleting destructor, not by the base.
    extern NiD3DShaderFactory* d3d;
}

void* __cdecl NiD3DShaderFactory_GetD3DShaderFactory();
int __cdecl NiShaderFactory_ReportError(int, int, const char*, ...);
