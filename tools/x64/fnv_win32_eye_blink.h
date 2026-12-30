#pragma once

// PC 011D59E0: one zero-filled byte. The manager writes 1 during construction;
// 005DD860 and 0064BCB0 transfer the full byte, not a coerced bool.
namespace FnvFace { extern unsigned char eyeBlink; }
void __cdecl BSFaceGenManager_SetUseProceduralEyeBlinking(unsigned char value);
unsigned char __cdecl BSFaceGenManager_GetUseProceduralEyeBlinking();
