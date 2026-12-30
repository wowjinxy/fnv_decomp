#pragma once

#include <stdarg.h>

int __cdecl BSvsprintf(char* buffer, const char* format, va_list arguments);
int __cdecl hkString_sprintf(char* buffer, const char* format, ...);
