// Compact scalar spline, PC 01099B2C. Offset and half range form one transfer.
#include "NiBSplineCompFloatInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>

static_assert(sizeof(NiBSplineCompFloatInterpolator) == 0x2c);
static_assert(offsetof(NiBSplineCompFloatInterpolator, m_afCompScalars) == 0x24);
const NiRTTI NiBSplineCompFloatInterpolator::ms_RTTI("NiBSplineCompFloatInterpolator", &NiBSplineFloatInterpolator::ms_RTTI);
const NiRTTI* NiBSplineCompFloatInterpolator::GetRTTI() const { return &ms_RTTI; }

NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator() : m_afCompScalars{FLT_MAX, FLT_MAX} {}
NiObject* __cdecl NiBSplineCompFloatInterpolator_CreateObject() { return new NiBSplineCompFloatInterpolator; }

NiObject* NiBSplineCompFloatInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineCompFloatInterpolator;
    CopyFloatMembers(dest, process);
    dest->m_afCompScalars[0] = m_afCompScalars[0];
    dest->m_afCompScalars[1] = m_afCompScalars[1];
    return dest;
}

bool NiBSplineCompFloatInterpolator::UpdateFloat(float time, NiObjectNET*, float& value)
{
    if (time != m_fLastTime)
    {
        if (m_kFloatCPHandle != 0xffff)
            m_spData.m_pObject->CalculateSplineValue((time - m_fStartTime) / (m_fEndTime - m_fStartTime),
                &m_fFloatValue, 1, m_spBasisData.m_pObject, m_kFloatCPHandle, m_afCompScalars[0], m_afCompScalars[1]);
        value = m_fFloatValue;
        m_fLastTime = time;
    }
    else
        value = m_fFloatValue;
    return true;
}

void NiBSplineCompFloatInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineFloatInterpolator::LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

void NiBSplineCompFloatInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineFloatInterpolator::SaveBinary(stream);
    FnvStartup::WriteStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

bool NiBSplineCompFloatInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineFloatInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineCompFloatInterpolator*>(object);
    return m_afCompScalars[0] == other->m_afCompScalars[0] && m_afCompScalars[1] == other->m_afCompScalars[1];
}

void NiBSplineCompFloatInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineFloatInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
