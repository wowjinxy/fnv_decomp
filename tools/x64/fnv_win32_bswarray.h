#pragma once
#include "NiIntegersExtraData.h"

class NiAVObject;

// 010C357C: the array owns 32-bit words, not floating-point values.
// The stream factory clears the default BSW key before loading the file name.
class BSWArray final : public NiIntegersExtraData {
public:
    BSWArray();
    BSWArray(unsigned count, const int* values);
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    static BSWArray* Find(NiAVObject* host);
    static void InitSDM();
    static void KillSDM();
};

static_assert(sizeof(BSWArray) == 0x14);
static_assert(offsetof(BSWArray, m_uiSize) == 0x0c);
static_assert(offsetof(BSWArray, m_piValue) == 0x10);
