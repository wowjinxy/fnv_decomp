// StageSet is the pass prefix used by the shared E802B0 implementation.
// Only its temporary argument is a StagePtr. The array elements are the
// NiPointer<BeamStage> objects allocated and destroyed by PassStageArray.
static_assert(sizeof(StageSet) == offsetof(NiD3DPass, m_pkRenderStateGroup));
static_assert(offsetof(StageSet, m_uiCurrentStage) == offsetof(NiD3DPass, m_uiCurrentStage));
static_assert(offsetof(StageSet, m_uiStageCount) == offsetof(NiD3DPass, m_uiStageCount));
static_assert(offsetof(StageSet, m_uiTexturesPerPass) == offsetof(NiD3DPass, m_uiTexturesPerPass));
static_assert(offsetof(StageSet, m_kStages) == offsetof(NiD3DPass, m_kStages));
static_assert(sizeof(StageArray) == sizeof(PassStageArray));
static_assert(offsetof(StageArray, m_pBase) == offsetof(PassStageArray, m_pBase));
static_assert(offsetof(StageArray, m_usGrowBy) == offsetof(PassStageArray, m_usGrowBy));
static_assert(sizeof(StagePtr) == sizeof(NiPointer<BeamStage>));

int NiD3DPass::SetStage(unsigned index, StageReturn* stage)
{
    return reinterpret_cast<StageSet*>(this)->NiD3DPass_SetStage(index, stage);
}

// E7FB80: size includes holes. Only transitions across empty change ESize.
void StageArray::Set(unsigned index, const StagePtr& value) throw()
{
    static const StagePtr empty(nullptr);
    auto& slot = reinterpret_cast<NiPointer<BeamStage>*>(m_pBase)[index];
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (value.m_p != empty.m_p)
            ++m_usESize;
    }
    else if (slot.m_pObject == empty.m_p && value.m_p != empty.m_p)
        ++m_usESize;
    else if (slot.m_pObject != empty.m_p && value.m_p == empty.m_p)
        --m_usESize;

    if (slot.m_pObject != value.m_p)
    {
        ReleasePassReference(slot);
        slot.m_pObject = value.m_p;
        if (slot.m_pObject)
            ++slot.m_pObject->m_uiRefCount;
    }
}

// E7FD20: release the truncated suffix first. Retain each surviving stage
// in the new allocation before E7FCD0 runs the old array's destructors.
void StageArray::NiD3DPass_SetAtGrow(unsigned size) throw()
{
    if (size == m_usMaxSize)
        return;
    auto* old = reinterpret_cast<NiPointer<BeamStage>*>(m_pBase);
    if (size < m_usSize)
    {
        for (unsigned i = size; i < m_usSize; ++i)
        {
            if (!old[i].m_pObject)
                continue;
            ReleasePassReference(old[i]);
            --m_usESize;
        }
        m_usSize = static_cast<unsigned short>(size);
    }

    m_usMaxSize = static_cast<unsigned short>(size);
    auto* slots = size ? new NiPointer<BeamStage>[m_usMaxSize] : nullptr;
    m_pBase = reinterpret_cast<StagePtr*>(slots);
    for (unsigned i = 0; i < m_usSize; ++i)
    {
        slots[i].m_pObject = old[i].m_pObject;
        if (slots[i].m_pObject)
            ++slots[i].m_pObject->m_uiRefCount;
    }
    FreePointerArray(old);
}
