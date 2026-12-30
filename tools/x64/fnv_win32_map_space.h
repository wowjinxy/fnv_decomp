#pragma once

class MapMenu;
class TESWorldSpace;

// PC 011DA368, published by MapMenu::Create and cleared in ~MapMenu.
extern MapMenu* DAT_011da368;
void __cdecl MapMenu_RenderLocalMapGrid(char saveToDisk);
void __cdecl MapMenu_SetRootMapSpace(TESWorldSpace* space);
void __cdecl Interface_SetRootMapSpace(TESWorldSpace* space);
bool __cdecl FUN_007043c0();
