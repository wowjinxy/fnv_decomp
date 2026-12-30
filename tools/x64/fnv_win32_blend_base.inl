// NiBlendInterpolator, PC table 0109697C.
#include "NiRTTI.h"
#include "NiViewerStrings.h"
const NiRTTI NiBlendInterpolator::ms_RTTI("NiBlendInterpolator", &NiInterpolator::ms_RTTI);
const NiRTTI* NiBlendInterpolator::GetRTTI() const { return &ms_RTTI; }

// A36DC0 and A36E10 use the cached single object only for one active item.
void NiBlendInterpolator::Collapse()
{
    if (m_ucInterpCount == 1)
        return m_pkSingleInterpolator->Collapse();
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        if (auto* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject)
            child->Collapse();
}

void NiBlendInterpolator::SetActiveTimeRange(float first, float last)
{
    if (m_ucInterpCount == 1)
        return m_pkSingleInterpolator->SetActiveTimeRange(first, last);
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        if (auto* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject)
            child->SetActiveTimeRange(first, last);
}

// A36F80: registration of managed children belongs to the manager.
bool NiBlendInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (!(m_uFlags & 1))
        for (unsigned i = 0; i < m_ucArraySize; ++i)
            if (auto* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject)
                child->RegisterStreamables(stream);
    return true;
}

// A36F10 ignores evaluation time, but does compare weights even for holes.
static bool EqualBlendItems(const NiBlendInterpolator__InterpArrayItem& a,
                            const NiBlendInterpolator__InterpArrayItem& b)
{
    auto* left = a.m_spControllerInterpolator.m_pObject;
    auto* right = b.m_spControllerInterpolator.m_pObject;
    if (left ? (!right || !left->IsEqual(right)) : right != nullptr)
        return false;
    return a.m_fWeight == b.m_fWeight && a.m_fNormalizedWeight == b.m_fNormalizedWeight &&
           a.m_cPriority == b.m_cPriority && a.m_fEaseSpinner == b.m_fEaseSpinner;
}

// A36FD0: the single pointer must also match by identity after IsEqual.
bool NiBlendInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    const auto* other = static_cast<NiBlendInterpolator*>(object);
    if (m_ucArraySize != other->m_ucArraySize)
        return false;
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        if (!EqualBlendItems(m_pkInterpArray[i], other->m_pkInterpArray[i]))
            return false;
    if (m_uFlags != other->m_uFlags || m_fWeightThreshold != other->m_fWeightThreshold ||
        m_ucInterpCount != other->m_ucInterpCount || m_ucSingleIdx != other->m_ucSingleIdx)
        return false;
    if (m_pkSingleInterpolator && !m_pkSingleInterpolator->IsEqual(other->m_pkSingleInterpolator))
        return false;
    return m_pkSingleInterpolator == other->m_pkSingleInterpolator && m_fSingleTime == other->m_fSingleTime &&
           m_cHighPriority == other->m_cHighPriority && m_cNextHighPriority == other->m_cNextHighPriority;
}

#include "fnv_win32_blend_view.h"

// A38080. A linked sequence is required before recursing into a child.
void NiBlendInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiInterpolator::GetViewerStrings(strings);
    auto add = [strings](const char* text) { AppendViewerString(*strings, text); };
    add(NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    add(NiGetViewerString_00a7d410("m_ucArraySize", m_ucArraySize));
    add(NiGetViewerString_00a7d410("ms_ucArrayGrowBy", ms_ucArrayGrowBy));
    add(NiGetViewerString("ManagerControlled", (m_uFlags & 1) != 0));
    add(NiGetViewerString_00a7d550("m_fWeightThreshold", m_fWeightThreshold));
    add(NiGetViewerString_00a7d4d0("m_cHighPriority", m_cHighPriority));
    add(NiGetViewerString_00a7d4d0("m_cNextHighPriority", m_cNextHighPriority));
    add(NiGetViewerString_00a7d550("m_fHighSumOfWeights", m_fHighSumOfWeights));
    add(NiGetViewerString_00a7d550("m_fNextHighSumOfWeights", m_fNextHighSumOfWeights));
    add(NiGetViewerString("m_bOnlyUseHighestWeight", (m_uFlags & 2) != 0));
    add(NiGetViewerString_00a7d410("m_ucInterpCount", m_ucInterpCount));
    add(NiGetViewerString_00a7d410("m_ucSingleIdx", m_ucSingleIdx));
    for (unsigned i = 0; i < m_ucArraySize; ++i)
    {
        const auto& item = m_pkInterpArray[i];
        auto* child = item.m_spControllerInterpolator.m_pObject;
        const char* name;
        if (child && FnvBlendView::FindName(child, name))
        {
            add(NiGetViewerString_00a7d5e0("NiControllerSequence", name));
            add(NiGetViewerString_00a7d410("m_cPriority", static_cast<unsigned char>(item.m_cPriority)));
            add(NiGetViewerString_00a7d550("m_fWeight", item.m_fWeight));
            add(NiGetViewerString_00a7d550("m_fNormalizedWeight", item.m_fNormalizedWeight));
            add(NiGetViewerString_00a7d550("m_fEaseSpinner", item.m_fEaseSpinner));
            item.m_spControllerInterpolator.m_pObject->GetViewerStrings(strings);
        }
    }
}
