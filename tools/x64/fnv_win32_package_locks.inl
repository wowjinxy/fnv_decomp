// @fnv 0x005690a0
LockExtraData* TESObjectREFR::TESObjectREFR_AddLock()
{
    // A linked door's payload is never reused for a new local lock.
    auto* own = m_Extra.GetLock();
    if (!own)
    {
        own = new LockExtraData;
        m_Extra.SetLockData(own);
    }
    return own;
}

// @fnv 0x00569160
LockExtraData* TESObjectREFR::GetLock()
{
    if (auto* own = m_Extra.GetLock())
        return own;
    auto* tp = GetTeleport();
    return tp && tp->m_pLinkedDoorReference ? tp->m_pLinkedDoorReference->m_Extra.GetLock() : nullptr;
}

// @fnv 0x005691f0
ExtraLock* TESObjectREFR::FindExtraLock()
{
    // Unlike GetLock, this searches for the record, even if its payload is null,
    // and follows successive links, not just the adjacent door.
    if (auto* entry = static_cast<const TESObjectREFR*>(this)->GetExtraData(0x2a))
        return static_cast<ExtraLock*>(entry);
    auto* tp = GetTeleport();
    return tp && tp->m_pLinkedDoorReference ? tp->m_pLinkedDoorReference->FindExtraLock() : nullptr;
}

// @fnv 0x005789b0
void TESObjectREFR::TESObjectREFR_AddLockChange()
{
    if (m_Extra.GetLock())
        MarkAsModified(0x1000);
    else if (auto* tp = GetTeleport())
    {
        if (tp->m_pLinkedDoorReference && tp->m_pLinkedDoorReference->m_Extra.GetLock())
            tp->m_pLinkedDoorReference->MarkAsModified(0x1000);
    }
}

// @fnv 0x00569250
void TESObjectREFR::Lock()
{
    if (auto* record = FindExtraLock())
    {
        record->Lock();
        TESObjectREFR_AddLockChange();
    }
}

// @fnv 0x005692a0
void TESObjectREFR::Unlock()
{
    if (auto* record = FindExtraLock())
    {
        record->Unlock();
        TESObjectREFR_AddLockChange();
    }
}
