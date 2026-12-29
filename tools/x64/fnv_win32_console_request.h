#pragma once

// 0070ED10/20 pass the raw byte, distinct from visibility and the frame snapshot.
unsigned char __cdecl TESMain_GetOpenConsole();
void __cdecl TESMain_SetOpenConsole(unsigned char value);
