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

static unsigned char HighestRateIndex(const NiBlendInterpolator& blend)
{
    if (blend.m_ucInterpCount == 1)
        return blend.m_ucSingleIdx;
    float best = 0.0f;
    unsigned char index = 0xff;
    for (unsigned char i = 0; i < blend.m_ucArraySize; ++i)
    {
        const float weight = blend.m_pkInterpArray[i].m_fNormalizedWeight;
        if (weight > best)
        {
            best = weight;
            index = i;
        }
    }
    return index;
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
    const unsigned char index = HighestRateIndex(*blend);
    if (index == 0xff)
        return nullptr;
    auto* result = blend->m_ucInterpCount == 1 && index == blend->m_ucSingleIdx
        ? blend->m_pkSingleInterpolator
        : blend->m_pkInterpArray[index].m_spControllerInterpolator.m_pObject;
    return static_cast<NiFloatInterpolator*>(result);
}
