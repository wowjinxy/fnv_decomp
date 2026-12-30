#pragma once

// The interface wrappers use the pointer as an opaque identity, not a Tile.
void __cdecl Interface_NewTimer(void*, float);
void __cdecl Interface_UpdateAllTimers();
void __cdecl Interface_ClearTimer(void*);
