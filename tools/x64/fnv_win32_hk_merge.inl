namespace fnv_sweep {
inline void recordPosition(Node* nodes, int axis, hkp3AxisSweep::EndPoint ep, int index) {
    const auto pos = static_cast<unsigned short>(index);
    auto* node = reinterpret_cast<unsigned char*>(nodes + ep.m_usIndex);
    std::memcpy(node + positions[2 * axis + (ep.m_uiFilterValue & 1)], &pos, sizeof pos);
}
}

// @fnv 0x00d11e80. The sorted input is nonempty. Move the upper sentinel
// unconditionally, even when the largest new endpoint has the same key.
int hkp3AxisSweep::Axis::insertTail(Node* nodes, int axis, const EndPoint* batch, int count) {
    int old = m_iElementCount;
    int out = old + count;
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int cap = m_iCapacityState & 0x3fffffff;
    if (cap < out)
        hkArrayUtil::_reserve(heap, this, out < 2 * cap ? 2 * cap : out, sizeof(EndPoint));
    m_iElementCount = out;
    auto* entries = reinterpret_cast<EndPoint*>(m_data);
    const auto last = batch[count - 1].m_uiFilterValue;
    do {
        entries[--out] = entries[--old];
        fnv_sweep::recordPosition(nodes, axis, entries[out], out);
    } while (entries[old - 1].m_uiFilterValue > last);
    return out;
}

// @fnv 0x00d19d90 (X), 0x00d19e40 (Y), 0x00d19ef0 (Z).
// Fill backwards. Equal keys take the new endpoint first, so the older
// node sorts before it. The unshifted prefix already has correct indices.
template<int A>
void hkp3AxisSweep::Axis::mergeBackward(Node* nodes, int out, const EndPoint* batch, int count) {
    static_assert(A >= 0 && A < 3);
    auto* entries = reinterpret_cast<EndPoint*>(m_data);
    int old = out - count;
    while (count) {
        const auto ep = entries[old - 1].m_uiFilterValue > batch[count - 1].m_uiFilterValue
            ? entries[--old] : batch[--count];
        entries[--out] = ep;
        fnv_sweep::recordPosition(nodes, A, ep, out);
    }
}

template void hkp3AxisSweep::Axis::mergeBackward<0>(Node*, int, const EndPoint*, int);
template void hkp3AxisSweep::Axis::mergeBackward<1>(Node*, int, const EndPoint*, int);
template void hkp3AxisSweep::Axis::mergeBackward<2>(Node*, int, const EndPoint*, int);
