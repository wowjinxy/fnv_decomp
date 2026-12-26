#pragma once
#include <cstddef>

void __cdecl hkPackfileWriter_getCurrentVersion(char* dst, int capacity);
void __cdecl CopyIfNonEmpty(char* dst, const char* src, int count);
void* __cdecl hkString_memCpy(void* dst, const void* src, unsigned int count);
void __cdecl hkString_memSet(void* dst, int value, unsigned int count);
