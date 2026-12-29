#pragma once

class LoveTesterMenu;
class SPECIALBookMenu;

// Published after SetTileMenu, before the eight required controls are checked.
// These are non-owning; the cameras have separate reference-counted storage.
extern LoveTesterMenu* DAT_011da2c8;
extern SPECIALBookMenu* DAT_011daa38;

int __cdecl LoveTesterMenu_GetClassStatic();
int __cdecl SPECIALBookMenu_GetClassStatic();
