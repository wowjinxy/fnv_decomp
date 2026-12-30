// PC 01097314, 62 slots. The link slot is inherited, not the accumulated
// rotation subclass's initialization pass.
#include "fnv_win32_transform_sample.h"
#include "NiRTTI.h"
#include "NiStream.h"
#include "NiViewerStrings.h"
#include <cstddef>

static_assert(sizeof(NiTransformInterpolator) == 0x48);
static_assert(offsetof(NiTransformInterpolator, m_kTransformValue) == 0xc &&
              offsetof(NiTransformInterpolator, m_spData) == 0x2c &&
              offsetof(NiTransformInterpolator, m_usLastTransIdx) == 0x30 &&
              offsetof(NiTransformInterpolator, m_usLastRotIdx) == 0x32 &&
              offsetof(NiTransformInterpolator, m_usLastScaleIdx) == 0x34 &&
              offsetof(NiTransformInterpolator, m_origTranslate) == 0x38 &&
              offsetof(NiTransformInterpolator, bPose) == 0x44);

// FB4CB0 / A3FAD0
const NiRTTI NiTransformInterpolator::ms_RTTI("NiTransformInterpolator", &NiKeyBasedInterpolator::ms_RTTI);
const NiRTTI* NiTransformInterpolator::GetRTTI() const { return &ms_RTTI; }

NiTransformInterpolator::NiTransformInterpolator(NiTransformData* data)
    : m_spData(data), m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) {}
NiTransformInterpolator::NiTransformInterpolator(NiQuatTransform value) throw()
    : m_kTransformValue(value), m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) {}
NiTransformInterpolator::~NiTransformInterpolator() = default;
NiObject* __cdecl NiTransformInterpolator_CreateObject() { return new NiTransformInterpolator(nullptr); }

bool NiTransformInterpolator::IsTransformValueSupported() const { return true; }
unsigned short NiTransformInterpolator::GetKeyChannelCount() const { return 3; }

// A3F5B0, A3F650 and A3F6A0: channel order differs from on-disk order.
unsigned NiTransformInterpolator::GetColorKeyCount(unsigned short channel) const
{
    const auto* d = m_spData.m_pObject;
    if (!d) return 0;
    switch (channel)
    {
    case 0: return d->m_usNumPosKeys;
    case 1: return d->m_usNumRotKeys;
    case 2: return d->m_usNumScaleKeys;
    default: return 0;
    }
}

NiAnimationKey* NiTransformInterpolator::GetChannelKeys(unsigned short channel) const
{
    const auto* d = m_spData.m_pObject;
    if (!d) return nullptr;
    switch (channel)
    {
    case 0: return reinterpret_cast<NiAnimationKey*>(d->m_pkPositionKeys);
    case 1: return reinterpret_cast<NiAnimationKey*>(d->m_pkRotationKeys);
    case 2: return reinterpret_cast<NiAnimationKey*>(d->m_pkScaleKeyArray);
    default: return nullptr;
    }
}

unsigned char NiTransformInterpolator::GetColorKeySize(unsigned short channel) const
{
    const auto* d = m_spData.m_pObject;
    if (!d) return 0;
    switch (channel)
    {
    case 0: return d->m_ucPosSize;
    case 1: return d->m_ucRotSize;
    case 2: return d->m_ucScaleSize;
    default: return 0;
    }
}

bool NiTransformInterpolator::UpdateTransform(float time, NiObjectNET* target, NiQuatTransform& output)
{
    return Update(time, target, output);
}

bool NiTransformInterpolator::Update(float time, NiObjectNET*, NiQuatTransform& output)
{
    return FnvTransform::Sample(*this, time, output, FnvTransform::Store);
}

// A3F930 resets indices even when the object hasn't changed.
void NiTransformInterpolator::SetTransformData(NiTransformData* data)
{
    m_spData = data;
    m_usLastTransIdx = m_usLastRotIdx = m_usLastScaleIdx = 0;
}

void NiTransformInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_spData.m_pObject)
        m_spData->GuaranteeTimeRange(first, last);
}

// A3FB20 includes only populated Euler channels, unlike A48AC0.
void NiTransformInterpolator::GetInterpolatorTimeRange(float& first, float& last) const
{
    first = FLT_MAX;
    last = -FLT_MAX;
    bool any = false;
    auto include = [&](const void* keys, unsigned n, unsigned stride) {
        if (!n) return;
        float begin, end;
        std::memcpy(&begin, keys, sizeof(begin));
        std::memcpy(&end, static_cast<const char*>(keys) + (n - 1) * stride, sizeof(end));
        if (begin < first) first = begin;
        if (end > last) last = end;
        any = true;
    };
    if (auto* d = m_spData.m_pObject)
    {
        include(d->m_pkPositionKeys, d->m_usNumPosKeys, d->m_ucPosSize);
        if (d->m_usNumRotKeys && d->m_eRotationKeyType == NiAnimationKey::EULERKEY)
        {
            auto& euler = *reinterpret_cast<const FnvKeys::EulerKey*>(d->m_pkRotationKeys);
            for (unsigned i = 0; i < 3; ++i)
                include(euler.keys[i], euler.counts[i], euler.strides[i]);
        }
        else
            include(d->m_pkRotationKeys, d->m_usNumRotKeys, d->m_ucRotSize);
        include(d->m_pkScaleKeyArray, d->m_usNumScaleKeys, d->m_ucScaleSize);
    }
    if (!any) first = last = 0.f;
}

