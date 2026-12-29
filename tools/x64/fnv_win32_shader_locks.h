#pragma once

// 00B97C10: lock counts by slot, not by D3D state ID. Restore calls
// decrement the fixed counter before asking the setter to submit again.
extern int DAT_011ff9d8[21];
void __cdecl BSRenderState_SetZEnable(bool enabled, int lock);
void __cdecl BSRenderState_SetZWriteEnable(unsigned char enabled, unsigned lock);
void __cdecl BSRenderState_SetAlphaBlendEnable(bool enabled, int lock);
void __cdecl BSRenderState_SetColorWriteEnable(unsigned mask, int lock);
