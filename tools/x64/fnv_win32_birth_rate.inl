// A368F0 and 495D50. Use normalized weights; return a borrowed item.
#include <cstddef>
static_assert(offsetof(NiBlendInterpolator, m_ucArraySize) == 0xd);
static_assert(offsetof(NiBlendInterpolator, m_ucInterpCount) == 0xe);
static_assert(offsetof(NiBlendInterpolator, m_ucSingleIdx) == 0xf);
static_assert(offsetof(NiBlendInterpolator, m_pkInterpArray) == 0x14);
static_assert(offsetof(NiBlendInterpolator, m_pkSingleInterpolator) == 0x18);
static_assert(sizeof(NiBlendInterpolator__InterpArrayItem) == 0x18);
static_assert(offsetof(NiBlendInterpolator__InterpArrayItem, m_spControllerInterpolator) == 0);
static_assert(offsetof(NiBlendInterpolator__InterpArrayItem, m_fNormalizedWeight) == 8);

static_assert(offsetof(NiBlendInterpolator, m_fSingleTime) == 0x20);
static_assert(offsetof(NiBlendInterpolator__InterpArrayItem, m_fLastEvaluationTime) == 0x14);

unsigned char NiBlendInterpolator::FindHighestWeightIndex() const
{
    if (m_ucInterpCount == 1)
        return m_ucSingleIdx;
    float best = 0.0f;
    unsigned char index = 0xff;
    for (unsigned char i = 0; i < m_ucArraySize; ++i)
    {
        const float weight = m_pkInterpArray[i].m_fNormalizedWeight;
        if (weight > best)
        {
            best = weight;
            index = i;
        }
    }
    return index;
}

NiInterpolator* NiBlendInterpolator::GetInterpolatorAt(unsigned char index) const
{
    return m_ucInterpCount == 1 && index == m_ucSingleIdx
        ? m_pkSingleInterpolator : m_pkInterpArray[index].m_spControllerInterpolator.m_pObject;
}

// C1BB90 returns a time in ST(0), not the pointer returned by 495D50.
float NiBlendInterpolator::GetEvaluationTime(unsigned char index) const
{
    return m_ucInterpCount == 1 && index == m_ucSingleIdx
        ? m_fSingleTime : m_pkInterpArray[index].m_fLastEvaluationTime;
}

// 639B60 tests the float type before looking for a blend.
NiFloatInterpolator* FnvBirthRate(NiInterpolator* input)
{
    if (!input)
        return nullptr;
    if (auto* direct = input->DynamicCast(&NiFloatInterpolator::ms_RTTI))
        return static_cast<NiFloatInterpolator*>(direct);
    auto* blend = static_cast<NiBlendInterpolator*>(
        input->DynamicCast(reinterpret_cast<const NiRTTI*>(&g_011f3e58)));
    if (!blend)
        return nullptr;
    const unsigned char index = blend->FindHighestWeightIndex();
    if (index == 0xff)
        return nullptr;
    return static_cast<NiFloatInterpolator*>(blend->GetInterpolatorAt(index));
}
