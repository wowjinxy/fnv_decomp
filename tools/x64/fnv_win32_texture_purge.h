#pragma once

// PC 0086EF60 returns the stored byte. 00A61E03 uses a signed limit.
unsigned char __cdecl BSTexturePalette_IsPartiallyPurged();
void __cdecl BSTexturePalette_PurgeUnusedTextures();
int __cdecl BSTexturePalette_GetMaxTexturesToPurge();
void __cdecl BSTexturePalette_SetMaxTexturesToPurge(int);
extern int DAT_011a95fc;
