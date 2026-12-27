#pragma once
#include "fnv_point_zero.h"

class NiSphereBV;
// 00EAB8A0: same ECX and two stack arguments as the PC thiscall. Retain
// the existing Win32 helper's public ABI including its unused EDX slot.
NiSphereBV* __fastcall InitSphereFromParams(NiSphereBV*, void*, float, const int*);

namespace FnvPoint {
inline void InitUnitSphere(void* destination)
{
    InitSphereFromParams(static_cast<NiSphereBV*>(destination), nullptr, 1.0f,
                         reinterpret_cast<const int*>(&NiPoint3::ZERO));
}
}
