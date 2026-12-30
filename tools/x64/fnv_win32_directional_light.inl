#include "NiDirectionalLight.h"
#include "NiViewerStrings.h"
#include "fnv_win32_light_types.h"

static_assert(sizeof(NiDirectionalLight) == 0xfc);
static_assert(offsetof(NiDirectionalLight, m_kDirection) == 0xf0);

// 00A75C20
NiDirectionalLight::NiDirectionalLight()
{
    effectType = 3;
    m_kDirection.x = 1.0f;
    m_kDirection.y = m_kDirection.z = 0.0f;
}

const NiRTTI* NiDirectionalLight::GetRTTI() const
{
    return &FnvLightTypes::Directional;
}

// 00A75CB0: first column of the updated world rotation, even if unchanged.
void NiDirectionalLight::UpdateWorldData(NiUpdateData& update)
{
    NiAVObject::UpdateWorldData(update);
    m_kDirection.x = m_kWorld.m_Rotate.m_pEntry[0][0];
    m_kDirection.y = m_kWorld.m_Rotate.m_pEntry[1][0];
    m_kDirection.z = m_kWorld.m_Rotate.m_pEntry[2][0];
    ++revID;
}

// 00A75CF0
NiObject* NiDirectionalLight::MakeClone(CloningProcess& process)
{
    auto* clone = new NiDirectionalLight;
    NiLight::CopyMemberData(clone, process);
    clone->m_kDirection = m_kDirection;
    return clone;
}

// 00A75D50
NiObject* __cdecl CreateNiDirectionalLight()
{
    return new NiDirectionalLight;
}

void NiDirectionalLight::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiLight::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::Directional.m_pcName));
}
