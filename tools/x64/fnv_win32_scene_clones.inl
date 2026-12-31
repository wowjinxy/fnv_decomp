// Slot 18. The PC creates a plain node even for subclasses which inherit
// A5EFA0. CopyMemberData registers the new object before cloning children.
static_assert(sizeof(NiNode) == 0xac);
static_assert(sizeof(BSFadeNode) == 0xe4);
static_assert(offsetof(BSFadeNode, fNearDistSqr) == 0xac);
static_assert(offsetof(BSFadeNode, fFarDistSqr) == 0xb0);
static_assert(offsetof(BSFadeNode, eMultType) == 0xc4);

// @fnv 0x00a5efa0
NiObject* NiNode::MakeClone(CloningProcess& process)
{
    auto* copy = new NiNode(0);
    CopyMemberData(copy, process);
    return copy;
}

// @fnv 0x00b4e3f0
NiObject* BSFadeNode::MakeClone(CloningProcess& process)
{
    auto* copy = new BSFadeNode;
    NiNode::CopyMemberData(copy, process);
    copy->m_uFlags &= ~0x2c000u;
    copy->fNearDistSqr = fNearDistSqr;
    copy->fFarDistSqr = fFarDistSqr;
    copy->eMultType = eMultType;
    return copy;
}
