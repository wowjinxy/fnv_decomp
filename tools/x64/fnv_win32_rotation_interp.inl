// 010986F4, 62 slots. LinkObject is inherited; the time range is not.
#include "NiRotData.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include "nirotkey_decls.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiQuaternionInterpolator) == 0x24);
static_assert(offsetof(NiQuaternionInterpolator, m_kQuaternionValue) == 0xc);
static_assert(offsetof(NiQuaternionInterpolator, m_spQuaternionData) == 0x1c);
static_assert(offsetof(NiQuaternionInterpolator, m_uiLastIdx) == 0x20);

// 00FB4FE0 / 00A48AB0
const NiRTTI NiQuaternionInterpolator::ms_RTTI("NiQuaternionInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiQuaternionInterpolator::GetRTTI() const { return &ms_RTTI; }

// 00A48D70, 00A48DD0
NiQuaternionInterpolator::NiQuaternionInterpolator() : m_kQuaternionValue(DAT_011f4208), m_uiLastIdx(0) {}
NiQuaternionInterpolator::~NiQuaternionInterpolator() = default;
NiObject* __cdecl CreateNiQuaternionInterpolator() { return new NiQuaternionInterpolator; }

bool NiQuaternionInterpolator::IsQuaternionValueSupported() const { return true; }
unsigned short NiQuaternionInterpolator::GetKeyChannelCount() const { return 1; }
unsigned NiQuaternionInterpolator::GetColorKeyCount(unsigned short) const
{
    const auto* data = m_spQuaternionData.m_pObject;
    return data ? data->m_uiNumKeys : 0;
}
unsigned NiQuaternionInterpolator::ChannelType(unsigned short) const
{
    const auto* data = m_spQuaternionData.m_pObject;
    return data ? unsigned(data->m_eType) : 0;
}
unsigned NiQuaternionInterpolator::ChannelContent(unsigned short) const { return NiAnimationKey::ROTKEY; }
NiAnimationKey* NiQuaternionInterpolator::GetChannelKeys(unsigned short) const
{
    const auto* data = m_spQuaternionData.m_pObject;
    return data ? reinterpret_cast<NiAnimationKey*>(data->m_pkKeys) : nullptr;
}
unsigned char NiQuaternionInterpolator::GetColorKeySize(unsigned short) const
{
    const auto* data = m_spQuaternionData.m_pObject;
    return data ? data->m_ucKeySize : 0;
}
bool NiQuaternionInterpolator::ChannelPosed(unsigned short channel) const
{
    return IsQuaternionPose(const_cast<NiQuaternionInterpolator*>(this), nullptr, channel);
}

// 00A48C80 writes the output on a cache hit even for an invalid pose.
// A new invalid sample leaves the caller's value and last time alone.
bool NiQuaternionInterpolator::UpdateQuaternion(float time, NiObjectNET*, NiQuaternion& output)
{
    if (time == m_fLastTime)
    {
        output = m_kQuaternionValue;
        return !FnvScene::EqualFour(m_kQuaternionValue, DAT_011f4208);
    }
    const auto* data = m_spQuaternionData.m_pObject;
    if (data && data->m_uiNumKeys)
        m_kQuaternionValue = TimedRotationKey::InterpolatePosition(time, data->m_pkKeys, data->m_eType,
            data->m_uiNumKeys, m_uiLastIdx, data->m_ucKeySize);
    if (FnvScene::EqualFour(m_kQuaternionValue, DAT_011f4208))
        return false;
    output = m_kQuaternionValue;
    m_fLastTime = time;
    return true;
}

// 00A48820 compares all components exactly (including sign) for linear
// and step tracks. A single Euler record is itself a set of three tracks.
void NiQuaternionInterpolator::Collapse()
{
    const auto* data = m_spQuaternionData.m_pObject;
    if (!data)
        return;
    if (!data->m_uiNumKeys)
    {
        m_spQuaternionData = nullptr;
        m_kQuaternionValue = DAT_011f4208;
        return;
    }
    if (data->m_eType == NiAnimationKey::EULERKEY ||
        (data->m_uiNumKeys > 1 && data->m_eType != NiAnimationKey::LINKEY && data->m_eType != NiAnimationKey::STEPKEY))
        return;
    auto value = [&](unsigned i) {
        float q[4];
        std::memcpy(q, reinterpret_cast<const char*>(data->m_pkKeys) + i * data->m_ucKeySize + 4, sizeof(q));
        return NiQuaternion(q[0], q[1], q[2], q[3]);
    };
    const auto first = value(0);
    for (unsigned i = 1; i < data->m_uiNumKeys; ++i)
        if (!FnvScene::EqualFour(first, value(i)))
            return;
    m_spQuaternionData = nullptr;
    m_kQuaternionValue = first;
}

// 00A48AC0 expects three populated scalar tracks in the Euler case.
void NiQuaternionInterpolator::GetInterpolatorTimeRange(float& begin, float& end) const
{
    auto* data = m_spQuaternionData.m_pObject;
    if (!data || !data->m_uiNumKeys)
    {
        begin = end = 0.f;
        return;
    }
    auto time = [](const void* keys, unsigned i, unsigned char stride) {
        float t;
        std::memcpy(&t, static_cast<const char*>(keys) + i * stride, sizeof(t));
        return t;
    };
    if (data->m_eType != NiAnimationKey::EULERKEY)
    {
        begin = time(data->m_pkKeys, 0, data->m_ucKeySize);
        end = time(data->m_pkKeys, data->m_uiNumKeys - 1, data->m_ucKeySize);
        return;
    }
    auto* key = reinterpret_cast<const FnvKeys::EulerKey*>(data->m_pkKeys);
    float lo = FLT_MAX, hi = -FLT_MAX;
    for (unsigned i = 0; i < 3; ++i)
    {
        float a = time(key->keys[i], 0, key->strides[i]);
        float b = time(key->keys[i], key->counts[i] - 1, key->strides[i]);
        if (a < lo)
            lo = a;
        if (b > hi)
            hi = b;
    }
    begin = lo;
    end = hi;
}

void NiQuaternionInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spQuaternionData.m_pObject)
        m_spQuaternionData->GuaranteeKeysAtStartAndEnd(first, last);
}

