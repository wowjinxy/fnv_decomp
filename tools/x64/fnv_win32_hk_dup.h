#pragma once
#include "hkMemoryRouter.h"

#include "fnv_win32_hk_string_calls.h"
char* __cdecl hkString_strDup(const char* src, hkMemoryAllocator& heap);
char* __cdecl hkString_strNdup(const char* src, int limit, hkMemoryAllocator& heap);
void __cdecl CopyIfNonEmpty(char* dest, const char* src, int count);
void __cdecl hkString_strFree(char* text, hkMemoryAllocator& heap);
void __cdecl hkString_strFree(int text);
