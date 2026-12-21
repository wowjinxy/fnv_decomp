// gamebryo2.2/corelibs/nianimation/niblendinterpolator.cpp: NiBlendInterpolator and its blend items.

#include "../../../../include/NiStream.h"
#include "../../../../include/NiLayoutCheck.h"
#include "../../../../include/NiRTTI.h"
#include "../../../../include/MemoryManager.h"

#include "niblendinterpolator_types_NiBlendInterpolator.h"
#include "niblendinterpolator_types_NiBlendInterpolator__InterpArrayItem.h"
#include "../../../../include/NiCloningProcess.h"
#include "../../../../include/NiControllerManager.h"
#include "../../../../include/NiBlendViewer.h"
#include "../../../../include/NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <climits>
#include <float.h>

// PC 0109696C: a managed blend with this time does not sample its child.
const float NiBlendInterpolator::INVALID_TIME = -FLT_MAX;

FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_size_check, sizeof(NiBlendInterpolator), 0x30, 0x48);
FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_flags_check, offsetof(NiBlendInterpolator, m_uFlags), 0x0c, 0x18);
FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_array_check, offsetof(NiBlendInterpolator, m_pkInterpArray), 0x14, 0x20);
FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_single_check, offsetof(NiBlendInterpolator, m_pkSingleInterpolator), 0x18, 0x28);
FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_threshold_check, offsetof(NiBlendInterpolator, m_fWeightThreshold), 0x1c, 0x30);
FNV_NI_LAYOUT_CHECK(NiBlendInterpolator_item_size_check, sizeof(NiBlendInterpolator__InterpArrayItem), 0x18, 0x20);

// @fnv 0x00a371f0
// pdb: NiBlendInterpolator::InterpArrayItem::operator= | NiBlendInterpolator.obj | debug, call graph, medium
// pdb params: __that
NiBlendInterpolator__InterpArrayItem& NiBlendInterpolator__InterpArrayItem::operator=(
    const NiBlendInterpolator__InterpArrayItem& source)
{
    NiInterpolator* previous = m_spControllerInterpolator.m_pObject;
    if (previous != source.m_spControllerInterpolator.m_pObject)
    {
        if (previous && InterlockedDecrement(reinterpret_cast<volatile long*>(&previous->m_uiRefCount)) == 0)
            previous->DeleteThis();
        m_spControllerInterpolator.m_pObject = source.m_spControllerInterpolator.m_pObject;
        if (m_spControllerInterpolator.m_pObject)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&m_spControllerInterpolator.m_pObject->m_uiRefCount));
    }
    m_fWeight = source.m_fWeight;
    m_fNormalizedWeight = source.m_fNormalizedWeight;
    m_cPriority = source.m_cPriority;
    m_fEaseSpinner = source.m_fEaseSpinner;
    m_fLastEvaluationTime = source.m_fLastEvaluationTime;
    return *this;
}

