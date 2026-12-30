// PC table 01099D3C. The extra word at +30 isn't initialized, copied or streamed.
#include "NiBSplineColorInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"

static_assert(sizeof(NiBSplineColorInterpolator) == 0x34);
const NiRTTI NiBSplineColorInterpolator::ms_RTTI("NiBSplineColorInterpolator", &NiBSplineInterpolator::ms_RTTI);
const NiRTTI* NiBSplineColorInterpolator::GetRTTI() const { return &ms_RTTI; }
NiBSplineColorInterpolator::NiBSplineColorInterpolator(NiBSplineData* data, unsigned handle, NiBSplineBasisData* basis)
    : NiBSplineInterpolator(data, basis), m_kColorAValue(0.f, 0.f, 0.f, 0.f), m_kColorACPHandle(handle) {}
NiObject* __cdecl NiBSplineColorInterpolator_CreateObject() { return new NiBSplineColorInterpolator; }

NiObject* NiBSplineColorInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineColorInterpolator;
    CopyTo(dest, process);
    return dest;
}

bool NiBSplineColorInterpolator::UpdateColorA(float time, NiObjectNET*, NiColorA& value)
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
            rgba, 4, m_spBasisData.m_pObject, m_kColorACPHandle);
        m_kColorAValue = NiColorA(rgba[0], rgba[1], rgba[2], rgba[3]);
    }
    value = m_kColorAValue;
    m_fLastTime = time;
    return true;
}

void NiBSplineColorInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::LoadBinary(stream);
    m_kColorAValue.LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_kColorACPHandle);
}
void NiBSplineColorInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::SaveBinary(stream);
    m_kColorAValue.SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_kColorACPHandle);
}
bool NiBSplineColorInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineColorInterpolator*>(object);
    return !(m_kColorAValue != other->m_kColorAValue) && m_kColorACPHandle == other->m_kColorACPHandle;
}
void NiBSplineColorInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kColorACPHandle", m_kColorACPHandle));
}
