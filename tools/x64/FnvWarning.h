#pragma once

// Win32 005B5E40: the release code ignores its arguments and returns zero.
// The separate no-argument Warning() reads a thread-local counter.
int __cdecl Warning(const char* message, ...);
int __cdecl Warning(int context, const char* message, ...);
void __cdecl FNV_Warning(const char* message, ...);
