#include "fnv_native_stream_bytes.h"
#include "NiViewerStrings.h"
#include <cstddef>
#include <cstring>
#include <new>

static_assert(sizeof(NiCullingProperty) == 0x1c && offsetof(NiCullingProperty, m_uFlags) == 0x18);

NiCullingProperty::NiCullingProperty(unsigned short storageFlags)
    : m_uFlags(storageFlags & 0xfffe)
{
}

NiCullingProperty::~NiCullingProperty() = default;
const NiRTTI* NiCullingProperty::GetRTTI() const { return NiCullingProperty_GetRTTI(); }

static NiCullingProperty* NewCullingProperty()
{
    void* memory = NiMemObject::operator new(sizeof(NiCullingProperty));
    if (!memory)
        return nullptr;
    // A8F530, A8F580 and A8F5B0 clear only bit 0 of the allocation.
    unsigned short flags;
    std::memcpy(&flags, static_cast<unsigned char*>(memory) + 0x18, sizeof(flags));
    return ::new (memory) NiCullingProperty(flags);
}

// @fnv 0x00a8f580
NiObject* __cdecl NiCullingProperty_CreateObject()
{
    return NewCullingProperty();
}

// @fnv 0x00a8f530
NiObject* NiCullingProperty::MakeClone(CloningProcess& process)
{
    auto* copy = NewCullingProperty();
    NiObjectNET::CopyMemberData(copy, process);
    copy->m_uFlags = m_uFlags;
    return copy;
}

// @fnv 0x00a8f650
void NiCullingProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_uFlags);
}

// @fnv 0x00a815c0
void NiCullingProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_uFlags);
}

// @fnv 0x00a9a5b0
bool NiCullingProperty::IsEqual(NiObject* other) const
{
    return NiObjectNET::IsEqual(other) &&
           !((m_uFlags ^ static_cast<NiCullingProperty*>(other)->m_uFlags) & 1);
}

// @fnv 0x00a8f690
void NiCullingProperty::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiProperty::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(g_cullingPropertyRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString("bCulled", (m_uFlags & 1) != 0));
}
