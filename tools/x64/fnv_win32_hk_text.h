#pragma once
#include <cstddef>
#include "hkOstream.h"

static_assert(sizeof(hkOstream) == 12 && offsetof(hkOstream, m_writer) == 8);

int __cdecl hkString_strLen(const char* text);
int __cdecl hkString_snprintf(char* buf, int n, const char* fmt, ...);

namespace FnvHkText {
void writeString(hkStreamWriter* writer, const char* text);
}
