// Win32 01096784: unlike an ordinary transform blend, maintain a second
// array of previous samples, per-track deltas and reference frames.
#include "fnv_win32_transform_channels.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"

static_assert(sizeof(NiBlendAccumTransformInterpolator) == 0x58);
static_assert(offsetof(NiBlendAccumTransformInterpolator, m_kAccumulatedTransformValue) == 0x30);
static_assert(offsetof(NiBlendAccumTransformInterpolator, m_pkAccumArray) == 0x50);
static_assert(offsetof(NiBlendAccumTransformInterpolator, m_bReset) == 0x54);

const NiRTTI NiBlendAccumTransformInterpolator::ms_RTTI("NiBlendAccumTransformInterpolator",
                                                        &NiBlendInterpolator::ms_RTTI);
const NiRTTI* NiBlendAccumTransformInterpolator::GetRTTI() const { return &ms_RTTI; }

// A39230 (stream), A363B0 (controller), A39290.
NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator()
    : m_pkAccumArray(nullptr), m_bReset(false) {}

NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator(bool managed, float threshold, unsigned char count)
    : NiBlendInterpolator(managed, threshold, count),
      m_pkAccumArray(count ? new AccumItem[count] : nullptr), m_bReset(false) {}

NiBlendAccumTransformInterpolator::~NiBlendAccumTransformInterpolator()
{
    delete[] m_pkAccumArray;
}

NiObject* __cdecl NiBlendAccumTransformInterpolator_CreateObject()
{
    return new NiBlendAccumTransformInterpolator;
}

// A3A660/A3A450: copy even spare slots, but not the transient reset flag.
NiObject* NiBlendAccumTransformInterpolator::MakeClone(CloningProcess& process)
{
    auto* dest = new NiBlendAccumTransformInterpolator;
    NiBlendInterpolator::CopyMembers(dest, process);
    dest->m_pkAccumArray = new AccumItem[m_ucArraySize];
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        dest->m_pkAccumArray[i] = m_pkAccumArray[i];
    dest->m_kAccumulatedTransformValue = m_kAccumulatedTransformValue;
    return dest;
}

// A39780 and A391C0 compare all eight floats, including invalid channels.
bool NiBlendAccumTransformInterpolator::IsEqual(NiObject* other) const
{
    if (!NiBlendInterpolator::IsEqual(other))
        return false;
    const auto& a = m_kAccumulatedTransformValue;
    const auto& b = static_cast<NiBlendAccumTransformInterpolator*>(other)->m_kAccumulatedTransformValue;
    return a.m_kTranslate == b.m_kTranslate && a.y == b.y && a.z == b.z &&
           a.m_kRotate == b.m_kRotate && a.qy == b.qy && a.qz == b.qz && a.qw == b.qw && a.m_fScale == b.m_fScale;
}

void NiBlendAccumTransformInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiBlendInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    m_kAccumulatedTransformValue.GetViewerStrings(strings);
}

bool NiBlendAccumTransformInterpolator::GrowInterpolatorArray()
{
    const auto oldSize = m_ucArraySize;
    if (!NiBlendInterpolator::GrowInterpolatorArray())
        return false;
    auto* items = new AccumItem[m_ucArraySize];
    for (unsigned i = 0; i < oldSize; ++i)
        items[i] = m_pkAccumArray[i];
    delete[] m_pkAccumArray;
    m_pkAccumArray = items;
    return true;
}

static void ResetAccumSlot(AccumItem& slot)
{
    slot.time = -FLT_MAX;
    TransformChannels::Invalidate(slot.value);
    TransformChannels::Invalidate(slot.accum);
    slot.ResetRotation();
}

unsigned char NiBlendAccumTransformInterpolator::AddInterpolatorItem(NiInterpolator* child, float weight,
                                                                    char priority, float ease)
{
    const auto old = m_ucSingleIdx;
    const auto index = NiBlendInterpolator::AddInterpolatorItem(child, weight, priority, ease);
    if (index == 0xff)
        return index;
    ResetAccumSlot(m_pkAccumArray[index]);
    if (m_ucInterpCount == 1)
        m_bReset = true;
    else if (m_ucInterpCount == 2)
    {
        auto& slot = m_pkAccumArray[old];
        if (!m_kAccumulatedTransformValue.IsInvalid() && !slot.value.IsInvalid())
            m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(slot.value);
        ResetAccumSlot(slot);
    }
    return index;
}

