static void checkFixedUpload()
{
    namespace V = FnvVertexUpload;
    Packet<NiGeometryData> gp;
    Packet<NiGeometryBufferData> bp;
    Packet<NiGeometryGroup> owner;
    auto* data = gp.get();
    auto* packet = bp.get();
    *reinterpret_cast<void***>(data) = geoSlots;
    data->m_pkBuffData = packet;
    packet->m_pkOwnerGroup = owner.get();
    *reinterpret_cast<void***>(packet->m_pkOwnerGroup) = groupSlots;
    unsigned stride = 0;
    packet->m_uiRegisterStreamCount = 1;
    packet->m_puiVertexStrides = &stride;
    NiVBChip* chip = &replacement;
    NiVBChip* streams[] = { chip, nullptr };
    packet->m_ppkVertexBuffers = streams;
    assert(V::Ready(packet));
    packet->m_uiRegisterStreamCount = 2;
    assert(!V::Ready(packet));
    NiVBChip empty{};
    streams[1] = &empty;
    assert(!V::Ready(packet));
    streams[1] = chip;
    assert(V::Ready(packet));
    packet->m_uiRegisterStreamCount = 0;
    assert(!V::Ready(packet));
    packet->m_uiRegisterStreamCount = 1;
    packet->m_ppkVertexBuffers = &chip;
    float positions[] = {1,2,3,4,5,6}, normals[] = {-1,-2,-3,-4,-5,-6};
    float colors[] = {1,0,0,1, 0,1,0,0}, uv[] = {1,2,3,4};
    data->m_pkVertex = reinterpret_cast<NiPoint3*>(positions);
    auto pack = [&](unsigned dirty, char* dest) {
        return V::Pack(manager, data, nullptr, dirty, chip, dest);
    };
    const unsigned startLocks = locks;
    assert(pack(1, nullptr) == chip && !stride && locks == startLocks);
    data->m_usVertices = 2;
    V::Layout layout{};
    V::Describe(data, nullptr, layout);
    assert(layout.stride == 20 && layout.fvf == (D3DFVF_XYZ | D3DFVF_TEX1));
    currentFVF = layout.fvf;
    // D3DLOCK_DISCARD intentionally skips the read-back into staging.
    chip->m_uiLockFlags = 0;
    memset(storage, 0xaa, sizeof storage);
    assert(pack(1, nullptr) == chip && stride == 20);
    assert(locks == startLocks + 1 && unlocks == locks && !lastFlags);
    assert(!memcmp(storage+8, positions, 12) && !memcmp(storage+28, positions+3, 12));
    assert(storage[7] == 0xaa && storage[20] == 0xaa && storage[40] == 0xaa);

    chip->m_uiLockFlags = D3DLOCK_DISCARD;
    rejectUpload = true;
    assert(!pack(1, nullptr) && unlocks == locks);
    rejectUpload = false;
    currentFVF = 0;
    const unsigned before = allocations;
    assert(pack(0, nullptr) == chip && allocations == before+1 && releases == allocations);
    data->m_usDataFlags = 1;
    BSStageState::maxBlendStages = 0;
    V::Describe(data, nullptr, layout);
    assert(layout.stride == 12 && layout.fvf == D3DFVF_XYZ);
    BSStageState::maxBlendStages = 2;
    data->m_pkTexture = reinterpret_cast<NiPoint2*>(uv);
    data->m_pkColor = reinterpret_cast<NiColorA*>(colors);
    data->m_pkNormal = reinterpret_cast<NiPoint3*>(normals);
    alignas(float) char out[100];
    memset(out, 0x7b, sizeof out);
    assert(pack(14, out) == chip && stride == 36 && out[0] == 0x7b);
    assert(!memcmp(out+12, normals, 12) && !memcmp(out+28, uv, 8));
    unsigned argb;
    memcpy(&argb, out+24, 4);
    assert(argb == 0xffff0000);
    Packet<FnvPartition> pp;
    auto* part = pp.get();
    part->m_pkBuffData = packet;
    part->m_usVertices = 2;
    unsigned short order[] = {1,0};
    part->m_pusVertexMap = order;
    float weights[8];
    part->m_pfWeights = weights;
    for (unsigned n = 1; n <= 4; ++n) {
        part->m_usBones = static_cast<unsigned short>(n);
        for (unsigned i = 0; i < 2*n; ++i)
            weights[i] = 1.f / n;
        memset(out, 0x7b, sizeof out);
        assert(V::PackSkinned(manager, data, nullptr, part, 15, chip, out) == chip);
        assert(stride == 48 && !memcmp(out, positions+3, 12) && !memcmp(out+48, positions, 12));
        assert(!memcmp(out+24, normals+3, 12) && !memcmp(out+40, uv+2, 8));
        memcpy(&argb, out+36, 4);
        assert(argb == 0x0000ff00 && out[96] == 0x7b);
        const unsigned size = n < 3 ? 4 : 12;
        assert(!memcmp(out+12, weights, size) && !memcmp(out+60, weights+n, size));
        if (n < 3)
            assert(out[16] == 0x7b && out[23] == 0x7b);
    }
    assert(locks == startLocks+3 && locks == unlocks && lastFlags == D3DLOCK_DISCARD);
}
