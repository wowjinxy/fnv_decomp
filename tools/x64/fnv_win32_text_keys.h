#pragma once
#include "NiExtraData.h"
#include "NiRTTI.h"
#include <cstddef>

class TimedTextEntry {
public:
    // A46B50 constructs only the handle. MSVC emits the array count
    // prefix because the NiFixedString subobject needs destruction.
    float m_fTime;
    NiFixedString m_kText;

    static void* operator new[](size_t bytes);
    static void operator delete[](void* storage) noexcept;
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
    float GetTime() const { return m_fTime; }
    const char* GetText() const { return m_kText.m_kHandle; }
};
static_assert(sizeof(TimedTextEntry) == 8 && offsetof(TimedTextEntry, m_kText) == 4);

class NiTextKeyExtraData : public NiExtraData {
public:
    static const NiRTTI ms_RTTI;
    ~NiTextKeyExtraData() override;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    NiObject* MakeClone(CloningProcess&) override;
    void CopyMembers(NiTextKeyExtraData*, CloningProcess&);
    void LoadBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    TimedTextEntry* GetKeys(unsigned& count) const {
        count = m_uiNumKeys;
        return m_pKeys;
    }

    unsigned m_uiNumKeys = 0;
    TimedTextEntry* m_pKeys = nullptr;
};
static_assert(sizeof(NiTextKeyExtraData) == 0x14 && offsetof(NiTextKeyExtraData, m_uiNumKeys) == 0xc &&
              offsetof(NiTextKeyExtraData, m_pKeys) == 0x10);

NiObject* __cdecl NiTextKeyExtraData_CreateObject();
