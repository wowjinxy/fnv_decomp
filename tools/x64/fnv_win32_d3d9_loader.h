#pragma once

// Avoid including the platform headers in the renderer packets with
// their own partial D3D declarations. These are the Win32 import types.
struct HINSTANCE__;
struct IDirect3D9;
struct IDirect3D9Ex;
extern bool DAT_0126f0d0; // D3D9Ex resource pool selector
namespace FnvD3D9 {
using Module = HINSTANCE__*;
using Proc = int (__stdcall*)();
using Create9 = IDirect3D9* (__stdcall*)(unsigned);
using Create9Ex = long (__stdcall*)(unsigned, IDirect3D9Ex**);
extern Module library;   // 0126F0D4
extern IDirect3D9* api;  // 0126F0D8: D3D9 or the base interface of 9Ex
extern Create9 create;   // 0126F0DC
extern Create9Ex createEx; // 0126F0E0
extern "C" __declspec(dllimport) Module __stdcall LoadLibraryA(const char*);
extern "C" __declspec(dllimport) Proc __stdcall GetProcAddress(Module, const char*);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(Module);
}
bool __cdecl InitD3D9CreateFunctions();