void NiBlendAccumTransformInterpolator::RemoveInterpolatorAt(unsigned char index)
{
    if (m_ucInterpCount == 1 && m_ucSingleIdx == index && !m_kAccumulatedTransformValue.IsInvalid())
    {
        const auto& value = m_pkAccumArray[index].value;
        if (!value.IsInvalid())
            m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(value);
    }
    const bool active = m_pkInterpArray[index].m_spControllerInterpolator.m_pObject != nullptr;
    NiBlendInterpolator::RemoveInterpolatorAt(index);
    if (m_ucInterpCount == 1 && active)
    {
        m_bReset = true;
        ResetAccumSlot(m_pkAccumArray[m_ucSingleIdx]);
    }
}

bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform* out)
{
    if (m_kAccumulatedTransformValue.IsInvalid())
        return false;
    *out = m_ucInterpCount == 1 ? m_kAccumulatedTransformValue.HierApply(m_pkAccumArray[m_ucSingleIdx].value)
                                : m_kAccumulatedTransformValue;
    return true;
}

static void SetTransformTranslationAndRotation(NiQuatTransform& t)
{
    t.m_kTranslate = t.y = t.z = t.qy = t.qz = t.qw = 0.f;
    t.m_kRotate = 1.f;
}

// A3A580 samples non-zero weights; A39960 applies a separate epsilon.
bool NiBlendAccumTransformInterpolator::UpdateTransform(float time, NiObjectNET* target, NiQuatTransform& out)
{
    bool ok = false;
    if (m_ucInterpCount == 1)
        ok = StoreSingleValue(time, target, out);
    else if (m_ucInterpCount)
    {
        NormalizeWeights();
        for (unsigned i = 0; i < m_ucArraySize; ++i)
        {
            const auto& item = m_pkInterpArray[i];
            if (!item.m_spControllerInterpolator.m_pObject || item.m_fNormalizedWeight == 0.f)
                continue;
            const auto sampleTime = (m_uFlags & 1) ? item.m_fLastEvaluationTime : time;
            if (sampleTime != INVALID_TIME)
                CalculateValue(static_cast<unsigned char>(i), sampleTime, target);
        }
        ok = BlendValues(time, target, out);
    }
    m_fLastTime = time;
    return ok;
}

bool NiBlendAccumTransformInterpolator::BlendValues(float, NiObjectNET*, NiQuatTransform& out)
{
    const bool initial = m_kAccumulatedTransformValue.IsInvalid();
    if (initial)
    {
        SetTransformTranslationAndRotation(m_kAccumulatedTransformValue);
        m_kAccumulatedTransformValue.m_fScale = 1.f;
    }
    float x = 0.f, y = 0.f, z = 0.f, scale = 0.f;
    float translationWeight = 1.f, scaleWeight = 1.f;
    NiQuaternion sum(0.f, 0.f, 0.f, 0.f);
    bool translated = false, rotated = false, scaled = false;
    for (unsigned i = 0; i < m_ucArraySize; ++i)
    {
        const auto& item = m_pkInterpArray[i];
        const float weight = item.m_fNormalizedWeight;
        if (!item.m_spControllerInterpolator.m_pObject || !(weight > 1.e-5f))
            continue;
        const auto& t = initial ? m_pkAccumArray[i].value : m_pkAccumArray[i].accum;
        if (t.m_kTranslate != -FLT_MAX)
        {
            translated = true;
            x += t.m_kTranslate * weight;
            y += t.y * weight;
            z += t.z * weight;
        }
        else
            translationWeight -= weight;
        if (t.qy != -FLT_MAX)
        {
            const auto q = TransformChannels::Rotation(t);
            const float dot = q.m_fW * sum.m_fW + q.m_fX * sum.m_fX + q.m_fY * sum.m_fY + q.m_fZ * sum.m_fZ;
            const float factor = rotated && dot < 0.f ? -weight : weight;
            sum.m_fW += q.m_fW * factor;
            sum.m_fX += q.m_fX * factor;
            sum.m_fY += q.m_fY * factor;
            sum.m_fZ += q.m_fZ * factor;
            rotated = true;
        }
        if (t.m_fScale != -FLT_MAX)
        {
            scaled = true;
            scale += t.m_fScale * weight;
        }
        else
            scaleWeight -= weight;
    }
    if (!(translated || rotated || scaled))
        return false;
    NiQuatTransform delta;
    if (translated)
    {
        const float inv = 1.f / translationWeight;
        delta.m_kTranslate = x * inv;
        delta.y = y * inv;
        delta.z = z * inv;
    }
    if (rotated)
    {
        sum.MakeUnitLength();
        TransformChannels::Store(delta, sum);
    }
    if (scaled && scaleWeight > 1.e-5f)
        delta.m_fScale = (1.f / scaleWeight) * scale;
    m_kAccumulatedTransformValue = m_kAccumulatedTransformValue * delta;
    if (m_kAccumulatedTransformValue.IsInvalid())
        return false;
    out = m_kAccumulatedTransformValue;
    return true;
}
