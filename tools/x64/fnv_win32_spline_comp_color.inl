// Compact RGBA spline, PC 01099C34. Offset and half range form one transfer.
#include "NiBSplineCompColorInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiBSplineCompColorInterpolator) == 0x3c);
static_assert(offsetof(NiBSplineCompColorInterpolator, m_afOffsetAndHalfRange) == 0x34);
const NiRTTI NiBSplineCompColorInterpolator::ms_RTTI("NiBSplineCompColorInterpolator", &NiBSplineColorInterpolator::ms_RTTI);
const NiRTTI* NiBSplineCompColorInterpolator::GetRTTI() const { return &ms_RTTI; }

NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator() : m_afOffsetAndHalfRange{FLT_MAX, FLT_MAX} {}
NiObject* __cdecl NiBSplineCompColorInterpolator_CreateObject() { return new NiBSplineCompColorInterpolator; }

NiObject* NiBSplineCompColorInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineCompColorInterpolator;
    CopyTo(dest, process);
    dest->m_afOffsetAndHalfRange[0] = m_afOffsetAndHalfRange[0];
    dest->m_afOffsetAndHalfRange[1] = m_afOffsetAndHalfRange[1];
    return dest;
}

bool NiBSplineCompColorInterpolator::UpdateColorA(float time, NiObjectNET*, NiColorA& value)
{
    if (time == m_fLastTime)
    {
        value = m_kColorAValue;
        return true;
    }
    if (m_kColorACPHandle != 0xffff)
    {
        float rgba[4];
        m_spData.m_pObject->CalculateSplineValue((time - m_fStartTime) / (m_fEndTime - m_fStartTime),
            rgba, 4, m_spBasisData.m_pObject, m_kColorACPHandle, m_afOffsetAndHalfRange[0], m_afOffsetAndHalfRange[1]);
        m_kColorAValue = NiColorA(rgba[0], rgba[1], rgba[2], rgba[3]);
    }
    value = m_kColorAValue;
    m_fLastTime = time;
    return true;
}

void NiBSplineCompColorInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineColorInterpolator::LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, m_afOffsetAndHalfRange, sizeof(m_afOffsetAndHalfRange), sizeof(float));
}

void NiBSplineCompColorInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineColorInterpolator::SaveBinary(stream);
    FnvStartup::WriteStreamBytes(stream, m_afOffsetAndHalfRange, sizeof(m_afOffsetAndHalfRange), sizeof(float));
}

bool NiBSplineCompColorInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineColorInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineCompColorInterpolator*>(object);
    return m_afOffsetAndHalfRange[0] == other->m_afOffsetAndHalfRange[0] && m_afOffsetAndHalfRange[1] == other->m_afOffsetAndHalfRange[1];
}

void NiBSplineCompColorInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineColorInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