// Finds the first two active interpolator items and normalizes their weights by priority, ease spinner, threshold and flags.
// @fnv 0x00a36bd0
void NiBlendInterpolator::UpdatePriorityData()
{
    NiBlendInterpolator__InterpArrayItem* pFirstItem = 0;
    NiBlendInterpolator__InterpArrayItem* pSecondItem = 0;
    for (unsigned char index = 0; index < m_ucArraySize; ++index)
    {
        if (m_pkInterpArray[index].m_spControllerInterpolator.m_pObject)
        {
            if (!pFirstItem)
                pFirstItem = &m_pkInterpArray[index];
            else
            {
                pSecondItem = &m_pkInterpArray[index];
                break;
            }
        }
    }

    float firstWeight = pFirstItem->m_fWeight * pFirstItem->m_fEaseSpinner;
    float secondWeight = pSecondItem->m_fWeight * pSecondItem->m_fEaseSpinner;
    if (firstWeight == 0.0f && secondWeight == 0.0f)
    {
        pFirstItem->m_fNormalizedWeight = 0.0f;
        pSecondItem->m_fNormalizedWeight = 0.0f;
        return;
    }
    if (pFirstItem->m_cPriority > pSecondItem->m_cPriority)
    {
        if (pFirstItem->m_fEaseSpinner == 1.0f)
        {
            pFirstItem->m_fNormalizedWeight = 1.0f;
            pSecondItem->m_fNormalizedWeight = 0.0f;
            return;
        }
        float remainingEase = 1.0f - pFirstItem->m_fEaseSpinner;
        float inverseWeight = 1.0f / (pFirstItem->m_fEaseSpinner * firstWeight + remainingEase * secondWeight);
        pFirstItem->m_fNormalizedWeight = pFirstItem->m_fEaseSpinner * firstWeight * inverseWeight;
        pSecondItem->m_fNormalizedWeight = remainingEase * secondWeight * inverseWeight;
    }
    else if (pFirstItem->m_cPriority < pSecondItem->m_cPriority)
    {
        if (pSecondItem->m_fEaseSpinner == 1.0f)
        {
            pFirstItem->m_fNormalizedWeight = 0.0f;
            pSecondItem->m_fNormalizedWeight = 1.0f;
            return;
        }
        float remainingEase = 1.0f - pSecondItem->m_fEaseSpinner;
        float inverseWeight = 1.0f / (remainingEase * firstWeight + pSecondItem->m_fEaseSpinner * secondWeight);
        pFirstItem->m_fNormalizedWeight = remainingEase * firstWeight * inverseWeight;
        pSecondItem->m_fNormalizedWeight = pSecondItem->m_fEaseSpinner * secondWeight * inverseWeight;
    }
    else
    {
        float inverseWeight = 1.0f / (firstWeight + secondWeight);
        pFirstItem->m_fNormalizedWeight = firstWeight * inverseWeight;
        pSecondItem->m_fNormalizedWeight = secondWeight * inverseWeight;
    }

    if (m_uFlags & 2)
    {
        if (pFirstItem->m_fNormalizedWeight >= pSecondItem->m_fNormalizedWeight)
        {
            pFirstItem->m_fNormalizedWeight = 1.0f;
            pSecondItem->m_fNormalizedWeight = 0.0f;
        }
        else
        {
            pFirstItem->m_fNormalizedWeight = 0.0f;
            pSecondItem->m_fNormalizedWeight = 1.0f;
        }
    }
    else if (m_fWeightThreshold > 0.0f)
    {
        bool anyWeightRemoved = false;
        if (pFirstItem->m_fNormalizedWeight < m_fWeightThreshold)
        {
            pFirstItem->m_fNormalizedWeight = 0.0f;
            anyWeightRemoved = true;
        }
        if (pSecondItem->m_fNormalizedWeight < m_fWeightThreshold)
        {
            pSecondItem->m_fNormalizedWeight = 0.0f;
            anyWeightRemoved = true;
        }
        if (anyWeightRemoved)
            pSecondItem->m_fNormalizedWeight = 1.0f;
    }
}

// @fnv 0x00a36970
// pdb: NiBlendInterpolator::AddInterpInfo | NiBlendInterpolator.obj | retail, object-file run extension, low
// pdb params: pkInterpolator, fWeight, cPriority, fEaseSpinner
// pdb locals: kNewItem, ucIndex
unsigned char NiBlendInterpolator::AddInterpolatorItem(NiInterpolator* interpolator, float weight, char priority,
                                                       float easeSpinner)
{
    unsigned char index = 0;
    for (; index < m_ucArraySize; ++index)
        if (!m_pkInterpArray[index].m_spControllerInterpolator.m_pObject)
            break;
    if (index == m_ucArraySize && !GrowInterpolatorArray())
        return 0xff;

    NiBlendInterpolator__InterpArrayItem& item = m_pkInterpArray[index];
    NiInterpolator* previous = item.m_spControllerInterpolator.m_pObject;
    if (previous != interpolator)
    {
        if (previous && InterlockedDecrement(reinterpret_cast<volatile long*>(&previous->m_uiRefCount)) == 0)
            previous->DeleteThis();
        item.m_spControllerInterpolator.m_pObject = interpolator;
        if (interpolator)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&interpolator->m_uiRefCount));
    }
    item.m_fWeight = weight;
    item.m_cPriority = priority;
    item.m_fNormalizedWeight = 0.0f;
    item.m_fEaseSpinner = easeSpinner;
    item.m_fLastEvaluationTime = INVALID_TIME;

    if (priority > m_cNextHighPriority)
    {
        if (priority > m_cHighPriority)
        {
            m_cNextHighPriority = m_cHighPriority;
            m_cHighPriority = priority;
        }
        else if (priority != m_cHighPriority)
            m_cNextHighPriority = priority;
    }
    ++m_ucInterpCount;
    if (m_ucInterpCount == 1)
    {
        m_ucSingleIdx = index;
        m_pkSingleInterpolator = interpolator;
    }
    else
    {
        m_fSingleTime = INVALID_TIME;
        m_ucSingleIdx = 0xff;
        m_pkSingleInterpolator = 0;
    }
    m_fHighSumOfWeights = INVALID_TIME;
    m_uFlags |= 4;
    m_fNextHighSumOfWeights = INVALID_TIME;
    m_fHighEaseSpinner = INVALID_TIME;
    return index;
}

