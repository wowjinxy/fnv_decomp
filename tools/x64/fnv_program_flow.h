#pragma once

// PC 0040FBE0 is empty. Keep argument evaluation and caller stack cleanup.
// The no-argument entry is also called by locks and startup notifications.
void __cdecl ProgramFlow();
void __cdecl ProgramFlow(const char* message, ...);
