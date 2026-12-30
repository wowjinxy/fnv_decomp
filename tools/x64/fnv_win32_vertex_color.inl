// 0109B72C. NiPropertyState does not have a slot for this legacy type.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiVertexColorProperty) == 0x1c);
static_assert(offsetof(NiVertexColorProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiVertexColorProperty, m_spControllers) == 0xc);
static_assert(NiProperty::COUNT == 7 && NiProperty::VERTEX_COLOR == 10);
static_assert(offsetof(NiStream, m_usNiPropertyFlags) == 0x288);

// 00FB5730, 00A5F200, 00DC9E60, 00A5F1E0
const NiRTTI NiVertexColorProperty::ms_RTTI("NiVertexColorProperty", &NiProperty::ms_RTTI);
const NiRTTI* NiVertexColorProperty::GetRTTI() const { return &ms_RTTI; }
enum NiProperty::Type NiVertexColorProperty::GetType() const { return VERTEX_COLOR; }
NiVertexColorProperty::NiVertexColorProperty() throw() : m_uFlags(8) {}

// 00A5F280
NiObject* __cdecl NiVertexColorProperty_CreateObject()
{
    return new NiVertexColorProperty;
}

// 00A5F210. No alpha force-clone flag on this path.
NiObject* NiVertexColorProperty::MakeClone(CloningProcess& cloning)
{
    if (!m_spControllers)
    {
        NiObject::CopyMemberData(this, cloning);
        return this;
    }
    auto* copy = new NiVertexColorProperty;
    NiObjectNET::CopyMemberData(copy, cloning);
    copy->m_uFlags = m_uFlags;
    return copy;
}

// 00A5F2B0. The old enum inputs are shifted, not masked to their field widths.
void NiVertexColorProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_uFlags = stream.m_usNiPropertyFlags & 7;
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
    if (stream.m_uiNifFileVersion < 0x14010002)
    {
        unsigned source, lighting;
        FnvStartup::ReadStreamValue(stream, source);
        m_uFlags = static_cast<unsigned short>((m_uFlags & 0xffcf) | (source << 4));
        FnvStartup::ReadStreamValue(stream, lighting);
        m_uFlags = static_cast<unsigned short>((m_uFlags & 0xfff7) | (lighting << 3));
    }
}

// 00A815C0
void NiVertexColorProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
}

// 00A5F090. The model loader's separate 0043B260 compares the whole word.
bool NiVertexColorProperty::IsEqual(NiObject* other) const
{
    return NiObjectNET::IsEqual(other) &&
           ((m_uFlags ^ static_cast<NiVertexColorProperty*>(other)->m_uFlags) & 0x38) == 0;
}

// 00A5F3A0
void NiVertexColorProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, BuildSourceString("Source Mode", (m_uFlags >> 4) & 3));
    AppendViewerString(*strings, BuildLightingEnumString("Lighting Mode", (m_uFlags >> 3) & 1));
}
