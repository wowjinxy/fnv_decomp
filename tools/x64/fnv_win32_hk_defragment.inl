void __cdecl QuickSortByLowWord(unsigned int*, int, int, int);

// @fnv 0x00d15fc0. Slot 12 keeps node zero fixed. Sort by the index
// of the low X endpoint, not by the endpoint's quantized coordinate.
void hkp3AxisSweep::Defragment() {
    using namespace fnv_sweep;
    const int count = nodeCount;
    Temp<Node> prior(count);
    Temp<unsigned> keys(count);
    Temp<int> remap(count);
    for (int i = 0; i < count; ++i) {
        prior[i] = nodes[i];
        keys[i] = nodes[i].m_usValue08 | (static_cast<unsigned>(i) << 16);
    }
    if (count > 2) QuickSortByLowWord(keys.m_data + 1, 0, count - 2, 0);
    for (int i = 0; i < count; ++i) {
        const unsigned old = keys[i] >> 16;
        remap[old] = i;
        nodes[i] = prior[old];
    }
    for (int i = 1; i < count; ++i) {
        const unsigned tagged = nodes[i].unk0C;
        if (tagged & 1)
            reinterpret_cast<FnvSweepMarker*>(m_markerBase + (tagged & ~1u))->node = static_cast<unsigned short>(i);
        else
            reinterpret_cast<hkpBroadPhaseHandle*>(tagged)->m_id = i;
    }
    for (int i = 0; i < m_iMarkerCount; ++i) {
        auto& list = static_cast<FnvSweepMarker*>(unkD8)[i].overlaps;
        for (int j = list.m_iElementCount - 1; j >= 0; --j)
            list[j] = static_cast<unsigned short>(remap[list[j]]);
    }
    for (auto& axis : m_kAxisEndPoints) {
        auto* ep = reinterpret_cast<EndPoint*>(axis.m_data);
        for (int i = 0; i < axis.m_iElementCount; ++i)
            ep[i].m_usIndex = static_cast<unsigned short>(remap[ep[i].m_usIndex]);
    }
    for (int i = 1; i < count; ++i)
        _fixDeterministicOrderAfterNodeIdWasDecreased(static_cast<unsigned>(i));
}