// 00A48BC0 resets the index only for an extracted range. 00A48E20 /
// 00A3C0A0 share the data and copy the index for a regular clone.
NiInterpolator* NiQuaternionInterpolator::CloneForTimeRange(float first, float last)
{
    auto* clone = static_cast<NiQuaternionInterpolator*>(NiInterpolator::CloneForTimeRange(first, last));
    if (m_spQuaternionData.m_pObject)
    {
        NiPointer<NiRotData> extracted;
        m_spQuaternionData->GetSequenceData(first, last, extracted);
        clone->m_spQuaternionData = extracted;
        clone->m_uiLastIdx = 0;
    }
    return clone;
}

NiObject* NiQuaternionInterpolator::MakeClone(CloningProcess& process)
{
    auto* clone = new NiQuaternionInterpolator;
    NiObject::CopyMemberData(clone, process);
    clone->m_kQuaternionValue = m_kQuaternionValue;
    clone->m_spQuaternionData = m_spQuaternionData;
    clone->m_uiLastIdx = m_uiLastIdx;
    return clone;
}

// 00A48990: load WXYZ and resolve the link immediately.
void NiQuaternionInterpolator::LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::LoadBinary(stream);
    auto& q = m_kQuaternionValue;
    FnvStartup::ReadStreamValue(stream, q.m_fW);
    FnvStartup::ReadStreamValue(stream, q.m_fX);
    FnvStartup::ReadStreamValue(stream, q.m_fY);
    FnvStartup::ReadStreamValue(stream, q.m_fZ);
    m_spQuaternionData = static_cast<NiRotData*>(stream.DeserializeObject());
}

bool NiQuaternionInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spQuaternionData.m_pObject)
        m_spQuaternionData->RegisterStreamables(stream);
    return true;
}

void NiQuaternionInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    m_kQuaternionValue.SaveBinary(&stream);
    stream.SaveLinkID(m_spQuaternionData.m_pObject);
}

bool NiQuaternionInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiQuaternionInterpolator*>(object);
    if (!FnvScene::EqualFour(m_kQuaternionValue, other->m_kQuaternionValue))
        return false;
    auto* data = m_spQuaternionData.m_pObject;
    auto* otherData = other->m_spQuaternionData.m_pObject;
    return data ? otherData && data->IsEqual(otherData) : !otherData;
}

void NiQuaternionInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    char prefix[] = "m_kQuaternionValue";
    AppendViewerString(*strings, m_kQuaternionValue.GetViewerString(prefix));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spQuaternionData", m_spQuaternionData.m_pObject));
}
