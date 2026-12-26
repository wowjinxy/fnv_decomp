#pragma once

void* __cdecl hkString_memMove(char* dst, const char* src, int count);

namespace FnvConstraint {
// 010CB7A8: D27771, D27A12 and D27C0F index unsigned words with flags & 7.
extern const unsigned short extraBytes[8];
}
