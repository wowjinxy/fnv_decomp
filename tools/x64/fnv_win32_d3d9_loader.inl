#include "fnv_win32_d3d9_loader.h"

// Zero-fill on process start. E694B1 sets this on successful Ex creation;
// E6EC20 drops the API pointer but does not reset the pool selector.
bool DAT_0126f0d0 = false;

namespace FnvD3D9 {
Module library = nullptr;
IDirect3D9* api = nullptr;
Create9 create = nullptr;
Create9Ex createEx = nullptr;
}

// @fnv 0x00e69410
bool __cdecl InitD3D9CreateFunctions()
{
    if (FnvD3D9::create)
        return true;
    FnvD3D9::library = FnvD3D9::LoadLibraryA("D3D9.DLL");
    if (!FnvD3D9::library)
        return false;
    FnvD3D9::createEx = reinterpret_cast<FnvD3D9::Create9Ex>(
        FnvD3D9::GetProcAddress(FnvD3D9::library, "Direct3DCreate9Ex"));
    FnvD3D9::create = reinterpret_cast<FnvD3D9::Create9>(
        FnvD3D9::GetProcAddress(FnvD3D9::library, "Direct3DCreate9"));
    return FnvD3D9::create != nullptr;
}
