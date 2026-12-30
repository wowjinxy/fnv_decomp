#include "NiPointLight.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_light_types.h"

// 00A7D670, 0109DD0C. Same size as directional, but these are coefficients.
NiPointLight::NiPointLight() : m_afAttenuation{0.f, 1.f, 0.f}
{
    effectType = 2;
}

NiPointLight::~NiPointLight() = default;
const NiRTTI* NiPointLight::GetRTTI() const { return &FnvLightTypes::Point; }

// 00A7D6E0
NiObject* __cdecl NiPointLight_CreateObject()
{
    return new NiPointLight;
}

// 00A7D6A0
void NiPointLight::CopyMemberData(NiPointLight* dst, CloningProcess& proc)
{
    NiLight::CopyMemberData(dst, proc);
    for (unsigned i = 0; i < 3; ++i)
        dst->m_afAttenuation[i] = m_afAttenuation[i];
}

NiObject* NiPointLight::MakeClone(CloningProcess& process)
{
    auto* clone = new NiPointLight;
    CopyMemberData(clone, process);
    return clone;
}

void NiPointLight::UpdateWorldData(NiUpdateData& update)
{
    NiAVObject::UpdateWorldData(update);
    ++revID;
}

void NiPointLight::LoadBinary(NiStream& stream)
{
    NiLight::LoadBinary(stream);
    for (auto& value : m_afAttenuation)
        FnvStartup::ReadStreamValue(stream, value);
}

void NiPointLight::SaveBinary(NiStream& stream)
{
    NiLight::SaveBinary(stream);
    for (const auto& value : m_afAttenuation)
        FnvStartup::WriteStreamValue(stream, value);
}

void NiPointLight::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiLight::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvLightTypes::Point.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fAtten0", m_afAttenuation[0]));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fAtten1", m_afAttenuation[1]));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fAtten2", m_afAttenuation[2]));
}
