#pragma once

// 011AD80C: both 00B7C190 and 00BFCCF5 select the noise source with this byte.
extern unsigned char DAT_011ad80c;
void __cdecl BSShaderManager_SetUseNoiseMap(unsigned char value);
