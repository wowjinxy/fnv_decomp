#pragma once

// PC 00464F30 returns the first stack word. The callers have different
// signatures and own the pointed-to data; neither helper dereferences it.
const char* __cdecl PrepareScriptMessage(const char* text, bool flag);
unsigned int __cdecl NavCellKey(unsigned int key);
