#pragma once
#include "NiPSysFieldModifier.h"

// 00C31FF0: ECX points to the field base; EAX returns the same address.
NiPSysFieldModifier* __fastcall ConstructFieldModifier(NiPSysFieldModifier*);
static_assert(sizeof(NiPSysFieldModifier) == 0x30);
static_assert(offsetof(NiPSysFieldModifier, m_pkFieldObj) == 0x18);
static_assert(offsetof(NiPSysFieldModifier, m_bUseMaxDistance) == 0x24);
static_assert(offsetof(NiPSysFieldModifier, m_fMaxDistanceSqr) == 0x2c);
