#include "NiStream.h"
#include "BSXFlags.h"
#include "NiBooleanExtraData.h"
#include "NiFloatExtraData.h"
#include "NiRTTI.h"
#include "NiStringExtraData.h"
#include "fnv_native_extradata.h"
#include "fnv_native_nistream.h"
#include "fnv_native_stream_bytes.h"

namespace {
const NiRTTI kExtra("NiExtraData", &NiObject::ms_RTTI);
const NiRTTI kBool("NiBooleanExtraData", &kExtra);
const NiRTTI kFloat("NiFloatExtraData", &kExtra);
const NiRTTI kInt("NiIntegerExtraData", &kExtra);
const NiRTTI kString("NiStringExtraData", &kExtra);
const NiRTTI kFlags("BSXFlags", &kInt);

void ReadName(NiStream& stream, NiFixedString& name)
{
    if (stream.m_uiNifFileVersion < 0x14010001)
        stream.ReadFixedString(name);
    else
        stream.ReadStringTableEntry(name);
}

template <class T>
const T* SameType(const NiObject* object, const NiRTTI& rtti)
{
    return object && object->GetRTTI() == &rtti ? static_cast<const T*>(object) : nullptr;
}

template <class T, class Member>
NiObject* CloneValue(const T& object, Member T::*field)
{
    auto* clone = new T;
    clone->SetName(object.m_kName);
    clone->*field = object.*field;
    return clone;
}

}

#if defined(_M_IX86)
#include "NiTextKeyExtraData.h"
// FB4F20: 011F3F28 derives from 011F4A80, the same descriptor as the
// other native extra-data subclasses in this translation unit.
const NiRTTI NiTextKeyExtraData::ms_RTTI("NiTextKeyExtraData", &kExtra);
#endif

NiExtraData::NiExtraData() = default;
NiExtraData::NiExtraData(const NiFixedString& name) : m_kName(name) {}
NiExtraData::~NiExtraData() = default;
const NiRTTI* NiExtraData::GetRTTI() const { return &kExtra; }
void NiExtraData::SetName(const NiFixedString& name) { FnvNif::AssignFixedString(m_kName, name); }

#if defined(_M_IX86)
// 00A7B330 registers the destination before retaining the name handle.
void NiExtraData::CopyMembers_00a7b330(void* destination, CloningProcess* cloning)
{
    auto* copy = static_cast<NiExtraData*>(destination);
    NiObject::CopyMemberData(copy, *cloning);
    copy->SetName(m_kName);
}
#endif

void NiExtraData::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    // PC 0x00A7B4A0 contains a separate blob/linked-list conversion for these
    // files. Do not treat the old byte count as a modern string.
    if (stream.m_uiNifFileVersion < 0x0500000b)
        throw std::runtime_error("Legacy linked-list NIF extra data is not supported");
    ReadName(stream, m_kName);
}

void NiExtraData::LinkObject(NiStream& stream) { NiObject::LinkObject(stream); }
bool NiExtraData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream) && stream.RegisterFixedString(m_kName);
}
void NiExtraData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    stream.WriteFixedString(m_kName);
}
bool NiExtraData::IsEqual(NiObject* other) const
{
    return other && other->GetRTTI() == GetRTTI() &&
        static_cast<NiExtraData*>(other)->m_kName.m_kHandle == m_kName.m_kHandle;
}
bool NiExtraData::IsGeometryController() { return true; }
bool NiExtraData::IsCloneable() { return true; }

NiBooleanExtraData::~NiBooleanExtraData() = default;
const NiRTTI* NiBooleanExtraData::GetRTTI() const { return &kBool; }
void NiBooleanExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    unsigned char byte = 0;
    FnvStartup::ReadStreamValue(stream, byte);
    m_bValue = byte != 0;
}
void NiBooleanExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, static_cast<unsigned char>(m_bValue));
}
bool NiBooleanExtraData::IsEqual(NiObject* other) const
{
    auto* typed = SameType<NiBooleanExtraData>(other, kBool);
    return typed && typed->m_bValue == m_bValue;
}
NiObject* NiBooleanExtraData::MakeClone(CloningProcess&) { return CloneValue(*this, &NiBooleanExtraData::m_bValue); }

