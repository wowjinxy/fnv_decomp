#pragma once

namespace FnvFrame {
extern bool MenuMode;        // 011DEA2B, includes opening the Pip-Boy
extern bool InDialog;        // 011DEA2C
extern bool InPauseFade;     // 011DEA2D, written twice in OnIdle
extern bool ConsoleVisible;  // 011DEA2E
extern unsigned FrameCount;  // 011A2FE0, includes menu frames
extern unsigned ActiveFrame; // 011F9138, advanced only when 011DEA2B is clear
extern int TrackingUpdates;  // 011DF674, per-frame signed limit check at 008A33B6
static_assert(sizeof(InPauseFade) == 1 && sizeof(ActiveFrame) == 4);
}
bool __cdecl TESMain_GetIsInPauseFade();
