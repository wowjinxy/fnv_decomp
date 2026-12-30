// PC 0109A0B4. Value 2 is an invalid pose, not a C++ true.
#include <cstddef>
#include "NiRTTI.h"
#include "NiViewerStrings.h"

static_assert(sizeof(NiBoolInterpolator) == 0x18);
static_assert(offsetof(NiBoolInterpolator, m_bBoolValue) == 0xc);
static_assert(offsetof(NiBoolInterpolator, m_spBoolData) == 0x10);
static_assert(offsetof(NiBoolInterpolator, m_uiLastIdx) == 0x14);

const NiRTTI NiBoolInterpolator::ms_RTTI("NiBoolInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiBoolInterpolator::GetRTTI() const { return &ms_RTTI; }
NiObject* __cdecl NiBoolInterpolator_CreateObject() { return new NiBoolInterpolator; }

NiBoolInterpolator::NiBoolInterpolator() throw() : m_bBoolValue(2), m_uiLastIdx(0) {}
NiBoolInterpolator::NiBoolInterpolator(void* data) throw() : m_bBoolValue(2), m_uiLastIdx(0)
{
    m_spBoolData = static_cast<NiBoolData*>(data);
}
NiBoolInterpolator::~NiBoolInterpolator() throw() = default;
bool NiBoolInterpolator::IsBoolValueSupported() const { return true; }
NiBoolInterpolator* NiBoolInterpolator::IsNiBoolInterpolator() const
{
    return const_cast<NiBoolInterpolator*>(this);
}
unsigned short NiBoolInterpolator::GetKeyChannelCount() const { return 1; }
unsigned char NiBoolInterpolator::GetColorKeySize(unsigned short) const
{
    return m_spBoolData.m_pObject ? m_spBoolData.m_pObject->m_ucKeySize : 0;
}

// A53600 reads a single byte, then resolves the data in this same pass.
void NiBoolInterpolator::LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::LoadBinary(stream);
    auto* in = stream.m_pkIstr;
    unsigned width = sizeof(m_bBoolValue);
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &m_bBoolValue, width, &width, 1);
    m_spBoolData = static_cast<NiBoolData*>(stream.DeserializeObject());
}

bool NiBoolInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spBoolData.m_pObject)
        m_spBoolData.m_pObject->RegisterStreamables(stream);
    return true;
}

void NiBoolInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = sizeof(m_bBoolValue);
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &m_bBoolValue, width, &width, 1);
    stream.SaveLinkID(m_spBoolData.m_pObject);
}

void NiBoolInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("m_bBoolValue", m_bBoolValue));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spBoolData", m_spBoolData.m_pObject));
}
