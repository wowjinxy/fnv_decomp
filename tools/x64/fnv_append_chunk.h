#pragma once

// 00485990: size is in bytes, including for element-array callers.
void __cdecl AppendChunk(unsigned int tag, const void* data, unsigned int bytes);
