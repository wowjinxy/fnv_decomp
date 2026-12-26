#pragma once
#include <stdarg.h>

int __cdecl hkString_vsnprintf(char* buf, int n, const char* fmt, va_list args);
int __cdecl hkString_snprintf(char* buf, int n, const char* fmt, ...);
