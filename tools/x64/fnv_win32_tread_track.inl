#include "NiFloatData.h"
#include "NiRTTI.h"
#include "fnv_win32_float_key.h"

const NiRTTI BSTreadTransfInterpolator::ms_RTTI("BSTreadTransfInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* BSTreadTransfInterpolator::GetRTTI() const { return &ms_RTTI; }
BSTreadTransfInterpolator::BSTreadTransfInterpolator() throw()
    : Links(nullptr), uiNumLinks(0), fCurrLerp(0.f), fDiffLerp(0.f), uiLastLerpIdx(0) {}
BSTreadTransfInterpolator::~BSTreadTransfInterpolator() { delete[] Links; }

NiObject* __cdecl CreateTreadTrack() { return new BSTreadTransfInterpolator; }
NiObject* BSTreadTransfInterpolator::MakeClone(CloningProcess& process)
{
    auto* result = new BSTreadTransfInterpolator;
    CopyMembers(result, process);
    return result;
}

bool BSTreadTransfInterpolator::IsTransformValueSupported() const { return true; }
unsigned short BSTreadTransfInterpolator::GetKeyChannelCount() const { return 1; }

static const NiFloatData* TreadChannel(const BSTreadTransfInterpolator& track, unsigned short channel)
{
    return channel ? nullptr : static_cast<const NiFloatData*>(track.spLerpData.m_pObject);
}

unsigned BSTreadTransfInterpolator::GetColorKeyCount(unsigned short channel) const
{
    const auto* data = TreadChannel(*this, channel);
    return data ? data->m_uiNumKeys : 0;
}
NiAnimationKey* BSTreadTransfInterpolator::GetChannelKeys(unsigned short channel) const
{
    const auto* data = TreadChannel(*this, channel);
    return data ? reinterpret_cast<NiAnimationKey*>(data->m_pkKeys) : nullptr;
}
unsigned char BSTreadTransfInterpolator::GetColorKeySize(unsigned short channel) const
{
    const auto* data = TreadChannel(*this, channel);
    return data ? data->m_ucKeySize : 0;
}

// A434B0: a bound track advances a phase, not the output transform.
// Only a backwards time step AND a backwards phase cross the seam.
bool BSTreadTransfInterpolator::UpdateTransform(float time, NiObjectNET*, NiQuatTransform&)
{
    const auto* data = TreadChannel(*this, 0);
    if (data->m_uiNumKeys)
    {
        unsigned index = uiLastLerpIdx;
        float value = NiFloatKey::InterpolatePosition(
            time, reinterpret_cast<NiFloatKey*>(data->m_pkKeys), static_cast<NiFloatKey::KeyType>(data->m_eType),
            data->m_uiNumKeys, index, data->m_ucKeySize);
        uiLastLerpIdx = index;
        fDiffLerp = m_fLastTime > time && fCurrLerp > value ? (1.f - fCurrLerp) + value : value - fCurrLerp;
        fCurrLerp = value;
    }
    m_fLastTime = time;
    return true;
}

bool BSTreadTransfInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    for (unsigned i = 0; i < uiNumLinks; ++i)
        stream.RegisterFixedString(Links[i].name);
    if (spLerpData.m_pObject)
        spLerpData.m_pObject->RegisterStreamables(stream);
    return true;
}

void BSTreadTransfInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, uiNumLinks);
    for (unsigned i = 0; i < uiNumLinks; ++i)
    {
        stream.WriteFixedString(Links[i].name);
        Links[i].first.SaveBinary(&stream);
        Links[i].second.SaveBinary(&stream);
    }
    stream.SaveLinkID(spLerpData.m_pObject);
}
