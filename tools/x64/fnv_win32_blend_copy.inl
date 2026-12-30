// A37510 and A37690. Copying a blend clones its children unless managed;
// growing it copies the references, including the spare array slots.
void NiBlendInterpolator::CopyMembers(NiBlendInterpolator* dest, CloningProcess& process)
{
    NiObject::CopyMemberData(dest, process);
    dest->m_uFlags = m_uFlags;
    dest->m_ucArraySize = m_ucArraySize;
    dest->m_pkInterpArray = new NiBlendInterpolator__InterpArrayItem[m_ucArraySize];
    dest->m_fWeightThreshold = m_fWeightThreshold;
    if (m_uFlags & 1)
        return;
    for (unsigned i = 0; i < m_ucArraySize; ++i)
    {
        auto& source = m_pkInterpArray[i];
        auto& item = dest->m_pkInterpArray[i];
        if (auto* child = source.m_spControllerInterpolator.m_pObject)
            item.m_spControllerInterpolator = static_cast<NiInterpolator*>(child->MakeClone(process));
        item.m_fWeight = source.m_fWeight;
        item.m_fNormalizedWeight = source.m_fNormalizedWeight;
        item.m_cPriority = source.m_cPriority;
        item.m_fEaseSpinner = source.m_fEaseSpinner;
        item.m_fLastEvaluationTime = source.m_fLastEvaluationTime;
    }
    dest->m_ucInterpCount = m_ucInterpCount;
    dest->m_ucSingleIdx = m_ucSingleIdx;
    dest->m_fSingleTime = m_fSingleTime;
    dest->m_cHighPriority = m_cHighPriority;
    dest->m_cNextHighPriority = m_cNextHighPriority;
    // ProcessClone fixes the borrowed single-item pointer in the second pass.
}

bool NiBlendInterpolator::GrowInterpolatorArray()
{
    if (!ms_ucArrayGrowBy)
        return false;
    unsigned char size = static_cast<unsigned char>(m_ucArraySize + ms_ucArrayGrowBy);
    if (size < 4)
        size = 4;
    auto* items = new NiBlendInterpolator__InterpArrayItem[size];
    for (unsigned i = 0; i < m_ucArraySize; ++i)
        items[i] = m_pkInterpArray[i];
    delete[] m_pkInterpArray;
    m_pkInterpArray = items;
    m_ucArraySize = size;
    return true;
}
