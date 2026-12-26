#pragma once
#include <cstddef>
#include "hkOstream.h"
#include "fnv_win32_hk_format.h"

static_assert(sizeof(hkOstream) == 12 && offsetof(hkOstream, m_writer) == 8);

int __cdecl hkString_strLen(const char* text);

namespace FnvHkText {
void writeString(hkStreamWriter* writer, const char* text);
}
