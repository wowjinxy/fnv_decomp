static_assert(sizeof(NiSwitchNode) == 0xCC);
static_assert(offsetof(NiSwitchNode, m_fSavedTime) == 0xB4);
static_assert(offsetof(NiSwitchNode, m_uiRevID) == 0xB8);
static_assert(offsetof(NiSwitchNode, m_kChildRevID) == 0xBC);

namespace {
void ResetSwitchRevision(NiSwitchNode& node, unsigned index)
{
    node.m_uiRevID = 1;
    if (index >= 0xffffu)
        return; // Match the native child array's 16-bit capacity limit.
    auto& revisions = node.m_kChildRevID;
    if (index >= revisions.m_usMaxSize)
        revisions.SetSize(index + revisions.m_usGrowBy);
    revisions.SetAt(index, 0);
}

// A93CA0 and A93DD0 validate the current index after base removal and
// before handing off the removed reference to the caller.
void FinishSwitchDetach(NiSwitchNode& node, NiAVObject** out, const NiPointer<NiAVObject>& removed)
{
    if (node.m_iIndex >= 0 && (node.m_iIndex >= node.m_kChildren.m_usSize ||
        !node.m_kChildren.m_pBase[node.m_iIndex].m_pObject))
        node.m_iIndex = -1;
    if (out && *out != removed.m_pObject) {
        if (*out)
            (*out)->NiRefObject::DecRefCount();
        *out = removed.m_pObject;
        if (*out)
            (*out)->NiRefObject::IncRefCount();
    }
}
}

// @fnv 0x00a94440
void NiSwitchNode::AttachChildInAvailableSlot(NiAVObject* child, bool firstAvailable)
{
    NiNode::AttachChildInAvailableSlot(child, firstAvailable);
    // PC appends a revision even if the parent filled an earlier hole.
    ResetSwitchRevision(*this, m_kChildRevID.m_usSize);
}

// @fnv 0x00a944a0
void NiSwitchNode::ReplaceNthObject2(unsigned index, NiAVObject* child, NiAVObject** removed)
{
    ResetSwitchRevision(*this, index);
    NiNode::ReplaceNthObject2(index, child, removed);
}

// @fnv 0x00a93ca0
void NiSwitchNode::RemoveObject2(NiAVObject* child, NiAVObject** removed)
{
    m_uiRevID = 1;
    for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
        if (m_kChildren.m_pBase[i].m_pObject == child) {
            m_kChildRevID.RemoveAt(i);
            break;
        }
    NiPointer<NiAVObject> previous;
    NiNode::RemoveObject2(child, &previous.m_pObject);
    FinishSwitchDetach(*this, removed, previous);
}

// @fnv 0x00a93dd0
void NiSwitchNode::RemoveNthObject2(unsigned index, NiAVObject** removed)
{
    m_uiRevID = 1;
    if (index < m_kChildren.m_usSize)
        m_kChildRevID.RemoveAt(index);
    NiPointer<NiAVObject> previous;
    NiNode::RemoveNthObject2(index, &previous.m_pObject);
    FinishSwitchDetach(*this, removed, previous);
}
