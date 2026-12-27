#pragma once
#include <stddef.h>

// The generated reader units cannot include all of windows.h. Use the
// same opaque Win32 type and C linkage as the SDK, not C++ void* imports.
struct _RTL_CRITICAL_SECTION;
extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
}

using FnvImageLock = _RTL_CRITICAL_SECTION;
