#pragma once
#include "NiExtraData.h"

// 0109FF64. Same array shape as NiStringsExtraData, distinct direct
// child of NiExtraData. The trailing selection is signed.
class NiSwitchStringExtraData final : public NiExtraData {
public:
    ~NiSwitchStringExtraData() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void FreeStrings();

    unsigned m_uiSize = 0;
    char** m_ppcValue = nullptr;
    int m_iIndex = -1;
};

static_assert(sizeof(NiSwitchStringExtraData) == 0x18);
static_assert(offsetof(NiSwitchStringExtraData, m_uiSize) == 0x0c);
static_assert(offsetof(NiSwitchStringExtraData, m_ppcValue) == 0x10);
static_assert(offsetof(NiSwitchStringExtraData, m_iIndex) == 0x14);
