// The PC out parameter is a NiPointer<NiAVObject>&. The native virtual
// declarations expose its one pointer field; replace its owned reference.
namespace {
void StoreRemovedChild(NiAVObject** out, NiAVObject* next)
{
    if (!out || *out == next)
        return;
    if (*out)
        (*out)->NiRefObject::DecRefCount();
    *out = next;
    if (next)
        next->NiRefObject::IncRefCount();
}

// A59D00: reparent through the old parent's virtual slot 58.
void AdoptChild(NiNode* owner, NiAVObject* child)
{
    if (child->m_pkParent)
        child->m_pkParent->RemoveObject(child);
    child->m_pkParent = owner;
}

// 4B0310: SetAt grows the logical size even when the new value is null.
void StoreChild(NiNode& owner, unsigned index, NiAVObject* child)
{
    auto& slots = owner.m_kChildren;
    if (index >= slots.m_usMaxSize)
        slots.SetSize(index + slots.m_usGrowBy);
    auto& slot = slots.m_pBase[index];
    if (slot.m_pObject != child) {
        if (slot.m_pObject)
            --slots.m_usESize;
        if (child)
            ++slots.m_usESize;
        slot = child;
    }
    if (index >= slots.m_usSize)
        slots.m_usSize = static_cast<unsigned short>(index + 1);
}
}

// A5ED10
void NiNode::AttachChildInAvailableSlot(NiAVObject* child, bool firstAvailable)
{
    if (!child)
        return;
    ChildPointer hold(child);
    AdoptChild(this, child);
    unsigned index = m_kChildren.m_usSize;
    if (firstAvailable)
        for (unsigned i = 0; i < index; ++i)
            if (!m_kChildren.m_pBase[i].m_pObject) {
                index = i;
                break;
            }
    if (index < 0xffffu)
        StoreChild(*this, index, child);
}

// A5EDC0 -> A5EBE0: insert, not replace. Shift existing slots backwards.
void NiNode::AddObjectAt(unsigned index, NiAVObject* child)
{
    if (!child || index >= 0xffffu || m_kChildren.m_usSize == 0xffffu)
        return;
    ChildPointer hold(child);
    AdoptChild(this, child);
    for (unsigned i = m_kChildren.m_usSize; i > index; --i)
        StoreChild(*this, i, m_kChildren.m_pBase[i - 1].m_pObject);
    StoreChild(*this, index, child);
}

// A5E780: do not call the derived indexed detach a second time.
void NiNode::RemoveObject2(NiAVObject* child, NiAVObject** removed)
{
    if (child)
        for (unsigned i = 0; i < m_kChildren.m_usSize; ++i)
            if (m_kChildren.m_pBase[i].m_pObject == child) {
                NiNode::RemoveNthObject2(i, removed);
                return;
            }
    StoreRemovedChild(removed, nullptr);
}

void NiNode::RemoveObject(NiAVObject* child)
{
    ChildPointer removed;
    RemoveObject2(child, &removed.m_pObject);
}

// A5E690 -> 869260: a hole does not shrink the array. Removing a
// present tail drops only that one slot, even if it follows a hole.
void NiNode::RemoveNthObject2(unsigned index, NiAVObject** removed)
{
    auto& slots = m_kChildren;
    ChildPointer hold;
    if (index < slots.m_usSize && slots.m_pBase[index].m_pObject) {
        hold = slots.m_pBase[index];
        hold.m_pObject->m_pkParent = nullptr;
        StoreChild(*this, index, nullptr);
        if (index + 1 == slots.m_usSize)
            --slots.m_usSize;
    }
    StoreRemovedChild(removed, hold.m_pObject);
}

void NiNode::RemoveNthObject(unsigned index)
{
    ChildPointer removed;
    RemoveNthObject2(index, &removed.m_pObject);
}

// A5EE30: retain the old object until the caller has its own reference.
void NiNode::ReplaceNthObject2(unsigned index, NiAVObject* child, NiAVObject** removed)
{
    if (index >= 0xffffu)
        return;
    ChildPointer previous;
    if (index < m_kChildren.m_usSize) {
        previous = m_kChildren.m_pBase[index];
        if (previous.m_pObject)
            previous.m_pObject->m_pkParent = nullptr;
    }
    ChildPointer hold(child);
    if (child)
        AdoptChild(this, child);
    StoreChild(*this, index, child);
    StoreRemovedChild(removed, previous.m_pObject);
}

void NiNode::ReplaceNthObject(unsigned index, NiAVObject* child)
{
    ChildPointer removed;
    ReplaceNthObject2(index, child, &removed.m_pObject);
}
