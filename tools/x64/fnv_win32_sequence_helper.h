#pragma once
#include "NiObjectNET.h"
#include "NiRTTI.h"

// 010983BC: A47350/60 jump to NiObjectNET::LoadBinary/LinkObject,
// A62130/40 forward registration/equality, and A44840 returns this.
class NiSequenceStreamHelper final : public NiObjectNET {
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
};
static_assert(sizeof(NiSequenceStreamHelper) == 0x18);

NiObject* __cdecl NiSequenceStreamHelper_CreateObject();