// Removes the interpolator at index, releases it, recomputes high/next-high priorities and single-interpolator state, and invalidates cached weights.
// @fnv 0x00a36a90
// pdb: NiBlendInterpolator::RemoveInterpInfo | NiBlendInterpolator.obj | retail, call graph, high
// pdb params: ucIndex
// pdb locals: cPriority, kItem, uc, kTempItem
void NiBlendInterpolator::RemoveInterpolatorAt(unsigned char ucIndex)
{
    NiBlendInterpolator__InterpArrayItem& item = m_pkInterpArray[ucIndex];
    char priority = item.m_cPriority;
    NiInterpolator* previous = item.m_spControllerInterpolator.m_pObject;
    if (previous)
    {
        if (InterlockedDecrement(reinterpret_cast<volatile long*>(&previous->m_uiRefCount)) == 0)
            previous->DeleteThis();
        item.m_spControllerInterpolator.m_pObject = 0;
    }
    if (priority == m_cHighPriority || priority == m_cNextHighPriority)
    {
        m_cNextHighPriority = -128;
        m_cHighPriority = -128;
        for (unsigned char current = 0; current < m_ucArraySize; ++current)
        {
            NiBlendInterpolator__InterpArrayItem& candidate = m_pkInterpArray[current];
            if (candidate.m_spControllerInterpolator.m_pObject && candidate.m_cPriority > m_cNextHighPriority)
            {
                if (candidate.m_cPriority > m_cHighPriority)
                {
                    m_cNextHighPriority = m_cHighPriority;
                    m_cHighPriority = candidate.m_cPriority;
                }
                else if (candidate.m_cPriority < m_cHighPriority)
                    m_cNextHighPriority = candidate.m_cPriority;
            }
        }
    }
    --m_ucInterpCount;
    if (m_ucInterpCount == 1)
    {
        if (m_ucArraySize == 2)
            m_ucSingleIdx = !ucIndex;
        else
        {
            for (unsigned char current = 0; current < m_ucArraySize; ++current)
                if (m_pkInterpArray[current].m_spControllerInterpolator.m_pObject)
                {
                    m_ucSingleIdx = current;
                    break;
                }
        }
        NiBlendInterpolator__InterpArrayItem& single = m_pkInterpArray[m_ucSingleIdx];
        m_pkSingleInterpolator = single.m_spControllerInterpolator.m_pObject;
        m_fSingleTime = single.m_fLastEvaluationTime;
    }
    else if (m_ucInterpCount == 0)
    {
        m_fSingleTime = INVALID_TIME;
        m_cNextHighPriority = -128;
        m_cHighPriority = -128;
        m_ucSingleIdx = 0xff;
        m_pkSingleInterpolator = 0;
    }
    m_fHighSumOfWeights = INVALID_TIME;
    m_uFlags |= 4;
    m_fNextHighSumOfWeights = INVALID_TIME;
    m_fHighEaseSpinner = INVALID_TIME;
}

// @fnv 0x00a36e80
// pdb: NiBlendInterpolator::ProcessClone | NiBlendInterpolator.obj | retail, upstream name already matches, high
// pdb params: kCloning
// pdb locals: bCloned, pkClone, pkDest, uc, pkInterpolator, pkClonedInterpolator
void NiBlendInterpolator::ProcessClone(CloningProcess& process)
{
    NiObject::ProcessClone(process);
    NiObject* mapped = nullptr;
    FindClone(process, mapped);
    auto* dest = static_cast<NiBlendInterpolator*>(mapped);
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        if (auto* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject)
            child->ProcessClone(process);

    // A missing entry keeps the borrowed original. A mapped null is still a hit.
    if (m_pkSingleInterpolator)
        dest->m_pkSingleInterpolator = m_pkSingleInterpolator->FindClone(process, mapped)
            ? static_cast<NiInterpolator*>(mapped) : m_pkSingleInterpolator;
}

