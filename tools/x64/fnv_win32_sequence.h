#pragma once
#include "NiObject.h"
#include "NiPointer.h"
#include "NiTObjectArray.h"
#include "NiTPrimitiveArray.h"

class NiTextKeyExtraData;
class NiTransformController;

// PC 01098454. 01021024 and 010984E4 identify the two array types.
// Slots 21-23 are jump thunks to NiObject, not new overrides.
class NiSequence : public NiObject {
public:
    static const NiRTTI ms_RTTI;
    NiSequence(const char* name, unsigned capacity, unsigned grow);
    ~NiSequence() override;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    unsigned AddNameControllerPair(const char*, NiTransformController*);
    void SetName(const char*);
    static void CreateFromKFFile(const char*, unsigned, NiPointer<NiSequence>&, const char*);

    char* m_pcName;
    NiTPrimitiveArray<char*> m_kStringArray;
    NiTObjectArray<NiPointer<NiTransformController>> m_kControllers;
    NiPointer<NiTextKeyExtraData> m_spTextKeyData;
    unsigned m_uiSequenceValue;
};
static_assert(sizeof(NiSequence) == 0x34);
static_assert(offsetof(NiSequence, m_pcName) == 8);
static_assert(offsetof(NiSequence, m_kStringArray) == 0xc);
static_assert(offsetof(NiSequence, m_kControllers) == 0x1c);
static_assert(offsetof(NiSequence, m_spTextKeyData) == 0x2c);
static_assert(offsetof(NiSequence, m_uiSequenceValue) == 0x30);

NiObject* __cdecl NiSequence_CreateObject();
