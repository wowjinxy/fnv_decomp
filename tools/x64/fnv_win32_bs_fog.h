#pragma once

#include "NiFogProperty.h"
#include "NiPlane.h"

// PC vtable 010B9E38. Everything except the four overrides is inherited.
class BSFogProperty : public NiFogProperty
{
public:
    static const NiRTTI ms_RTTI;

    BSFogProperty();
    ~BSFogProperty() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;

    void SetDepthParams(float depth);
    void SetEnabled(bool enabled)
    {
        m_uFlags = enabled ? (m_uFlags | 1) : (m_uFlags & ~1);
    }
    void SetFog(float start, float end)
    {
        nearDepth = start;
        fEndDistance = end;
    }
    void SetWaterFog(float start, float end)
    {
        fStartWaterDistance = start;
        fEndWaterDistance = end;
    }

    float nearDepth, fEndDistance, fStartWaterDistance, fEndWaterDistance;
    NiPlane kPlane;
    float fFalloff, fHeight;
    NiColor waterColor;
    float density;
};

static_assert(sizeof(BSFogProperty) == 0x64);
static_assert(offsetof(BSFogProperty, nearDepth) == 0x2c);
static_assert(offsetof(BSFogProperty, fEndDistance) == 0x30);
static_assert(offsetof(BSFogProperty, fStartWaterDistance) == 0x34);
static_assert(offsetof(BSFogProperty, fEndWaterDistance) == 0x38);
static_assert(offsetof(BSFogProperty, kPlane) == 0x3c);
static_assert(offsetof(BSFogProperty, fFalloff) == 0x4c);
static_assert(offsetof(BSFogProperty, fHeight) == 0x50);
static_assert(offsetof(BSFogProperty, waterColor) == 0x54);
static_assert(offsetof(BSFogProperty, density) == 0x60);