// @fnv 0x00a37170
NiBlendInterpolator::~NiBlendInterpolator()
{
    // The single-interpolator shortcut borrows its reference.
    delete[] m_pkInterpArray;
}

// Recomputes per-item normalized blend weights from weights, ease spinners and priorities, applying the weight threshold and optional single-winner selection.
// @fnv 0x00a37260
// pdb: NiBlendInterpolator::ComputeNormalizedWeights | NiBlendInterpolator.obj | debug, call graph, medium
// pdb locals: uc, fOneMinusHighEaseSpinner, fTotalSumOfWeights, fOneOverTotalSumOfWeights, fSumOfNormalizedWeights, kItem, fRealWeight, fOneOverSumOfNormalizedWeights, ucHighIndex, fHighest
void NiBlendInterpolator::NormalizeWeights()
{
    if ((m_uFlags & 4) == 0)
    {
        return;
    }

    m_uFlags &= ~4;

    if (m_ucInterpCount == 1)
    {
        m_pkInterpArray[m_ucSingleIdx].m_fNormalizedWeight = 1.0f;
        return;
    }
    else if (m_ucInterpCount == 2)
    {
        UpdatePriorityData();
        return;
    }

    unsigned char uc;

    if (m_fHighSumOfWeights == INVALID_TIME)
    {
        m_fHighSumOfWeights = 0.0f;
        m_fNextHighSumOfWeights = 0.0f;
        m_fHighEaseSpinner = 0.0f;
        for (uc = 0; uc < m_ucArraySize; uc++)
        {
            auto& kItem = m_pkInterpArray[uc];
            if (kItem.m_spControllerInterpolator.m_pObject)
            {
                float fRealWeight = kItem.m_fWeight * kItem.m_fEaseSpinner;
                if (kItem.m_cPriority == m_cHighPriority)
                {
                    m_fHighSumOfWeights += fRealWeight;
                    if (kItem.m_fEaseSpinner > m_fHighEaseSpinner)
                    {
                        m_fHighEaseSpinner = kItem.m_fEaseSpinner;
                    }
                }
                else if (kItem.m_cPriority == m_cNextHighPriority)
                {
                    m_fNextHighSumOfWeights += fRealWeight;
                }
            }
        }
    }

    float fOneMinusHighEaseSpinner = 1.0f - m_fHighEaseSpinner;
    float fTotalSumOfWeights = m_fHighEaseSpinner * m_fHighSumOfWeights +
                               fOneMinusHighEaseSpinner * m_fNextHighSumOfWeights;
    float fOneOverTotalSumOfWeights = (fTotalSumOfWeights > 0.0f) ? (1.0f / fTotalSumOfWeights) : 0.0f;

    for (uc = 0; uc < m_ucArraySize; uc++)
    {
        auto& kItem = m_pkInterpArray[uc];
        if (kItem.m_spControllerInterpolator.m_pObject)
        {
            if (kItem.m_cPriority == m_cHighPriority)
            {
                kItem.m_fNormalizedWeight =
                    m_fHighEaseSpinner * kItem.m_fWeight * kItem.m_fEaseSpinner * fOneOverTotalSumOfWeights;
            }
            else if (kItem.m_cPriority == m_cNextHighPriority)
            {
                kItem.m_fNormalizedWeight =
                    fOneMinusHighEaseSpinner * kItem.m_fWeight * kItem.m_fEaseSpinner * fOneOverTotalSumOfWeights;
            }
            else
            {
                kItem.m_fNormalizedWeight = 0.0f;
            }
        }
    }

    if (m_fWeightThreshold > 0.0f)
    {
        float fSumOfNormalizedWeights = 0.0f;
        for (uc = 0; uc < m_ucArraySize; uc++)
        {
            auto& kItem = m_pkInterpArray[uc];
            if (kItem.m_spControllerInterpolator.m_pObject && kItem.m_fNormalizedWeight != 0.0f)
            {
                if (kItem.m_fNormalizedWeight < m_fWeightThreshold)
                {
                    kItem.m_fNormalizedWeight = 0.0f;
                }
                fSumOfNormalizedWeights += kItem.m_fNormalizedWeight;
            }
        }

        if (fSumOfNormalizedWeights != 1.0f)
        {
            float fOneOverSumOfNormalizedWeights =
                (fSumOfNormalizedWeights > 0.0f) ? (1.0f / fSumOfNormalizedWeights) : 0.0f;

            for (uc = 0; uc < m_ucArraySize; uc++)
            {
                auto& kItem = m_pkInterpArray[uc];
                if (kItem.m_fNormalizedWeight != 0.0f)
                {
                    kItem.m_fNormalizedWeight = kItem.m_fNormalizedWeight * fOneOverSumOfNormalizedWeights;
                }
            }
        }
    }

    if ((m_uFlags & 2) != 0)
    {
        unsigned char ucHighIndex = 0xFF;
        float fHighest = -1.0f;
        for (uc = 0; uc < m_ucArraySize; uc++)
        {
            if (m_pkInterpArray[uc].m_fNormalizedWeight > fHighest)
            {
                ucHighIndex = uc;
                fHighest = m_pkInterpArray[uc].m_fNormalizedWeight;
            }
            m_pkInterpArray[uc].m_fNormalizedWeight = 0.0f;
        }

        m_pkInterpArray[ucHighIndex].m_fNormalizedWeight = 1.0f;
    }
}