// A3FFD0: a single non-Euler key collapses even on a spline. For longer
// tracks only linear and step modes can collapse, with exact comparisons.
void NiTransformInterpolator::Collapse()
{
    auto* d = m_spData.m_pObject;
    if (!d) return;
    NiQuatTransform result;
    auto constant = [](const void* keys, unsigned n, unsigned type, unsigned stride, float* value, unsigned width) {
        if (!n || type == NiAnimationKey::EULERKEY ||
            (n != 1 && type != NiAnimationKey::LINKEY && type != NiAnimationKey::STEPKEY))
            return false;
        const auto* bytes = static_cast<const char*>(keys) + sizeof(float);
        std::memcpy(value, bytes, width * sizeof(float));
        for (unsigned i = 1; i < n; ++i)
        {
            float next[4];
            std::memcpy(next, bytes + i * stride, width * sizeof(float));
            for (unsigned j = 0; j < width; ++j)
                if (value[j] != next[j]) return false;
        }
        return true;
    };
    float values[4];
    const auto& prev = m_kTransformValue;
    bool fixed = constant(d->m_pkPositionKeys, d->m_usNumPosKeys, d->m_ePosType, d->m_ucPosSize, values, 3);
    if (fixed || !d->m_usNumPosKeys)
        d->ReplacePosAnim(nullptr, 0, NiAnimationKey::NOINTERP);
    if (fixed || prev.m_kTranslate != -FLT_MAX)
    {
        result.m_kTranslate = fixed ? values[0] : prev.m_kTranslate;
        result.y = fixed ? values[1] : prev.y;
        result.z = fixed ? values[2] : prev.z;
    }
    fixed = constant(d->m_pkRotationKeys, d->m_usNumRotKeys, d->m_eRotationKeyType, d->m_ucRotSize, values, 4);
    if (fixed || !d->m_usNumRotKeys)
        d->ReplaceRotAnim(nullptr, 0, NiAnimationKey::NOINTERP);
    if (fixed || prev.qy != -FLT_MAX)
    {
        result.m_kRotate = fixed ? values[0] : prev.m_kRotate;
        result.qy = fixed ? values[1] : prev.qy;
        result.qz = fixed ? values[2] : prev.qz;
        result.qw = fixed ? values[3] : prev.qw;
    }
    fixed = constant(d->m_pkScaleKeyArray, d->m_usNumScaleKeys, d->m_eScaleType, d->m_ucScaleSize, values, 1);
    if (fixed || !d->m_usNumScaleKeys)
        d->ReplaceScaleAnim(nullptr, 0, NiAnimationKey::NOINTERP);
    result.m_fScale = fixed ? values[0] : prev.m_fScale;
    if (!d->m_usNumPosKeys && !d->m_usNumRotKeys && !d->m_usNumScaleKeys)
        m_spData = nullptr;
    std::memcpy(&m_kTransformValue, &result, sizeof(result));
}

// A40360 shares the data and copies the three indices. Neither the last
// time nor the pose shortcut is copied into the new instance.
void NiTransformInterpolator::CopyMembers(NiTransformInterpolator* dest, CloningProcess& process)
{
    NiObject::CopyMemberData(dest, process);
    std::memcpy(&dest->m_kTransformValue, &m_kTransformValue, sizeof(m_kTransformValue));
    std::memcpy(&dest->m_origTranslate, &m_origTranslate, sizeof(m_origTranslate));
    dest->m_spData = m_spData;
    dest->m_usLastTransIdx = m_usLastTransIdx;
    dest->m_usLastRotIdx = m_usLastRotIdx;
    dest->m_usLastScaleIdx = m_usLastScaleIdx;
}

NiObject* NiTransformInterpolator::MakeClone(CloningProcess& process)
{
    auto* clone = new NiTransformInterpolator(nullptr);
    CopyMembers(clone, process);
    return clone;
}

NiInterpolator* NiTransformInterpolator::CloneForTimeRange(float first, float last)
{
    auto* clone = static_cast<NiTransformInterpolator*>(NiInterpolator::CloneForTimeRange(first, last));
    if (clone && m_spData.m_pObject)
    {
        NiPointer<NiTransformData> extracted;
        m_spData->GetSequenceData(first, last, extracted);
        clone->SetTransformData(extracted.m_pObject);
    }
    return clone;
}

// A3F7B0 resolves the stream reference immediately, before LinkObject.
void NiTransformInterpolator::LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::LoadBinary(stream);
    m_kTransformValue.LoadBinary(stream);
    m_origTranslate.x = m_kTransformValue.m_kTranslate;
    m_origTranslate.y = m_kTransformValue.y;
    m_origTranslate.z = m_kTransformValue.z;
    m_spData = static_cast<NiTransformData*>(stream.DeserializeObject());
    bPose = !m_spData.m_pObject && FnvTransform::Valid(m_kTransformValue);
}

bool NiTransformInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (m_spData.m_pObject)
        m_spData->RegisterStreamables(stream);
    return true;
}

void NiTransformInterpolator::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    m_kTransformValue.SaveBinary(&stream);
    stream.SaveLinkID(m_spData.m_pObject);
}

bool NiTransformInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object)) return false;
    const auto* other = static_cast<const NiTransformInterpolator*>(object);
    const auto& a = m_kTransformValue;
    const auto& b = other->m_kTransformValue;
    if (a.m_kTranslate != b.m_kTranslate || a.y != b.y || a.z != b.z ||
        a.m_kRotate != b.m_kRotate || a.qy != b.qy || a.qz != b.qz || a.qw != b.qw ||
        a.m_fScale != b.m_fScale)
        return false;
    auto* data = m_spData.m_pObject;
    auto* rhs = other->m_spData.m_pObject;
    return data ? rhs && data->IsEqual(rhs) : !rhs;
}

void NiTransformInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiKeyBasedInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    m_kTransformValue.GetViewerStrings(strings);
    if (m_spData.m_pObject)
        m_spData->GetViewerStrings(strings);
}
