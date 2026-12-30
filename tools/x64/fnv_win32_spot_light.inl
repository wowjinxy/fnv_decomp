#include "NiSpotLight.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_light_types.h"

static_assert(sizeof(NiSpotLight) == 0x114 && offsetof(NiSpotLight, m_kWorldDir) == 0xfc);
static_assert(offsetof(NiSpotLight, m_f0108) == 0x108 && offsetof(NiSpotLight, m_f010c) == 0x10c);
static_assert(offsetof(NiSpotLight, m_f0110) == 0x110);

// 00A94CE0, 010A01CC
NiSpotLight::NiSpotLight() : m_f0108(0.f), m_f010c(0.f), m_f0110(1.f)
{
    effectType = 4;
    m_kWorldDir.x = 1.f;
    m_kWorldDir.y = m_kWorldDir.z = 0.f;
}

const NiRTTI* NiSpotLight::GetRTTI() const { return &FnvLightTypes::Spot; }

NiObject* __cdecl NiSpotLight_CreateObject()
{
    return new NiSpotLight;
}

// 00A94C00
void NiSpotLight::CopyMemberData(NiSpotLight* dst, CloningProcess& proc)
{
    NiPointLight::CopyMemberData(dst, proc);
    dst->m_kWorldDir = m_kWorldDir;
    dst->m_f0108 = m_f0108;
    dst->m_f010c = m_f010c;
    dst->m_f0110 = m_f0110;
}

NiObject* NiSpotLight::MakeClone(CloningProcess& process)
{
    auto* clone = new NiSpotLight;
    CopyMemberData(clone, process);
    return clone;
}

// 00A94D90: the point update increments the revision too.
void NiSpotLight::UpdateWorldData(NiUpdateData& update)
{
    NiPointLight::UpdateWorldData(update);
    m_kWorldDir.x = m_kWorld.m_Rotate.m_pEntry[0][0];
    m_kWorldDir.y = m_kWorld.m_Rotate.m_pEntry[1][0];
    m_kWorldDir.z = m_kWorld.m_Rotate.m_pEntry[2][0];
    ++revID;
}

// 00A94E40: older NIFs have no inner angle. The writer always emits it.
void NiSpotLight::LoadBinary(NiStream& stream)
{
    NiPointLight::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_f0108);
    if (stream.m_uiNifFileVersion >= 0x14020005)
        FnvStartup::ReadStreamValue(stream, m_f010c);
    FnvStartup::ReadStreamValue(stream, m_f0110);
}

void NiSpotLight::SaveBinary(NiStream& stream)
{
    NiPointLight::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_f0108);
    FnvStartup::WriteStreamValue(stream, m_f010c);
    FnvStartup::WriteStreamValue(stream, m_f0110);
}

void NiSpotLight::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPointLight::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::Spot.m_pcName));
    AppendViewerString(*strings, m_kWorldDir.GetViewerString_00a59af0("m_kWorldDir"));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fOuterSpotAngle", m_f0108));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fInnerSpotAngle", m_f010c));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fSpotExponent", m_f0110));
}
