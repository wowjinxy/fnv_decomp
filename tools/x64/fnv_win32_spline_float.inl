// Plain scalar spline, PC 010997F4.
#include "NiBSplineFloatInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>

static_assert(sizeof(NiBSplineFloatInterpolator) == 0x24);
static_assert(offsetof(NiBSplineFloatInterpolator, m_fFloatValue) == 0x1c &&
              offsetof(NiBSplineFloatInterpolator, m_kFloatCPHandle) == 0x20);

const NiRTTI NiBSplineFloatInterpolator::ms_RTTI("NiBSplineFloatInterpolator", &NiBSplineInterpolator::ms_RTTI);
const NiRTTI* NiBSplineFloatInterpolator::GetRTTI() const { return &ms_RTTI; }

// A509F0 and A50AD0 leave the cached float untouched.
NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(NiBSplineData* data, unsigned handle, NiBSplineBasisData* basis)
    : NiBSplineInterpolator(data, basis), m_kFloatCPHandle(handle) {}
NiObject* __cdecl NiBSplineFloatInterpolator_CreateObject() { return new NiBSplineFloatInterpolator; }

void NiBSplineFloatInterpolator::CopyFloatMembers(NiBSplineFloatInterpolator* dest, CloningProcess& process)
{
    NiBSplineInterpolator_CopyMembers(dest, process);
    dest->m_fFloatValue = m_fFloatValue;
    dest->m_kFloatCPHandle = m_kFloatCPHandle;
}

NiObject* NiBSplineFloatInterpolator::MakeClone(CloningProcess& process)
{
    auto* copy = new NiBSplineFloatInterpolator;
    CopyFloatMembers(copy, process);
    return copy;
}

bool NiBSplineFloatInterpolator::UpdateFloat(float time, NiObjectNET*, float& value)
{
    if (time != m_fLastTime)
    {
        if (m_kFloatCPHandle != 0xffff)
            m_spData.m_pObject->CalculateSplineValue((time - m_fStartTime) / (m_fEndTime - m_fStartTime),
                &m_fFloatValue, 1, m_spBasisData.m_pObject, m_kFloatCPHandle);
        value = m_fFloatValue;
        m_fLastTime = time;
    }
    else
        value = m_fFloatValue;
    return true;
}

void NiBSplineFloatInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_fFloatValue);
    FnvStartup::ReadStreamValue(stream, m_kFloatCPHandle);
}

void NiBSplineFloatInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_fFloatValue);
    FnvStartup::WriteStreamValue(stream, m_kFloatCPHandle);
}

bool NiBSplineFloatInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineFloatInterpolator*>(object);
    return m_fFloatValue == other->m_fFloatValue && m_kFloatCPHandle == other->m_kFloatCPHandle;
}

void NiBSplineFloatInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fFloatValue", m_fFloatValue));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kFloatCPHandle", m_kFloatCPHandle));
}
