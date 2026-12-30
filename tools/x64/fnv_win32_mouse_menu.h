#pragma once

bool __cdecl Interface_IsTopMenuID(int menuID); // 00702450
// Both surgery calls take pixels. Only 007E41F0 converts them to fractions.
void __cdecl Interface_SetSurgeryCursorPos(int x, int y); // 00706230
void __cdecl SurgeryMenu_SetCursorPos(int x, int y);      // 007E41F0
