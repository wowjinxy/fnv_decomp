// PC 0109881C. The key range and link slots are inherited.
#include "NiPoint3Interpolator.h"
#include "NiPosData.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "fnv_native_stream_bytes.h"
#include "niposkey_decls.h"
#include <cfloat>
#include <cstring>
#include <cstddef>

static_assert(sizeof(NiPoint3Interpolator) == 0x20);
static_assert(offsetof(NiPoint3Interpolator, m_kValue) == 0x0c);
static_assert(offsetof(NiPoint3Interpolator, m_spPosData) == 0x18);
static_assert(offsetof(NiPoint3Interpolator, m_uiLastKeyIndex) == 0x1c);

extern const NiPoint3 DAT_011a9424;
const NiRTTI NiPoint3Interpolator::ms_RTTI("NiPoint3Interpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiPoint3Interpolator::GetRTTI() const { return &ms_RTTI; }

// 00A49A30 / 00A495F0 / 00A49650
NiPoint3Interpolator::NiPoint3Interpolator() throw()
    : m_kValue(DAT_011a9424), m_uiLastKeyIndex(0) {}
NiPoint3Interpolator::NiPoint3Interpolator(NiPosData* data)
    : m_kValue(DAT_011a9424), m_spPosData(data), m_uiLastKeyIndex(0) {}
NiPoint3Interpolator::NiPoint3Interpolator(NiPoint3 pose) throw()
    : m_kValue(pose), m_uiLastKeyIndex(0) {}
NiPoint3Interpolator::~NiPoint3Interpolator() = default;
NiObject* __cdecl NiPoint3Interpolator_CreateObject() { return new NiPoint3Interpolator; }

bool NiPoint3Interpolator::IsPoint3ValueSupported() const { return true; }
unsigned short NiPoint3Interpolator::GetKeyChannelCount() const { return 1; }
unsigned NiPoint3Interpolator::GetColorKeyCount(unsigned short) const
{
    return m_spPosData.m_pObject ? m_spPosData->m_uiNumKeys : 0;
}
NiAnimationKey* NiPoint3Interpolator::GetChannelKeys(unsigned short) const
{
    return m_spPosData.m_pObject ? m_spPosData->m_pkKeys : nullptr;
}
unsigned char NiPoint3Interpolator::GetColorKeySize(unsigned short) const
{
    return m_spPosData.m_pObject ? m_spPosData->m_ucKeySize : 0;
}

static bool HasPoint(const NiPoint3& p)
{
    return p.x != -FLT_MAX || p.y != -FLT_MAX || p.z != -FLT_MAX;
}

// 00A49870 writes the cache before checking the sentinel on the equal-time
// branch. A new invalid value updates neither the output nor the time.
bool NiPoint3Interpolator::UpdatePoint3(float time, NiObjectNET*, NiPoint3& output)
{
    if (time == m_fLastTime)
    {
        output = m_kValue;
        return HasPoint(m_kValue);
    }
    auto* data = m_spPosData.m_pObject;
    if (data && data->m_uiNumKeys)
        m_kValue = PositionKeyInterpolator::InterpolatePosition(time, data->m_pkKeys, data->m_eType,
            data->m_uiNumKeys, m_uiLastKeyIndex, data->m_ucKeySize);
    if (!HasPoint(m_kValue))
        return false;
    output = m_kValue;
    m_fLastTime = time;
    return true;
}

void NiPoint3Interpolator::SetPoseValue(NiPoint3 pose)
{
    m_spPosData = nullptr;
    m_kValue = pose;
}

// 00A49690: equal endpoints alone cannot establish a constant spline.
void NiPoint3Interpolator::Collapse()
{
    const auto* data = m_spPosData.m_pObject;
    if (!data)
        return;
    if (!data->m_uiNumKeys)
        return SetPoseValue(DAT_011a9424);
    const auto* keys = reinterpret_cast<const char*>(data->m_pkKeys);
    NiPoint3 first;
    std::memcpy(&first, keys + 4, sizeof(first));
    if (data->m_uiNumKeys > 1)
    {
        if (data->m_eType != NiAnimationKey::LINKEY && data->m_eType != NiAnimationKey::STEPKEY)
            return;
        for (unsigned i = 1; i < data->m_uiNumKeys; ++i)
        {
            NiPoint3 next;
            std::memcpy(&next, keys + i * data->m_ucKeySize + 4, sizeof(next));
            if (first.x != next.x || first.y != next.y || first.z != next.z)
                return;
        }
    }
    SetPoseValue(first);
}

void NiPoint3Interpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spPosData.m_pObject)
        m_spPosData->GuaranteeKeysAtStartAndEnd(first, last);
}

NiInterpolator* NiPoint3Interpolator::CloneForTimeRange(float first, float last)
{
    auto* clone = static_cast<NiPoint3Interpolator*>(NiInterpolator::CloneForTimeRange(first, last));
    if (m_spPosData.m_pObject)
    {
        NiPointer<NiPosData> data;
        m_spPosData->GetSequenceData(first, last, data);
        clone->m_spPosData = data;
        clone->m_uiLastKeyIndex = 0;
    }
    return clone;
}

// 00A49B30 / 00A499A0: a normal clone shares the data and cached index.
NiObject* NiPoint3Interpolator::MakeClone(CloningProcess& process)
{
    auto* copy = new NiPoint3Interpolator;
    NiObject::CopyMemberData(copy, process);
    copy->m_kValue = m_kValue;
    copy->m_spPosData = m_spPosData;
    copy->m_uiLastKeyIndex = m_uiLastKeyIndex;
    return copy;
}

void NiPoint3Interpolator::LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::LoadBinary(stream);
    for (auto& value : m_kValue.components)
        FnvStartup::ReadStreamValue(stream, value);
    m_spPosData = static_cast<NiPosData*>(stream.DeserializeObject());
}

bool NiPoint3Interpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spPosData.m_pObject)
        m_spPosData->RegisterStreamables(stream);
    return true;
}

void NiPoint3Interpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    for (float value : m_kValue.components)
        FnvStartup::WriteStreamValue(stream, value);
    stream.SaveLinkID(m_spPosData.m_pObject);
}

bool NiPoint3Interpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiPoint3Interpolator*>(object);
    const auto& rhs = other->m_kValue;
    if (m_kValue.x != rhs.x || m_kValue.y != rhs.y || m_kValue.z != rhs.z)
        return false;
    auto* data = m_spPosData.m_pObject;
    auto* otherData = other->m_spPosData.m_pObject;
    return data ? otherData && data->IsEqual(otherData) : !otherData;
}

void NiPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, m_kValue.GetViewerString_00a59af0("m_kPoint3Value"));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spPoint3Data", m_spPosData.m_pObject));
}
