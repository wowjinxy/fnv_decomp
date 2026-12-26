#pragma once

// D88040 writes the complete zero-initialized PC word at 01269200.
// Simulation tests for 1, while the world utility checks for nonzero.
extern int hkOutOfMemoryState;
void __cdecl hkSetOutOfMemoryState(int value);

// DA4D90, DA5E9F and D0E0FD compare the complete word, not its low byte.
inline bool hkSimulationOutOfMemory()
{
    return hkOutOfMemoryState == 1;
}
