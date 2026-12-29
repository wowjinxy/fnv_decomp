#pragma once
#include "fnv_x64.h"

// PC 0040B460 and 004019A0 are cdecl wrappers around the corresponding
// Win32 interlocked imports. The new 32-bit value is returned in EAX,
// even for sites that discard it or consume only the low word.
namespace FnvAtomic {
inline long __cdecl Increment(void* slot)
{
    return FnvWin32InterlockedIncrement(static_cast<volatile long*>(slot));
}
inline long __cdecl Decrement(void* slot)
{
    return FnvWin32InterlockedDecrement(static_cast<volatile long*>(slot));
}
}