const NiRTTI NiBlendInterpolator::ms_RTTI("NiBlendInterpolator", &NiInterpolator::ms_RTTI);

// @fnv 0x00a36960
const NiRTTI* NiBlendInterpolator::GetRTTI() const
{
    return &ms_RTTI;
}

struct InterpS
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual bool RegisterStreamables(NiStream& s);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void Collapse2();
};
struct ItemS
{
    InterpS* m_spControllerInterpolator;
    int a[5];
};
struct BlendInterpS : InterpS
{
    unsigned char pad4[8];
    unsigned char m_uiObjectFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char pad0f[5];
    ItemS* m_pInterpArray;
    InterpS* m_pSingleInterpolator;
};
// @fnv 0x00a36dc0
void __fastcall CollapseAllInterps(BlendInterpS* self, int)
{
    if (self->m_ucInterpCount == 1)
    {
        self->m_pSingleInterpolator->Collapse2();
        return;
    }
    for (unsigned char uc = 0; uc < self->m_ucArraySize; uc++)
    {
        ItemS* kItem = &self->m_pInterpArray[uc];
        if (kItem->m_spControllerInterpolator)
            kItem->m_spControllerInterpolator->Collapse2();
    }
}

// @fnv 0x00a36e10
void NiBlendInterpolator::SetActiveTimeRange(float start, float end)
{
    if (m_ucInterpCount == 1)
    {
        m_pkSingleInterpolator->SetActiveTimeRange(start, end);
        return;
    }
    for (unsigned index = 0; index < m_ucArraySize; ++index)
        if (auto* child = m_pkInterpArray[index].m_spControllerInterpolator.m_pObject)
            child->SetActiveTimeRange(start, end);
}

// @fnv 0x00a36f80
bool NiBlendInterpolator::RegisterStreamables(NiStream& stream)
{
    if (!NiObject::RegisterStreamables(stream))
        return false;
    if (!(m_uFlags & 1))
    {
        // Sparse unmanaged blends own their children. A child may already be registered.
        for (unsigned int i = 0; i < m_ucArraySize; ++i)
        {
            NiInterpolator* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject;
            if (child)
                child->RegisterStreamables(stream);
        }
    }
    return true;
}

// @fnv 0x00a36fd0
bool NiBlendInterpolator::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiBlendInterpolator*>(object);
    if (m_ucArraySize != other->m_ucArraySize)
        return false;
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        if (!m_pkInterpArray[i].IsEqual(other->m_pkInterpArray[i]))
            return false;
    if (m_uFlags != other->m_uFlags || m_fWeightThreshold != other->m_fWeightThreshold ||
        m_ucInterpCount != other->m_ucInterpCount || m_ucSingleIdx != other->m_ucSingleIdx)
        return false;

    // The PC checks the virtual comparison AND identity for the borrowed shortcut.
    if (m_pkSingleInterpolator && !m_pkSingleInterpolator->IsEqual(other->m_pkSingleInterpolator))
        return false;
    return m_pkSingleInterpolator == other->m_pkSingleInterpolator &&
           m_fSingleTime == other->m_fSingleTime && m_cHighPriority == other->m_cHighPriority &&
           m_cNextHighPriority == other->m_cNextHighPriority;
}

