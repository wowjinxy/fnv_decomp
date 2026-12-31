static_assert(offsetof(NiLODNode, m_bLODActive) == 0xd0);
int DAT_011abdf4 = -1; // Global LOD override; negative selects the camera result.

// 00A996A0 and 00A99710 both start at level zero with LOD enabled.
NiLODNode::NiLODNode() : m_bLODActive(true)
{
    m_iIndex = 0;
}

NiObject* __cdecl NiLODNode_CreateObject()
{
    return new NiLODNode;
}

// 00A99390: the LOD data is independently duplicated, not shared.
NiObject* NiLODNode::MakeClone(CloningProcess& process)
{
    auto* target = new NiLODNode;
    CopySwitchMembers(target, process);
    if (auto* data = m_spLODData.m_pObject)
        target->m_spLODData = data->Duplicate();
    return target;
}

// 00A99140: only a freshly computed level gets the sparse-child fallback.
void NiLODNode::OnVisible(NiCullingProcess& culler)
{
    if (m_bLODActive && m_spLODData.m_pObject)
    {
        m_iIndex = m_spLODData.m_pObject->GetLODLevel(culler.m_pkCamera, this);
        if (DAT_011abdf4 >= 0)
            m_iIndex = m_spLODData.m_pObject->GetLODIndex(DAT_011abdf4);
        while (m_iIndex >= 0 && (m_iIndex >= m_kChildren.m_usSize ||
                                !m_kChildren.m_pBase[m_iIndex].m_pObject))
            --m_iIndex;
    }
    NiSwitchNode::OnVisible(culler);
}
