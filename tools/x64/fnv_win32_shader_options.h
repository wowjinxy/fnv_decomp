#pragma once

// PC 004DB563 writes one result per format; 00B6D5E0 reads the same slots.
extern unsigned char DAT_011f9194[15];
extern unsigned char DAT_011f9180; // refraction
extern unsigned char DAT_011f9181; // occlusion queries
extern unsigned int DAT_011f9168; // next accumulator
extern unsigned int DAT_011f916c; // shadow count
extern bool DAT_011c6fb9;

int __cdecl BSMAX_00647b70(int, int);
void __cdecl BSShaderManager_SetMaxShadowMaps(int);
void __cdecl BSShaderManager_EnableUseRefractionShader(unsigned char);
unsigned char __cdecl BSShaderManager_GetUseRefractionShader();
int __cdecl ShaderBuffer_GetCurrentBufferType();