struct FUN_00a370a0_obj
{
    int field0;
};
// @fnv 0x00a370a0
// src: GUESS 0x00a370a0 (confidence: low)
FUN_00a370a0_obj* __fastcall Object_InitializeFields_00a370a0(FUN_00a370a0_obj* self, int)
{
    self->field0 = 0;
    return self;
}

// @fnv 0x00a36f10
bool NiBlendInterpolator__InterpArrayItem::IsEqual(const NiBlendInterpolator__InterpArrayItem& other) const
{
    auto* child = m_spControllerInterpolator.m_pObject;
    auto* peer = other.m_spControllerInterpolator.m_pObject;
    if ((child == nullptr) != (peer == nullptr) || (child && !child->IsEqual(peer)))
        return false;
    return m_fWeight == other.m_fWeight && m_fNormalizedWeight == other.m_fNormalizedWeight &&
           m_cPriority == other.m_cPriority && m_fEaseSpinner == other.m_fEaseSpinner;
}

// @fnv 0x00a378d0
// NiBlendInterpolator::InterpArrayItem::SaveBinary. Evaluation time is runtime-only.
void SaveBlendInterpolatorItem(const NiBlendInterpolator__InterpArrayItem& item, NiStream& stream)
{
    stream.SaveLinkID(item.m_spControllerInterpolator.m_pObject);
    FnvStartup::WriteStreamValue(stream, item.m_fWeight);
    FnvStartup::WriteStreamValue(stream, item.m_fNormalizedWeight);
    FnvStartup::WriteStreamValue(stream, item.m_cPriority);
    FnvStartup::WriteStreamValue(stream, item.m_fEaseSpinner);
}

// @fnv 0x00a377b0
// NiBlendInterpolator::InterpArrayItem::LoadBinary.
void LoadBlendInterpolatorItem(NiBlendInterpolator__InterpArrayItem& item, NiStream& stream)
{
    item.m_spControllerInterpolator = static_cast<NiInterpolator*>(stream.DeserializeObject());
    FnvStartup::ReadStreamValue(stream, item.m_fWeight);
    FnvStartup::ReadStreamValue(stream, item.m_fNormalizedWeight);
    if (stream.m_uiNifFileVersion < 0x0a01006e)
    {
        int priority;
        FnvStartup::ReadStreamValue(stream, priority);
        item.m_cPriority = priority == INT_MIN ? static_cast<char>(0x80) : static_cast<char>(priority);
    }
    else
        FnvStartup::ReadStreamValue(stream, item.m_cPriority);
    FnvStartup::ReadStreamValue(stream, item.m_fEaseSpinner);
}

// @fnv 0x00a38080
void NiBlendInterpolator::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiInterpolator::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("m_ucArraySize", m_ucArraySize));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("ms_ucArrayGrowBy", ms_ucArrayGrowBy));
    AppendViewerString(*strings, NiGetViewerString("ManagerControlled", (m_uFlags & 1) != 0));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fWeightThreshold", m_fWeightThreshold));
    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_cHighPriority", static_cast<signed char>(m_cHighPriority)));
    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("m_cNextHighPriority", static_cast<signed char>(m_cNextHighPriority)));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fHighSumOfWeights", m_fHighSumOfWeights));
    AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fNextHighSumOfWeights", m_fNextHighSumOfWeights));
    AppendViewerString(*strings, NiGetViewerString("m_bOnlyUseHighestWeight", (m_uFlags & 2) != 0));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("m_ucInterpCount", m_ucInterpCount));
    AppendViewerString(*strings, NiGetViewerString_00a7d410("m_ucSingleIdx", m_ucSingleIdx));

    for (unsigned i = 0; i < m_ucArraySize; ++i)
    {
        auto* child = m_pkInterpArray[i].m_spControllerInterpolator.m_pObject;
        if (!child || !NiBlendViewer::current)
            continue;
        auto* sequence = NiBlendViewer::current->FindSequenceForInterpolator(child, true);
        if (!sequence && NiBlendViewer::previous)
            sequence = NiBlendViewer::previous->FindSequenceForInterpolator(
                m_pkInterpArray[i].m_spControllerInterpolator.m_pObject, true);
        if (!sequence)
            continue;
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0("NiControllerSequence", sequence->m_kName.m_kHandle));
        const auto& item = m_pkInterpArray[i];
        AppendViewerString(*strings, NiGetViewerString_00a7d410("m_cPriority", static_cast<unsigned char>(item.m_cPriority)));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fWeight", item.m_fWeight));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fNormalizedWeight", item.m_fNormalizedWeight));
        AppendViewerString(*strings, NiGetViewerString_00a7d550("m_fEaseSpinner", item.m_fEaseSpinner));
        item.m_spControllerInterpolator.m_pObject->GetViewerStrings(strings);
    }
}

