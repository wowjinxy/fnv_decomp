// @fnv 0x00411b00
LockExtraData::LockExtraData()
{
    m_uiLockState = 0;
    pKey = nullptr;
    cFlags = 0;
    m_uiLockValue = 0;
    m_uiLockDifficulty = 0;
}

// @fnv 0x00419050
ExtraLock* ExtraDataList::SetLockData(LockExtraData* payload)
{
    auto* record = static_cast<ExtraLock*>(GetExtraData(0x2a));
    if (record)
    {
        ::operator delete(record->pLock);
        record->pLock = payload;
    }
    else
    {
        record = new ExtraLock(payload);
        AddExtra(record);
    }
    return record;
}
