// @fnv 0x0047ebf0: the base list skips empty entries and ignores rank.
bool TESActorBaseData::HasFaction(TESFaction* faction)
{
    for (auto* node = &listFactions; node; node = node->m_pkNext)
        if (node->m_item && node->m_item->pFaction == faction)
            return true;
    return false;
}

// @fnv 0x00437080: extras terminate at the first null item.
bool ExtraFactionChanges::HasMatchingValue(TESFaction* faction)
{
    for (auto* node = m_pFactionChanges; node && node->m_item; node = node->m_pkNext)
        if (node->m_item->pFaction == faction && static_cast<signed char>(node->m_item->m_ucRank) == -1)
            return true;
    return false;
}

// @fnv 0x00437010
bool ExtraFactionChanges::HasActiveRank(TESFaction* faction)
{
    for (auto* node = m_pFactionChanges; node && node->m_item; node = node->m_pkNext)
        if (node->m_item->pFaction == faction && static_cast<signed char>(node->m_item->m_ucRank) >= 0)
            return true;
    return false;
}
