// E94C20. A zero FVF uses a stride key; software processing has its own pool.
NiVBChip* NiStaticGeometryGroup::CreateChip(NiGeometryBufferData* data, unsigned stream)
{
    unsigned stride = stream < data->m_uiRegisterStreamCount ? data->m_puiVertexStrides[stream] : 0;
    unsigned key = data->m_uiGroupIndex ? data->m_uiGroupIndex : stride | 0x80000000u;
    unsigned flags = 0;
    if (data->m_bIsInitialized) {
        key |= 0x40000000;
        flags = 0x80000000;
    }
    NiVBSet* set = nullptr;
    if (!m_kSets.GetAt(key, set) || !set) {
        set = NiVBSet::Create(0x10000, m_pkD3DDevice, key, flags, 0);
        m_kSets.SetAt(key, set);
    }
    auto* chip = set->AllocateChip(data->m_uiVertexDataSize * stride, data->m_uiRegisterStreamCount > 1);
    data->m_uiBufferSize = chip->m_uiOffset / stride;
    return chip;
}

// E94770. A static chip belongs to its block, not to the geometry buffer.
void NiStaticGeometryGroup::ReleaseChip(NiGeometryBufferData* data, unsigned stream)
{
    if (stream >= data->m_uiRegisterStreamCount)
        return;
    auto* chip = data->m_ppkVertexBuffers[stream];
    if (!chip)
        return;
    if (chip->m_pkVB) {
        auto* block = chip->m_pkBlock;
        block->m_pkSet->FreeChip(block->m_uiIndex, chip->m_uiIndex);
    }
    if (stream < data->m_uiRegisterStreamCount)
        data->m_ppkVertexBuffers[stream] = nullptr;
}
