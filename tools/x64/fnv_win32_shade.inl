// 0109E274. Slots 19-22 already live in fnv_native_objectnet_stream.inl.
#include <new>
#include <cstddef>
static_assert(sizeof(NiShadeProperty) == 0x20);
static_assert(offsetof(NiShadeProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiShadeProperty, iShaderPropertyType) == 0x1c);

NiShadeProperty::NiShadeProperty() : m_uFlags(1), iShaderPropertyType(-1)
{
}

NiShadeProperty::~NiShadeProperty() = default;
int NiShadeProperty::GetShaderType() { return iShaderPropertyType; }

static NiShadeProperty* NewShadeProperty()
{
    void* memory = NiMemObject::operator new(sizeof(NiShadeProperty));
    return memory ? ::new (memory) NiShadeProperty : nullptr;
}

// @fnv 0x00a814e0
NiObject* NiShadeProperty::CreateObject()
{
    return NewShadeProperty();
}

// @fnv 0x00a81480
NiObject* NiShadeProperty::MakeClone(CloningProcess& cloning)
{
    auto* copy = NewShadeProperty();
    NiObjectNET::CopyMemberData(copy, cloning);
    copy->m_uFlags = m_uFlags;
    return copy;
}

// @fnv 0x00a9a5b0
bool NiShadeProperty::IsEqual(NiObject* other) const
{
    if (!NiObjectNET::IsEqual(other))
        return false;
    return ((m_uFlags ^ static_cast<NiShadeProperty*>(other)->m_uFlags) & 1) == 0;
}
