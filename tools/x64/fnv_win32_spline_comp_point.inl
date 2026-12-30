// Compact position spline, PC 01099A24. Offset and half range form one transfer.
#include "NiBSplineCompPoint3Interpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>

static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 0x34);
static_assert(offsetof(NiBSplineCompPoint3Interpolator, m_afCompScalars) == 0x2c);
const NiRTTI NiBSplineCompPoint3Interpolator::ms_RTTI("NiBSplineCompPoint3Interpolator", &NiBSplinePoint3Interpolator::ms_RTTI);
const NiRTTI* NiBSplineCompPoint3Interpolator::GetRTTI() const { return &ms_RTTI; }

NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator() : m_afCompScalars{FLT_MAX, FLT_MAX} {}
NiObject* __cdecl NiBSplineCompPoint3Interpolator_CreateObject() { return new NiBSplineCompPoint3Interpolator; }

NiObject* NiBSplineCompPoint3Interpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineCompPoint3Interpolator;
    CopyPointMembers(dest, process);
    dest->m_afCompScalars[0] = m_afCompScalars[0];
    dest->m_afCompScalars[1] = m_afCompScalars[1];
    return dest;
}

bool NiBSplineCompPoint3Interpolator::UpdatePoint3(float time, NiObjectNET*, NiPoint3& value)
{
    if (time == m_fLastTime)
    {
        value = m_kPoint3Value;
        return true;
    }
    if (m_kPoint3CPHandle != 0xffff)
    {
        NiPoint3 sample;
        m_spData.m_pObject->CalculateSplineValue((time - m_fStartTime) / (m_fEndTime - m_fStartTime),
            sample.components, 3, m_spBasisData.m_pObject, m_kPoint3CPHandle, m_afCompScalars[0], m_afCompScalars[1]);
        m_kPoint3Value = sample;
    }
    value = m_kPoint3Value;
    m_fLastTime = time;
    return true;
}

void NiBSplineCompPoint3Interpolator::LoadBinary(NiStream& stream)
{
    NiBSplinePoint3Interpolator::LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

void NiBSplineCompPoint3Interpolator::SaveBinary(NiStream& stream)
{
    NiBSplinePoint3Interpolator::SaveBinary(stream);
    FnvStartup::WriteStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

bool NiBSplineCompPoint3Interpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplinePoint3Interpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineCompPoint3Interpolator*>(object);
    return m_afCompScalars[0] == other->m_afCompScalars[0] && m_afCompScalars[1] == other->m_afCompScalars[1];
}

void NiBSplineCompPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplinePoint3Interpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