const NiRTTI* NiFloatExtraData::GetRTTI() const { return &kFloat; }
void NiFloatExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_fValue);
}
void NiFloatExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_fValue);
}
bool NiFloatExtraData::IsEqual(NiObject* other) const
{
    auto* typed = SameType<NiFloatExtraData>(other, kFloat);
    return typed && typed->m_fValue == m_fValue;
}
NiObject* NiFloatExtraData::MakeClone(CloningProcess&) { return CloneValue(*this, &NiFloatExtraData::m_fValue); }

const NiRTTI* NiIntegerExtraData::GetRTTI() const { return &kInt; }
void NiIntegerExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_iValue);
}
void NiIntegerExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_iValue);
}
bool NiIntegerExtraData::IsEqual(NiObject* other) const
{
    return other && other->GetRTTI() == GetRTTI() &&
        static_cast<NiIntegerExtraData*>(other)->m_iValue == m_iValue;
}
NiObject* NiIntegerExtraData::MakeClone(CloningProcess&) { return CloneValue(*this, &NiIntegerExtraData::m_iValue); }

NiStringExtraData::~NiStringExtraData() = default;
const NiRTTI* NiStringExtraData::GetRTTI() const { return &kString; }
#if defined(_M_IX86)
const NiRTTI* NiStringExtraDataRTTI() { return &kString; }
#endif
const NiFixedString& NiStringExtraData::GetString() { return m_kString; }
void NiStringExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    ReadName(stream, m_kString);
}
bool NiStringExtraData::RegisterStreamables(NiStream& stream)
{
    return NiExtraData::RegisterStreamables(stream) && stream.RegisterFixedString(m_kString);
}
void NiStringExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.WriteFixedString(m_kString);
}
bool NiStringExtraData::IsEqual(NiObject* other) const
{
    auto* typed = SameType<NiStringExtraData>(other, kString);
    return typed && typed->m_kString.m_kHandle == m_kString.m_kHandle;
}
NiObject* NiStringExtraData::MakeClone(CloningProcess&)
{
    auto* clone = new NiStringExtraData;
    clone->SetName(m_kName);
    FnvNif::AssignFixedString(clone->m_kString, m_kString);
    return clone;
}

BSXFlags::BSXFlags() { SetName(NiFixedString("BSX")); }
const NiRTTI* BSXFlags::GetRTTI() const { return &kFlags; }
NiObject* BSXFlags::MakeClone(CloningProcess&)
{
    auto* clone = new BSXFlags;
    clone->SetName(m_kName);
    clone->m_iValue = m_iValue;
    return clone;
}
unsigned BSXFlags::GetFlags(unsigned mask) const { return static_cast<unsigned>(m_iValue) & mask; }
unsigned BSXFlags::GetFlags(unsigned mask) { return static_cast<const BSXFlags&>(*this).GetFlags(mask); }
void BSXFlags::BSXFlags_SetFlags(bool mask, bool enabled)
{
    const auto bit = static_cast<unsigned>(mask);
    auto flags = static_cast<unsigned>(m_iValue);
    m_iValue = static_cast<int>(enabled ? flags | bit : flags & ~bit);
}

NiObject* NiExtraData_CreateObject() { return new NiExtraData; }
NiObject* NiBooleanExtraData_CreateObject() { return new NiBooleanExtraData; }
NiObject* NiFloatExtraData_CreateObject() { return new NiFloatExtraData; }
NiObject* NiIntegerExtraData_CreateObject() { return new NiIntegerExtraData; }
NiObject* NiStringExtraData_CreateObject() { return new NiStringExtraData; }
NiObject* BSXFlags_CreateObject() { return new BSXFlags; }

#include "fnv_native_bs_extra.inl"
#include "fnv_native_extra_arrays.inl"
#include "fnv_shader_attributes.inl"
