#pragma once
// The host SDK is included in local namespaces in several of these
// translation units. Keep the imports C-linked with the Win32 ABI.
namespace FnvSync {
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
__declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, long, long, const char*);
}
}
