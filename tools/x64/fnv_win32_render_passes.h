#pragma once

// BSShaderManager. 00B54280 initializes these before GPU detection.
extern int DAT_011f91c0;          // 004DC060(false)
extern unsigned int DAT_011f91bc; // 004DC060(true)
extern int DAT_011f91d8;          // enabled lighting passes
void __cdecl BSShaderManager_SetEnabledPasses(int);
int __cdecl BSShaderManager_GetEnabledPasses();

// Main::InitSceneGraph. The caster bits are not the lighting pass mask.
extern unsigned int DAT_011ad82c;
extern unsigned char DAT_011dea28; // static menu background
