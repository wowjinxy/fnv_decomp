#pragma once

class FORenderedMenu;

// PC 00707AD0 assumes a manager; 00705990 separately checks the ready byte.
FORenderedMenu* __cdecl Interface_GetCurrentRenderedMenu();
FORenderedMenu* __cdecl Interface_GetPipboy();
bool __cdecl InterfaceManager_IsInPipboyMenu();
bool __cdecl Interface_IsMenuIDVisible(int menuID, unsigned int fadeMask);
