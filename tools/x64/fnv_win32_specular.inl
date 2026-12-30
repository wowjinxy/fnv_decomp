// PC 010A02E4. Registered for streaming, not part of the seven-slot state.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiSpecularProperty) == 0x1c);
static_assert(offsetof(NiSpecularProperty, m_uFlags) == 0x18);
static_assert(NiProperty::COUNT == 7 && NiProperty::SPECULAR == 9);
static_assert(offsetof(NiStream, m_usNiPropertyFlags) == 0x288);

// 00FB6320 constructs 011F5ECC with parent 011F4420.
const NiRTTI NiSpecularProperty::ms_RTTI("NiSpecularProperty", &NiProperty::ms_RTTI);
const NiRTTI* NiSpecularProperty::GetRTTI() const { return &ms_RTTI; }
enum NiProperty::Type NiSpecularProperty::GetType() const { return SPECULAR; }
NiSpecularProperty::NiSpecularProperty() throw() : m_uFlags(0) {}

// 00A95160
NiObject* __cdecl NiSpecularProperty_CreateObject()
{
    return new NiSpecularProperty;
}

// 00A95110 always allocates, irrespective of the controller chain.
NiObject* NiSpecularProperty::MakeClone(CloningProcess& cloning)
{
    auto* copy = new NiSpecularProperty;
    NiObjectNET::CopyMemberData(copy, cloning);
    copy->m_uFlags = m_uFlags;
    return copy;
}

// Shared PC routines 00A95190, 00A815C0 and 00A9A5B0.
void NiSpecularProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_uFlags = stream.m_usNiPropertyFlags & 1;
    else
        FnvStartup::ReadStreamValue(stream, m_uFlags);
}

void NiSpecularProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
}

bool NiSpecularProperty::IsEqual(NiObject* other) const
{
    return NiObjectNET::IsEqual(other) &&
           ((m_uFlags ^ static_cast<NiSpecularProperty*>(other)->m_uFlags) & 1) == 0;
}

// 00A951F0
void NiSpecularProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("m_bSpec", (m_uFlags & 1) != 0));
}
