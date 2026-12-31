// @fnv 0x00b5aa40
// The slot count includes holes. This lookup never acquires a reference.
NiAVObject* NiSwitchNode::GetActiveChild() const
{
    static_assert(offsetof(NiSwitchNode, m_iIndex) == 0xB0);
    static_assert(offsetof(NiNode, m_kChildren) == 0x9C);
    if (m_iIndex < 0 || m_iIndex >= m_kChildren.m_usSize)
        return nullptr;
    return m_kChildren.m_pBase[m_iIndex].m_pObject;
}
