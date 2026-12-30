#pragma once

#include "NiQuaternion.h"

void __fastcall NiQuaternion_Squad(NiQuaternion*, int, float, const NiQuaternion&,
                                    const NiQuaternion&, const NiQuaternion&, const NiQuaternion&);

namespace FnvRotation {
void __cdecl Identity(float, const char*, const char*, void*);
void __cdecl SampleLinear(float, const char*, const char*, void*);
void __cdecl SampleBezier(float, const char*, const char*, void*);
void __cdecl SampleTCB(float, const char*, const char*, void*);
bool __cdecl InsertLinear(float, void**, unsigned*);
bool __cdecl InsertBezier(float, void**, unsigned*);
bool __cdecl InsertTCB(float, void**, unsigned*);
bool __cdecl InsertStep(float, void**, unsigned*);
}