// @fnv 0x00a37ec0
// src: XBOX_PDB 0x00a37ec0
// pdb: NiBlendInterpolator::SaveBinary | NiBlendInterpolator.obj | retail, upstream name already matches, high
void NiBlendInterpolator::SaveBinary(NiStream& kStream)
{
    // PC 0x00a724d0 jumps directly to NiObject::SaveBinary.
    NiObject::SaveBinary(kStream);
    FnvStartup::WriteStreamValue(kStream, m_uFlags);
    FnvStartup::WriteStreamValue(kStream, m_ucArraySize);
    FnvStartup::WriteStreamValue(kStream, m_fWeightThreshold);
    if (m_uFlags & 1)
        return;

    FnvStartup::WriteStreamValue(kStream, m_ucInterpCount);
    FnvStartup::WriteStreamValue(kStream, m_ucSingleIdx);
    FnvStartup::WriteStreamValue(kStream, m_cHighPriority);
    FnvStartup::WriteStreamValue(kStream, m_cNextHighPriority);
    FnvStartup::WriteStreamValue(kStream, m_fSingleTime);
    FnvStartup::WriteStreamValue(kStream, m_fHighSumOfWeights);
    FnvStartup::WriteStreamValue(kStream, m_fNextHighSumOfWeights);
    FnvStartup::WriteStreamValue(kStream, m_fHighEaseSpinner);

    // The file preserves slot indices, including entries with a null link.
    for (unsigned char i = 0; i < m_ucArraySize; ++i)
        SaveBlendInterpolatorItem(m_pkInterpArray[i], kStream);
    kStream.SaveLinkID(m_pkSingleInterpolator);
}

// The engine replaces the global deallocation function with a sized variant;
// this is the routine the original's deleting destructor calls with the size
// of the object it is releasing.
void __cdecl operator delete(void* p, size_t n);

// Stand-in for NiBlendInterpolator (48 bytes, virtual destructor in vftable
// slot 0).  The real class is the engine's blend interpolator: it owns an
// array of interpolator entries and a single interpolator, and it carries a
// handful of flag bytes.
struct FUN_00a37670_NiBlendInterpolator
{
    virtual __declspec(noinline) ~FUN_00a37670_NiBlendInterpolator();
    static void operator delete(void* p, size_t n);
    int unk04;                      // NiObject
    float m_fLastTime;              // NiInterpolator
    unsigned char m_uiObjectFlags;         // +12
    unsigned char m_ucArraySize;    // +13
    unsigned char m_ucInterpCount;  // +14
    unsigned char m_ucSingleIdx;    // +15
    char m_cHighPriority;           // +16
    char m_cNextHighPriority;       // +17
    unsigned char unk18;
    unsigned char unk19;
    void* m_pInterpArray;             // +20
    void* m_pSingleInterpolator;      // +24
    float m_fWeightThreshold;         // +28
    float m_fSingleInterpolatorTime;  // +32
    float m_fHighSumOfWeights;        // +36
    float m_fNextHighSumOfWeights;    // +40
    float m_fTrailingValue;           // +44
};

// Clears m_pInterpArray and m_pSingleInterpolator, then sets m_ucInterpCount to zero.
// @fnv 0x00a37670
// pdb: NiBlendInterpolator::`scalar deleting destructor' | NiBlendInterpolator.obj | retail, object-file gap fill, high
FUN_00a37670_NiBlendInterpolator::~FUN_00a37670_NiBlendInterpolator()
{
    // The real destructor walks the interpolator array and releases every
    // interpolator it holds, then drops the single interpolator.
    m_pInterpArray = 0;
    m_pSingleInterpolator = 0;
    m_ucInterpCount = 0;
}

void FUN_00a37670_NiBlendInterpolator::operator delete(void* p, size_t n)
{
    ::operator delete(p, n);
}
