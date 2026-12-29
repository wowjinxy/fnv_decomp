// PC 010A0E0C. NiFogProperty is streamable, not a scene-state slot.
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_native_stream_bytes.h"
#include "fnv_win32_scene_defaults.h"

static_assert(sizeof(NiFogProperty) == 0x2c && NiProperty::COUNT == 7);
static_assert(offsetof(NiFogProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiFogProperty, m_fDepth) == 0x1c);
static_assert(offsetof(NiFogProperty, m_kColor) == 0x20);
static_assert(offsetof(NiStream, m_usNiPropertyFlags) == 0x288);
const NiRTTI NiFogProperty::ms_RTTI("NiFogProperty", &NiProperty::ms_RTTI);
static fnv_scene::DefaultProperty fogDefault; // 011F5F3C

NiFogProperty::~NiFogProperty() = default;
const NiRTTI* NiFogProperty::GetRTTI() const { return &ms_RTTI; }
enum NiProperty::Type NiFogProperty::GetType() const { return FOG; }

// @fnv 0x00a99fd0
NiObject* __cdecl CreateNiFogProperty()
{
    return new NiFogProperty();
}

// @fnv 0x00a9a090
void NiFogProperty__SDMInit()
{
    fogDefault.Set(new NiFogProperty());
}

// @fnv 0x00a9a120
void NiFogProperty__SDMShutdown()
{
    fogDefault.Set(nullptr);
}

// @fnv 0x00a99f60
NiObject* NiFogProperty::MakeClone(CloningProcess& process)
{
    if (!m_spControllers)
    {
        NiObject::CopyMemberData(this, process);
        return this;
    }
    auto* copy = new NiFogProperty();
    CopyFogMembers(copy, process);
    return copy;
}

// 00A99E00 also serves BSFogProperty. Stop at the end of the base color.
void NiFogProperty::CopyFogMembers(NiFogProperty* copy, CloningProcess& process)
{
    NiObjectNET::CopyMemberData(copy, process);
    copy->m_uFlags = m_uFlags;
    copy->m_fDepth = m_fDepth;
    copy->m_kColor = m_kColor;
}

// @fnv 0x00a9a030
bool NiFogProperty::IsEqual(NiObject* other) const
{
    if (!NiObjectNET::IsEqual(other))
        return false;
    const auto* rhs = static_cast<NiFogProperty*>(other);
    return ((m_uFlags ^ rhs->m_uFlags) & 7) == 0 && m_fDepth == rhs->m_fDepth &&
           m_kColor.r == rhs->m_kColor.r && m_kColor.g == rhs->m_kColor.g &&
           m_kColor.b == rhs->m_kColor.b;
}

// @fnv 0x00a9a150
void NiFogProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
    {
        const unsigned raw = stream.m_usNiPropertyFlags;
        m_uFlags = stream.m_uiNifFileVersion < 0x05000016
            ? ((raw >> 1) & 1) | ((raw >> 2) & 6) : raw & 7;
    }
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
    FnvStartup::ReadStreamValue(stream, m_fDepth);
    m_kColor.LoadBinary(stream);
}

// @fnv 0x00a9a230
void NiFogProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
    FnvStartup::WriteStreamValue(stream, m_fDepth);
    m_kColor.SaveBinary(stream);
}

// @fnv 0x00a9a2a0
void NiFogProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("Enable", (m_uFlags & 1) != 0));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("Depth", m_fDepth));
    AppendViewerString(*strings, NiFogProperty_GetViewerString("Function", FogFunction((m_uFlags >> 1) & 3)));
    AppendViewerString(*strings, m_kColor.GetViewerString("Color"));
}
