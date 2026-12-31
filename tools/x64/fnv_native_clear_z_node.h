#pragma once

#include "NiNode.h"

class BSClearZNode : public NiNode
{
public:
    BSClearZNode();
#ifdef _M_IX86
    ~BSClearZNode() override;
    NiObject* MakeClone(CloningProcess&) override;
#endif
    const NiRTTI* GetRTTI() const override;
    void OnVisible(NiCullingProcess&) override;

private:
    bool useCustomFrustum;
    bool clearEnabled;
    float farPlane;
    float nearPlane;
};
