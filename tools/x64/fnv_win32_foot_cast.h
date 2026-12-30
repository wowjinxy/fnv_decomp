#pragma once

// PC 01267C1C: the frame resets the same accumulator that foot IK updates.
extern float DAT_01267c1c;
void __cdecl bhkRagdollController_ResetFootCastTimer();
