// PC 01096E14. LinkObject and the key time range inherit their base slots.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "NiColorInterpolator.h"
#include "NiColorData.h"
#include "NiRTTI.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include "fnv_win32_color_keys.h"
#include <cfloat>
#include <cstddef>
#include <cstring>

static_assert(sizeof(NiColorInterpolator) == 0x24);
static_assert(offsetof(NiColorInterpolator, m_kColorValue) == 0xc);
static_assert(offsetof(NiColorInterpolator, m_spColorData) == 0x1c);
static_assert(offsetof(NiColorInterpolator, m_uiLastIdx) == 0x20);

extern const NiColorA DAT_011a9430;
const NiRTTI NiColorInterpolator::ms_RTTI("NiColorInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiColorInterpolator::GetRTTI() const { return &ms_RTTI; }

NiColorInterpolator::NiColorInterpolator(NiColorData* data) throw()
    : m_kColorValue(DAT_011a9430), m_spColorData(data), m_uiLastIdx(0) {}
NiColorInterpolator::NiColorInterpolator(NiColorA pose)
    : m_kColorValue(pose), m_uiLastIdx(0) {}
NiColorInterpolator::~NiColorInterpolator() = default;

NiObject* __cdecl NiColorInterpolator_CreateObject() { return new NiColorInterpolator; }

bool NiColorInterpolator::IsColorAValueSupported() const { return true; }
unsigned short NiColorInterpolator::GetKeyChannelCount() const { return 1; }
NiAnimationKey* NiColorInterpolator::GetChannelKeys(unsigned short) const
{
    auto* data = m_spColorData.m_pObject;
    return data ? reinterpret_cast<NiAnimationKey*>(data->m_pkKeys) : nullptr;
}

void NiColorInterpolator::SetColorValue(NiColorA pose)
{
    m_spColorData = nullptr;
    m_kColorValue = pose;
}

// 00A3BFB0 writes the cache on an equal time even for the invalid sentinel.
bool NiColorInterpolator::UpdateColorA(float time, NiObjectNET*, NiColorA& output)
{
    if (time == m_fLastTime)
    {
        output = m_kColorValue;
        return m_kColorValue != DAT_011a9430;
    }
    const auto* data = m_spColorData.m_pObject;
    if (data && data->m_uiNumKeys)
        m_kColorValue = NiColorKey_GenInterp(time, reinterpret_cast<const char*>(data->m_pkKeys),
            data->m_eType, data->m_uiNumKeys, &m_uiLastIdx, data->m_ucKeySize);
    if (m_kColorValue == DAT_011a9430)
        return false;
    output = m_kColorValue;
    m_fLastTime = time;
    return true;
}

void NiColorInterpolator::Collapse()
{
    const auto* data = m_spColorData.m_pObject;
    if (!data)
        return;
    if (!data->m_uiNumKeys)
        return SetColorValue(DAT_011a9430);
    const char* keys = reinterpret_cast<const char*>(data->m_pkKeys);
    NiColorA first;
    std::memcpy(&first, keys + 4, sizeof(first));
    if (data->m_uiNumKeys > 1)
    {
        if (data->m_eType != NiAnimationKey::LINKEY && data->m_eType != NiAnimationKey::STEPKEY)
            return;
        for (unsigned i = 1; i < data->m_uiNumKeys; ++i)
        {
            NiColorA value;
            std::memcpy(&value, keys + i * data->m_ucKeySize + 4, sizeof(value));
            if (value != first)
                return;
        }
    }
    SetColorValue(first);
}

void NiColorInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spColorData.m_pObject)
        m_spColorData->GuaranteeKeysAtStartAndEnd(first, last);
}

NiInterpolator* NiColorInterpolator::CloneForTimeRange(float first, float last)
{
    auto* clone = static_cast<NiColorInterpolator*>(NiInterpolator::CloneForTimeRange(first, last));
    if (m_spColorData.m_pObject)
    {
        NiPointer<NiColorData> data;
        m_spColorData->GetSequenceData(first, last, data);
        clone->m_spColorData = data;
        clone->m_uiLastIdx = 0;
    }
    return clone;
}

NiObject* NiColorInterpolator::MakeClone(CloningProcess& process)
{
    auto* copy = new NiColorInterpolator;
    NiObject::CopyMemberData(copy, process);
    copy->m_kColorValue = m_kColorValue;
    copy->m_spColorData = m_spColorData;
    copy->m_uiLastIdx = m_uiLastIdx;
    return copy;
}

void NiColorInterpolator::LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::LoadBinary(stream);
    m_kColorValue.LoadBinary(stream);
    m_spColorData = static_cast<NiColorData*>(stream.DeserializeObject());
}

bool NiColorInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spColorData.m_pObject)
        m_spColorData->RegisterStreamables(stream);
    return true;
}

void NiColorInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    m_kColorValue.SaveBinary(stream);
    stream.SaveLinkID(m_spColorData.m_pObject);
}

bool NiColorInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiColorInterpolator*>(object);
    if (m_kColorValue != other->m_kColorValue)
        return false;
    auto* data = m_spColorData.m_pObject;
    auto* rhs = other->m_spColorData.m_pObject;
    return data ? rhs && data->IsEqual(rhs) : !rhs;
}

void NiColorInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, m_kColorValue.GetViewerString("m_kColorValue"));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spColorData", m_spColorData.m_pObject));
}
