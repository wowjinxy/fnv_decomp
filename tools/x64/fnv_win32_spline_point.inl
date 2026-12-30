// 010996DC: XYZ position, not RGB. A50680 copies exactly XYZ and the handle.
#include "NiBSplinePoint3Interpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiBSplinePoint3Interpolator) == 0x2c);
static_assert(offsetof(NiBSplinePoint3Interpolator, m_kPoint3Value) == 0x1c &&
              offsetof(NiBSplinePoint3Interpolator, m_kPoint3CPHandle) == 0x28);

const NiRTTI NiBSplinePoint3Interpolator::ms_RTTI("NiBSplinePoint3Interpolator", &NiBSplineInterpolator::ms_RTTI);
const NiRTTI* NiBSplinePoint3Interpolator::GetRTTI() const { return &ms_RTTI; }
NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator(NiBSplineData* data, unsigned handle, NiBSplineBasisData* basis)
    : NiBSplineInterpolator(data, basis), m_kPoint3CPHandle(handle) {}
NiObject* __cdecl NiBSplinePoint3Interpolator_CreateObject() { return new NiBSplinePoint3Interpolator; }

void NiBSplinePoint3Interpolator::CopyPointMembers(NiBSplinePoint3Interpolator* dest, CloningProcess& process)
{
    NiBSplineInterpolator_CopyMembers(dest, process);
    if (dest != this)
        std::memcpy(&dest->m_kPoint3Value, &m_kPoint3Value, sizeof(m_kPoint3Value));
    dest->m_kPoint3CPHandle = m_kPoint3CPHandle;
}

NiObject* NiBSplinePoint3Interpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplinePoint3Interpolator;
    CopyPointMembers(dest, process);
    return dest;
}

bool NiBSplinePoint3Interpolator::UpdatePoint3(float time, NiObjectNET*, NiPoint3& value)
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
            sample.components, 3, m_spBasisData.m_pObject, m_kPoint3CPHandle);
        m_kPoint3Value = sample;
    }
    value = m_kPoint3Value;
    m_fLastTime = time;
    return true;
}

// A59BE0/A69780 transfer the coordinates separately, then A50910/A50880 the handle.
void NiBSplinePoint3Interpolator::LoadBinary(NiStream& stream)
{
    NiBSplineInterpolator::LoadBinary(stream);
    for (auto& v : m_kPoint3Value.components)
        FnvStartup::ReadStreamValue(stream, v);
    FnvStartup::ReadStreamValue(stream, m_kPoint3CPHandle);
}

void NiBSplinePoint3Interpolator::SaveBinary(NiStream& stream)
{
    NiBSplineInterpolator::SaveBinary(stream);
    for (float v : m_kPoint3Value.components)
        FnvStartup::WriteStreamValue(stream, v);
    FnvStartup::WriteStreamValue(stream, m_kPoint3CPHandle);
}

bool NiBSplinePoint3Interpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplinePoint3Interpolator*>(object);
    const auto& rhs = other->m_kPoint3Value;
    return m_kPoint3Value.x == rhs.x && m_kPoint3Value.y == rhs.y && m_kPoint3Value.z == rhs.z &&
           m_kPoint3CPHandle == other->m_kPoint3CPHandle;
}

void NiBSplinePoint3Interpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d510("m_kPoint3CPHandle", m_kPoint3CPHandle));
}
