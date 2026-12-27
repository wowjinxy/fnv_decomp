#pragma once

// PC 0040FBE0 is empty. Keep argument evaluation and caller stack cleanup.
// The no-argument entry is also called by locks and startup notifications.
void __cdecl ProgramFlow();
void __cdecl ProgramFlow(const char* message, ...);

namespace SaveMessages {
extern const char SizeWithForm[];
extern const char Size[];
extern const char WriteWithForm[];
extern const char Write[];
extern const char OversizedBlock[];
}
