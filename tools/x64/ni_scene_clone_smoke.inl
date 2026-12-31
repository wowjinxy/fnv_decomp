// Dispatch through the base interface, including a sparse two-level tree.
void checkSceneClones()
{
    const auto live = NiRefObject::ms_lObjectCount;
    {
        CloneTestTable map;
        CloningProcess ctx{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> base(new NiAVObject);
        const auto refs = base->GetRefCount();
        assert(base->MakeClone(ctx) == base.m_pObject);
        assert(!map.assigned && base->GetRefCount() == refs);

        NiPointer<NiObject> owner(new NiNode(3));
        auto* root = static_cast<NiNode*>(owner.m_pObject);
        auto* child = new NiNode(0);
        root->ReplaceNthObject(2, child);
        NiPointer<NiObject> dest(owner->MakeClone(ctx));
        assert(dest->GetRTTI() == &NiNode::ms_kRTTI && dest.m_pObject != root);
        auto* copy = static_cast<NiNode*>(dest.m_pObject);
        auto& slots = copy->m_kChildren;
        assert(slots.m_usSize == 3 && slots.m_usESize == 1 && slots.m_usGrowBy == 1);
        assert(!slots.m_pBase[0].m_pObject && !slots.m_pBase[1].m_pObject);
        auto* other = slots.m_pBase[2].m_pObject;
        assert(other && other != child && other->m_pkParent == copy && child->m_pkParent == root);
        assert(other->GetRefCount() == 1 && child->GetRefCount() == 1);
        assert(map.assigned == 2 && map.entries[0].m_val == copy && map.entries[1].m_val == other);
    }
    assert(live == NiRefObject::ms_lObjectCount);
    {
        CloneTestTable map;
        CloningProcess ctx{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> owner(new BSFadeNode);
        auto* src = static_cast<BSFadeNode*>(owner.m_pObject);
        src->fNearDistSqr = 25.f;
        src->fFarDistSqr = 144.f;
        src->eMultType = 7;
        src->m_uFlags = 0x3c004;
        src->fLastFade = src->fCurrentFade = src->fBoundRadius = src->fTimeSinceUpdate = 0.5f;
        src->pUserData = &map;
        NiPointer<NiObject> dest(owner->MakeClone(ctx));
        assert(dest.m_pObject != src && dest->GetRTTI() == src->GetRTTI());
        auto* copy = static_cast<BSFadeNode*>(dest.m_pObject);
        assert(map.assigned == 1 && map.entries[0].m_val == copy);
        assert(copy->fNearDistSqr == 25.f && copy->fFarDistSqr == 144.f && copy->eMultType == 7);
        assert(copy->m_uFlags == 0x90004 && src->m_uFlags == 0x3c004);
        assert(!copy->fLastFade && !copy->fCurrentFade && !copy->fBoundRadius);
        assert(!copy->fTimeSinceUpdate && !copy->pUserData && src->pUserData == &map);
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 scene clone: identity, sparse children, fade copy and ownership passed");
}
