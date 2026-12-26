#pragma once
#include "hkMemoryRouter.h"

int __cdecl hkString_strLen(const char* text);
void __cdecl hkString_strCpy(char* dst, const char* src);
char* __cdecl hkString_strDup(const char* src, hkMemoryAllocator& heap);
char* __cdecl hkString_strDup_00cb1410(const char* src);
void __cdecl hkString_strFree(char* text, hkMemoryAllocator& heap);
void __cdecl hkString_strFree(int text);
