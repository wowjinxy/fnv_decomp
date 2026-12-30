#pragma once

namespace FnvRotation {
void __cdecl Fill(void*, unsigned, unsigned char);
void __cdecl FillLinear(void*, unsigned, unsigned char);
void __cdecl FillBezier(void*, unsigned, unsigned char);
void __cdecl FillTCB(void*, unsigned, unsigned char);
}
