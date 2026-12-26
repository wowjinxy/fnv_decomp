int __cdecl Object_ComputeValue_00d32ac0(int, int);

// DCD950. Never follow the old addresses embedded in the copied sectors.
// Construct empty arrays there and relocate the saved children into them.
int __cdecl hkpSaveContactPointsUtil_deserialize1nTrack(
    const hkpSerializedTrack1nInfo* track, DCD6A0Context** input, hkArray<hkpAgent1nSector*>* out)
{
    const auto& sectors = track->m_sectors;
    out->reserve(sectors.getSize());
    out->m_iElementCount = sectors.getSize();
    for (int i = 0; i < sectors.getSize(); ++i) {
        auto* copy = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ContactSector));
        out->m_data[i] = static_cast<hkpAgent1nSector*>(copy);
        std::memcpy(copy, sectors.m_data[i], sizeof(ContactSector));
    }
    const auto& children = track->m_subTracks;
    for (int i = 0; i < children.getSize(); ++i) {
        auto* child = children.m_data[i];
        auto* sector = reinterpret_cast<ContactSector*>(out->m_data[child->sectorIndex]);
        auto* nested = ::new(sector->data + child->offsetInSector) hkArray<hkpAgent1nSector*>;
        if (hkpSaveContactPointsUtil_deserialize1nTrack(child, input, nested) == 1)
            return 1;
    }
    return 0;
}

// DCDE10: the live command and dispatcher decide whether the saved payload fits.
int __cdecl hkpSaveContactPointsUtil_deserializeEntry(
    const hkpSerializedAgentNnEntry* saved, int type, const hkpSerializedTrack1nInfo* track,
    DCD6A0Context** input, unsigned char* live)
{
    if (live[0] != 2 && live[0] != 4)
        return 1;
    auto* payload = live + (live[0] == 2 ? 32 : 48);
    AgentKey key{reinterpret_cast<void*>((*input)->m_entries[live[1]].m_key)};
    if (hkpSaveContactPointsUtil_getSerializedAgentType(key) != type || type < 1 || type > 9)
        return 1;
    std::memcpy(live + 24, saved->m_nnEntryData + 24, 104);
    if (type <= 5) {
        live[2] = saved->m_nnEntryData[2];
        live[3] = saved->m_nnEntryData[3];
        if (type != 5 || (payload[11] & 32))
            return 0;
        payload = reinterpret_cast<unsigned char*>(Object_ComputeValue_00d32ac0(
            reinterpret_cast<int>(live), reinterpret_cast<int>(payload)));
    }
    auto* dest = ::new(payload) hkArray<hkpAgent1nSector*>;
    return hkpSaveContactPointsUtil_deserialize1nTrack(track, input, dest);
}
