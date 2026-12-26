// @fnv 0x00d193e0. PC requires a nonempty list of distinct live handles.
void hkp3AxisSweep::RemoveObjectBatch(const hkArrayBase<hkpBroadPhaseHandle*>& objects,
                                      hkArray<BroadPhaseCastCollector>& pairs) {
    using namespace fnv_sweep;
    const int count = objects.m_iElementCount, total = nodeCount;
    Temp<Node> removed(count + 1);
    Node bounds = nodes[objects[0]->m_id];
    unsigned dead = 0;
    const auto tag = reinterpret_cast<unsigned>(&dead);
    {
        Temp<Key> keys(count + 4);
        for (int i = 0; i < count; ++i) {
            const auto id = objects[i]->m_id;
            const auto& n = nodes[id];
            keys[i] = {n.m_usValue08, static_cast<unsigned short>(id)};
            if (n.m_usValue00 < bounds.m_usValue00) bounds.m_usValue00 = n.m_usValue00;
            if (n.m_usValue02 < bounds.m_usValue02) bounds.m_usValue02 = n.m_usValue02;
            if (n.m_usValue08 < bounds.m_usValue08) bounds.m_usValue08 = n.m_usValue08;
            if (n.m_usValue04 > bounds.m_usValue04) bounds.m_usValue04 = n.m_usValue04;
            if (n.m_usValue06 > bounds.m_usValue06) bounds.m_usValue06 = n.m_usValue06;
            if (n.m_usValue0A > bounds.m_usValue0A) bounds.m_usValue0A = n.m_usValue0A;
        }
        Temp<Key> scratch(count + 4);
        sortNodes(keys.m_data, count, nodes, removed.m_data, scratch.m_data);
        for (int i = 0; i < count; ++i) {
            auto& n = nodes[keys[i].idx];
            reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C)->m_id = 0;
            n.unk0C = tag;
        }
    }

    Temp<unsigned> moved(m_iMarkerCount + count, true);
    Temp<int> remap(total);
    Temp<Key> candidates(total - count + 4);
    int hits = 0, last = total - 1;
    remap[0] = 0;
    for (int i = 1; i <= last; ) {
        if (nodes[last].unk0C == tag) {
            remap[last--] = -1;
            continue;
        }
        const int id = i++;
        auto& n = nodes[id];
        if (n.unk0C == tag) {
            n = nodes[last];
            remap[last--] = id;
            remap[id] = -1;
            moved[moved.m_iElementCount++] = id;
            if (n.unk0C & 1) {
                reinterpret_cast<FnvSweepMarker*>(m_markerBase + (n.unk0C & ~1u))->node = id;
                continue;
            }
            reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C)->m_id = id;
        } else {
            remap[id] = id;
        }
        // D19999: packed Y/Z subtraction followed by the individual
        // 16-bit sign tests on X and Y, before renumbering endpoints.
        if (!sweepOverlapsYZ(n, bounds)) continue;
        const int sign = (n.m_usValue04 - bounds.m_usValue00) | (bounds.m_usValue04 - n.m_usValue00) |
                         (n.m_usValue0A - bounds.m_usValue08) | (bounds.m_usValue0A - n.m_usValue08);
        if (!(sign & 0x8000))
            candidates[hits++] = {n.m_usValue08, static_cast<unsigned short>(id)};
    }
    resizeNodes(*this, last + 1);
    Temp<Node> prior(hits + 1);
    {
        Temp<Key> scratch(hits + 4);
        sortNodes(candidates.m_data, hits, nodes, prior.m_data, scratch.m_data);
    }
    collide1Axis(this, removed.m_data, count, pairs);
    collide1Axis(removed.m_data, count, prior.m_data, hits, 1, pairs);

    m_axis0.removeBatch<0>(nodes, remap);
    m_axis1.removeBatch<1>(nodes, remap);
    m_axis2.removeBatch<2>(nodes, remap);
    for (int i = 0; i < m_iMarkerCount; ++i) {
        auto& marker = static_cast<FnvSweepMarker*>(unkD8)[i];
        auto& n = nodes[marker.node];
        n.m_usValue04 -= 2 * count;
        n.m_usValue06 -= 2 * count;
        auto& list = marker.overlaps;
        int kept = 0;
        for (int j = 0; j < list.m_iElementCount; ++j) {
            const int id = remap[list[j]];
            if (id >= 0) list[kept++] = static_cast<unsigned short>(id);
        }
        auto& heap = hkMemoryRouter::getInstance().heap();
        const int cap = list.getCapacity();
        if (kept > cap)
            hkArrayUtil::_reserve(heap, &list, kept < 2*cap ? 2*cap : kept, sizeof(unsigned short));
        list.m_iElementCount = kept;
    }
    for (int i = 0; i < moved.m_iElementCount; ++i)
        _fixDeterministicOrderAfterNodeIdWasDecreased(moved[i]);
}
