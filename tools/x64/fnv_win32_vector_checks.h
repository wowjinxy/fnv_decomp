#pragma once
#include "hkBool.h"
#include <string.h>

class hkVector4;
static_assert(sizeof(hkBool) == 1);
// MSVC Win32: ECX holds the packet; the return buffer (aggregate) and
// optional tolerance travel on the stack, not in EDX.
struct VectorBoolResult { hkBool* value; };
static_assert(sizeof(VectorBoolResult) == 4);

unsigned char* S00c7f4a0_Call(unsigned char*, const float*, int);
hkBool* __fastcall VectorCheckFinite3(const hkVector4*, VectorBoolResult);
hkBool* __fastcall VectorCheckFinite4(const hkVector4*, VectorBoolResult);
hkBool* __fastcall VectorIsNormalized3(const hkVector4*, VectorBoolResult, float);
hkBool* __fastcall VectorIsNormalized4(const hkVector4*, VectorBoolResult, float);

namespace FnvHavok {
inline bool finite3(const hkVector4& packet) {
    hkBool out;
    return *VectorCheckFinite3(&packet, {&out});
}
}
