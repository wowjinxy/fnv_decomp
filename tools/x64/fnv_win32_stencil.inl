// Win32 vtable 0101E07C. GetRTTI lives in nistencilproperty.cpp.
#include "fnv_native_stream_bytes.h"

const NiRTTI NiStencilProperty::ms_kRTTI("NiStencilProperty", &NiProperty::ms_RTTI);
NiStencilProperty::~NiStencilProperty() = default;
enum NiProperty::Type NiStencilProperty::GetType() const { return STENCIL; }

static NiStencilProperty* NewStencilProperty()
{
    // AA13E0, followed by the explicit null check in the three optimized paths.
    void* memory = NiMemObject::operator new(sizeof(NiStencilProperty));
    return memory ? ::new (memory) NiStencilProperty : nullptr;
}

// @fnv 0x00a6f410
NiObject* __cdecl NiStencilProperty_CreateObject()
{
    return NewStencilProperty();
}

// @fnv 0x00a6f390
NiObject* NiStencilProperty::MakeClone(CloningProcess& process)
{
    if (!m_spControllers)
    {
        NiObject::CopyMemberData(this, process);
        return this;
    }
    auto* copy = NewStencilProperty();
    NiObjectNET::CopyMemberData(copy, process);
    copy->mode = mode;
    copy->reference = reference;
    copy->mask = mask;
    return copy;
}

// @fnv 0x00a6f070
bool NiStencilProperty::IsEqual(NiObject* other) const
{
    if (!NiObjectNET::IsEqual(other))
        return false;
    const auto* rhs = static_cast<NiStencilProperty*>(other);
    return mode == rhs->mode && reference == rhs->reference && mask == rhs->mask;
}

// @fnv 0x00a6f500
void NiStencilProperty::LoadBinary(NiStream& stream)
{
    NiProperty::LoadBinary(stream);
    using FnvStartup::ReadStreamValue;
    if (stream.m_uiNifFileVersion >= 0x14010002)
    {
        ReadStreamValue(stream, mode);
        ReadStreamValue(stream, reference);
        ReadStreamValue(stream, mask);
        return;
    }

    // Legacy NIF: one enabled byte, then seven individual 32-bit values.
    // The PC clears just the destination bits before each unmasked shift.
    unsigned char enabled;
    unsigned field;
    ReadStreamValue(stream, enabled);
    SetEnabled(enabled != 0);
    ReadStreamValue(stream, field);
    mode = (mode & 0x0fff) | (field << 12);
    ReadStreamValue(stream, reference);
    ReadStreamValue(stream, mask);
    ReadStreamValue(stream, field);
    mode = (mode & 0xfff1) | (field << 1);
    ReadStreamValue(stream, field);
    mode = (mode & 0xff8f) | (field << 4);
    ReadStreamValue(stream, field);
    mode = (mode & 0xfc7f) | (field << 7);
    ReadStreamValue(stream, field);
    mode = (mode & 0xf3ff) | (field << 10);
}

// @fnv 0x00a6f740
void NiStencilProperty::SaveBinary(NiStream& stream)
{
    NiObjectNET::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, mode);
    FnvStartup::WriteStreamValue(stream, reference);
    FnvStartup::WriteStreamValue(stream, mask);
}
