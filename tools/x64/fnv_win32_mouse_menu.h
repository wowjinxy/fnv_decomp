#pragma once

bool __cdecl Interface_IsTopMenuID(int menuID); // 00702450
void __cdecl Interface_SetCursorPos(float x, float y); // 00703080, normalized
// Both surgery calls take pixels. Only 007E41F0 converts them to fractions.
void __cdecl Interface_SetSurgeryCursorPos(int x, int y); // 00706230
void __cdecl SurgeryMenu_SetCursorPos(int x, int y);      // 007E41F0
