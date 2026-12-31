// 00A93C00: child revisions belong to the destination, not the source.
void NiSwitchNode::CopySwitchMembers(NiSwitchNode* target, CloningProcess& process)
{
    NiNode::CopyMemberData(target, process);
    target->m_usFlags = m_usFlags;
    target->m_iIndex = m_iIndex;
}

// 00A94500 / 00A94550
NiObject* NiSwitchNode::MakeClone(CloningProcess& process)
{
    auto* target = new NiSwitchNode;
    CopySwitchMembers(target, process);
    return target;
}

NiObject* __cdecl CreateSwitchNode()
{
    return new NiSwitchNode;
}

// 00A93EF0: mark before descending. An up-to-date child still needs culling.
void NiSwitchNode::OnVisible(NiCullingProcess& culler)
{
    const int index = m_iIndex;
    if (index < 0)
        return;
    auto* child = m_kChildren.m_pBase[index].m_pObject;
    if (!child)
        return;
    if (m_kChildRevID.m_pBase[index] != m_uiRevID)
    {
        m_kChildRevID.SetAt(index, m_uiRevID);
        NiUpdateData data;
        data.fTime = m_fSavedTime;
        data.pad1 = (m_usFlags >> 1) & 1;
        data.pad2 = data.pad3 = data.pad4 = data.pad5 = 0;
        child->UpdateDownwardPass(data, 0);
    }
    child->Cull(culler);
}
