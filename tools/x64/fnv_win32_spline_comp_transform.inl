// PC 0109991C. The three offset/half-range pairs are a single 24-byte transfer.
#include "NiBSplineCompTransformInterpolator.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiBSplineCompTransformInterpolator) == 0x60);
static_assert(offsetof(NiBSplineCompTransformInterpolator, m_afCompScalars) == 0x48);
const NiRTTI NiBSplineCompTransformInterpolator::ms_RTTI("NiBSplineCompTransformInterpolator",
                                                        &NiBSplineTransformInterpolator::ms_RTTI);
const NiRTTI* NiBSplineCompTransformInterpolator::GetRTTI() const { return &ms_RTTI; }
NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator()
    : m_afCompScalars{FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX} {}
NiObject* __cdecl NiBSplineCompTransformInterpolator_CreateObject() { return new NiBSplineCompTransformInterpolator; }

NiObject* NiBSplineCompTransformInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBSplineCompTransformInterpolator;
    CopyTransformMembers(dest, process);
    std::memcpy(dest->m_afCompScalars, m_afCompScalars, sizeof(m_afCompScalars));
    return dest;
}

bool NiBSplineCompTransformInterpolator::UpdateTransform(float time, NiObjectNET*, NiQuatTransform& out)
{
    return SampleTransform(time, out, m_afCompScalars);
}

void NiBSplineCompTransformInterpolator::LoadBinary(NiStream& stream)
{
    NiBSplineTransformInterpolator::LoadBinary(stream);
    FnvStartup::ReadStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

void NiBSplineCompTransformInterpolator::SaveBinary(NiStream& stream)
{
    NiBSplineTransformInterpolator::SaveBinary(stream);
    FnvStartup::WriteStreamBytes(stream, m_afCompScalars, sizeof(m_afCompScalars), sizeof(float));
}

bool NiBSplineCompTransformInterpolator::IsEqual(NiObject* object) const
{
    if (!NiBSplineTransformInterpolator::IsEqual(object))
        return false;
    auto* other = static_cast<NiBSplineCompTransformInterpolator*>(object);
    for (unsigned i = 0; i < 6; ++i)
        if (m_afCompScalars[i] != other->m_afCompScalars[i])
            return false;
    return true;
}

void NiBSplineCompTransformInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBSplineTransformInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}
