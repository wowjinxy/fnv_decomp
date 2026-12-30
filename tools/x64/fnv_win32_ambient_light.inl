#include "NiLight.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_types.h"

// 010A12CC. A75C00, A9B360, A75C10, A9B370 and A9B380 are forwarding
// jumps; use the inherited stream and equality slots.
class NiAmbientLight : public NiLight
{
public:
    NiAmbientLight() { effectType = 0; }
    const NiRTTI* GetRTTI() const override { return &FnvLightTypes::Ambient; }
    NiObject* MakeClone(CloningProcess& process) override
    {
        auto* copy = new NiAmbientLight;
        NiLight::CopyMemberData(copy, process);
        return copy;
    }
    void GetViewerStrings(NiViewerStringsArray* strings) override
    {
        NiLight::GetViewerStrings(strings);
        AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::Ambient.m_pcName));
    }
};
static_assert(sizeof(NiAmbientLight) == 0xf0);

// 00A9B330
NiObject* __cdecl NiAmbientLight_CreateObject()
{
    return new NiAmbientLight;
}
