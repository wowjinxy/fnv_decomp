// PC 01096F34: float track, not a fade node. Only m_fFloatValue is saved
// directly; key data is a separate stream object.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_win32_float_key.h"
#include <cfloat>
#include <cstddef>

static_assert(sizeof(NiFloatInterpolator) == 0x18);
static_assert(offsetof(NiFloatInterpolator, m_fFloatValue) == 0xc);
static_assert(offsetof(NiFloatInterpolator, m_spFloatData) == 0x10);
static_assert(offsetof(NiFloatInterpolator, m_uiLastIdx) == 0x14);
static_assert(sizeof(NiFloatData) == 0x18);
static_assert(offsetof(NiFloatData, m_pkKeys) == 0xc);
static_assert(offsetof(NiFloatData, m_eType) == 0x10);
static_assert(offsetof(NiFloatData, m_ucKeySize) == 0x14);

const NiRTTI NiFloatInterpolator::ms_RTTI("NiFloatInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiFloatInterpolator::GetRTTI() const { return &ms_RTTI; }
NiFloatInterpolator::NiFloatInterpolator(float pose) : m_fFloatValue(pose), m_uiLastIdx(0) {}
NiFloatInterpolator::~NiFloatInterpolator() = default;

bool NiFloatInterpolator::IsFloatValueSupported() const { return true; }
unsigned short NiFloatInterpolator::GetKeyChannelCount() const { return 1; }
unsigned NiFloatInterpolator::GetColorKeyCount(unsigned short) const
{
    return m_spFloatData.m_pObject ? m_spFloatData.m_pObject->m_uiNumKeys : 0;
}
NiAnimationKey* NiFloatInterpolator::GetChannelKeys(unsigned short) const
{
    auto* data = m_spFloatData.m_pObject;
    return data ? reinterpret_cast<NiAnimationKey*>(data->m_pkKeys) : nullptr;
}
unsigned char NiFloatInterpolator::GetColorKeySize(unsigned short) const
{
    return m_spFloatData.m_pObject ? m_spFloatData.m_pObject->m_ucKeySize : 0;
}

// A3C500 and 7FC2B0. Neither resets the cursor or the cached time.
void NiFloatInterpolator::SetFloatData(NiFloatData* data)
{
    auto*& old = m_spFloatData.m_pObject;
    if (old == data)
        return;
    if (old)
        old->DecRefCount();
    old = data;
    if (old)
        old->IncRefCount();
}

void NiFloatInterpolator::SetFloatValue(float pose)
{
    SetFloatData(nullptr);
    m_fFloatValue = pose;
}

void NiFloatInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spFloatData.m_pObject)
        m_spFloatData.m_pObject->GuaranteeKeysAtStartAndEnd(first, last);
}

NiInterpolator* NiFloatInterpolator::CloneForTimeRange(float first, float last)
{
    auto* copy = static_cast<NiFloatInterpolator*>(NiInterpolator::CloneForTimeRange(first, last));
    if (m_spFloatData.m_pObject && copy)
    {
        NiPointer<NiFloatData> range;
        m_spFloatData.m_pObject->GetSequenceData(first, last, range);
        copy->SetFloatData(range.m_pObject);
        copy->m_uiLastIdx = 0;
    }
    return copy;
}

// A3C6D0: a cache hit writes the cached value even if invalid. A new
// sample with no value leaves the output and last successful time alone.
bool NiFloatInterpolator::UpdateFloat(float time, NiObjectNET*, float& result)
{
    if (time == m_fLastTime)
    {
        result = m_fFloatValue;
        return m_fFloatValue != -FLT_MAX;
    }
    auto* data = m_spFloatData.m_pObject;
    if (data && data->m_uiNumKeys)
        m_fFloatValue = NiFloatKey::InterpolatePosition(
            time, reinterpret_cast<NiFloatKey*>(data->m_pkKeys), static_cast<NiFloatKey::KeyType>(data->m_eType),
            data->m_uiNumKeys, m_uiLastIdx, data->m_ucKeySize);
    if (m_fFloatValue == -FLT_MAX)
        return false;
    result = m_fFloatValue;
    m_fLastTime = time;
    return true;
}

bool NiFloatInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spFloatData.m_pObject)
        m_spFloatData.m_pObject->RegisterStreamables(stream);
    return true;
}

void NiFloatInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = sizeof(m_fFloatValue);
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &m_fFloatValue, width, &width, 1);
    stream.SaveLinkID(m_spFloatData.m_pObject);
}

void NiFloatInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fFloatValue", m_fFloatValue));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("m_spFloatData", m_spFloatData.m_pObject));
}
