#pragma once
#include "BSNiNode.h"
#include <cstddef>

// 010C195C. C43660 deliberately leaves the flags for copying/loading.
// The last word is cleared by construction but is not serialized.
class BSValueNode : public BSNiNode {
public:
    BSValueNode();
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void UpdateWorldData(NiUpdateData&) override;
    virtual bool ParseNameForValue();

    unsigned char flags;
    int value;
    unsigned fieldB4;
};
static_assert(offsetof(BSValueNode, flags) == 0xac && offsetof(BSValueNode, value) == 0xb0);
static_assert(offsetof(BSValueNode, fieldB4) == 0xb4 && sizeof(BSValueNode) == 0xb8);
NiObject* BSValueNode_CreateObject();
