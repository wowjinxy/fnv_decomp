#pragma once

// 0086BFF0 installs the callback, 00B54280 clears it, 0086F330 samples it.
using ShaderClock = float (__cdecl *)(int);
extern ShaderClock DAT_011f91f0;
extern float DAT_011f940c[4];

float __cdecl BSShaderManager_CalculateTime(int mode);
void __cdecl BSShaderManager_SetTimerFunc(ShaderClock fn);
void __cdecl BSShaderManager_UpdateTimers();
