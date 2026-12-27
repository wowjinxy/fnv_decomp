#pragma once

// 00485710: count is in 32-bit elements (not bytes); the data may be
// unaligned or a float array. The byte-swapping path copies it first.
void __cdecl TESForm_AddChunkArray_00485710(unsigned int tag, const void* data, unsigned int count);
