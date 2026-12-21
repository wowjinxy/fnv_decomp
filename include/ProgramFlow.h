#pragma once

// PC 0040FBE0. The release build ignores the entire diagnostic argument list.
// This is distinct from Warning (005B5E40) and the live console output gate.
void __cdecl ProgramFlow(const char* format, ...);
