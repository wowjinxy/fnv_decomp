// PC 0109A58C / 011F4074. RGBA occupies four floats; the validity
// byte participates in cloning but not the NIF payload or equality.
#include "NiBlendColorInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include <cfloat>
#include <cstddef>

static_assert(sizeof(NiBlendColorInterpolator) == 0x44 &&
              offsetof(NiBlendColorInterpolator, m_kColorValue) == 0x30 &&
              offsetof(NiBlendColorInterpolator, m_bValidValue) == 0x40);

extern const NiColorA DAT_011a9430(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);
const NiRTTI NiBlendColorInterpolator::ms_RTTI("NiBlendColorInterpolator", &NiBlendInterpolator::ms_RTTI);
const NiRTTI* NiBlendColorInterpolator::GetRTTI() const { return &ms_RTTI; }
bool NiBlendColorInterpolator::IsColorAValueSupported() const { return true; }

NiBlendColorInterpolator::NiBlendColorInterpolator() : m_kColorValue(DAT_011a9430), m_bValidValue(false) {}
NiBlendColorInterpolator::NiBlendColorInterpolator(bool managed, float threshold, unsigned char count)
    : NiBlendInterpolator(managed, threshold, count), m_kColorValue(DAT_011a9430), m_bValidValue(false) {}

NiObject* __cdecl CreateBlendColorInterpolator() { return new NiBlendColorInterpolator; }

NiObject* NiBlendColorInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBlendColorInterpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->m_kColorValue = m_kColorValue;
    dest->m_bValidValue = m_bValidValue;
    return dest;
}

bool NiBlendColorInterpolator::IsEqual(NiObject* other) const
{
    return NiBlendInterpolator::IsEqual(other) &&
           m_kColorValue == static_cast<NiBlendColorInterpolator*>(other)->m_kColorValue;
}

void NiBlendColorInterpolator::LoadBinary(NiStream& stream)
{
    NiBlendInterpolator::LoadBinary(stream);
    m_kColorValue.LoadBinary(stream);
    if (m_kColorValue != DAT_011a9430)
        m_bValidValue = true;
}

void NiBlendColorInterpolator::SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::SaveBinary(stream);
    m_kColorValue.SaveBinary(stream);
}

void NiBlendColorInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, m_kColorValue.GetViewerString("m_kColorValue"));
}
