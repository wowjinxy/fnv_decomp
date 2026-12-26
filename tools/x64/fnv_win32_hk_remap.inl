// PC 011B37A4: byte offsets, not addresses. X, Y and Z share the table.
namespace fnv_sweep {
using Node = hkp3AxisSweep::Node;
constexpr int positions[] = {
    offsetof(Node, m_usValue08), offsetof(Node, m_usValue0A),
    offsetof(Node, m_usValue00), offsetof(Node, m_usValue04),
    offsetof(Node, m_usValue02), offsetof(Node, m_usValue06)
};
static_assert(positions[0] == 8 && positions[1] == 10 && positions[2] == 0 &&
              positions[3] == 4 && positions[4] == 2 && positions[5] == 6);
}

// @fnv 0x00d1a040 (X), 0x00d1a0e0 (Y), 0x00d1a180 (Z)
// The three bodies differ only in the offset pair used for node writes.
template<int AxisIndex>
void hkp3AxisSweep::Axis::removeBatch(Node* base, const hkArrayBase<int>& remap) {
    static_assert(AxisIndex >= 0 && AxisIndex < 3);
    auto* entries = reinterpret_cast<EndPoint*>(m_data);
    int kept = 0;
    for (int i = 0; i < m_iElementCount; ++i) {
        const auto ep = entries[i];
        const int id = remap[ep.m_usIndex];
        if (id < 0) continue;
        entries[kept] = {ep.m_uiFilterValue, static_cast<unsigned short>(id)};
        auto* node = reinterpret_cast<unsigned char*>(base + id);
        const auto pos = static_cast<unsigned short>(kept++);
        std::memcpy(node + fnv_sweep::positions[2 * AxisIndex + (ep.m_uiFilterValue & 1)], &pos, sizeof pos);
    }
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int cap = m_iCapacityState & 0x3fffffff;
    if (cap < kept)
        hkArrayUtil::_reserve(heap, this, kept < 2 * cap ? 2 * cap : kept, sizeof(EndPoint));
    m_iElementCount = kept;
}
