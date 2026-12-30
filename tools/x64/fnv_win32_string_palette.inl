// PC 0109832C. Clone, link, registration and viewer methods are inherited.
#include <cstring>
#include "NiRTTI.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"

class NiStringPalette : public NiObject
{
public:
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    ~NiStringPalette() override;
    void LoadBinary(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool IsEqual(NiObject* other) const override;

    unsigned char* m_data = nullptr;
    unsigned m_capacity = 0;
    unsigned m_used = 0;
};

static_assert(sizeof(NiStringPalette) == 0x14);
static_assert(offsetof(NiStringPalette, m_data) == 8);
static_assert(offsetof(NiStringPalette, m_capacity) == 0xc);
static_assert(offsetof(NiStringPalette, m_used) == 0x10);

// 00FB4F40 creates 011F3F30 under 011F4418.
const NiRTTI NiStringPalette::ms_RTTI("NiStringPalette", &NiObject::ms_RTTI);

// 00A47150
NiObject* __cdecl NiStringPalette_CreateObject()
{
    return new NiStringPalette;
}

// 00A47190
NiStringPalette::~NiStringPalette()
{
    _NiFree_00aa10f0(m_data);
}

// 00A472B0
void NiStringPalette::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_capacity);
    if (m_capacity)
    {
        m_data = static_cast<unsigned char*>(_NiMalloc_00aa1070(m_capacity));
        FnvStartup::ReadStreamBytes(stream, m_data, m_capacity, 1);
    }
    FnvStartup::ReadStreamValue(stream, m_used);
}

// 00A47210 serializes only the used bytes; it reads +10 again for the trailer.
void NiStringPalette::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    unsigned length = m_used;
    FnvStartup::WriteStreamValue(stream, length);
    if (length)
        FnvStartup::WriteStreamBytes(stream, m_data, length, 1);
    FnvStartup::WriteStreamValue(stream, m_used);
}

// 00A470C0 compares *all* allocated bytes, including embedded nulls.
bool NiStringPalette::IsEqual(NiObject* other) const
{
    if (!NiObject::IsEqual(other))
        return false;
    const auto* rhs = static_cast<NiStringPalette*>(other);
    return m_capacity == rhs->m_capacity && m_used == rhs->m_used &&
           (!m_capacity || std::memcmp(m_data, rhs->m_data, m_capacity) == 0);
}
