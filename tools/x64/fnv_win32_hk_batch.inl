#include "fnv_win32_hk_radix.h"

namespace fnv_sweep {
using Key = SweepSortKey;
using EndPoint = hkp3AxisSweep::EndPoint;

// Temporary buffers use the returned whole-element capacity, not the
// requested count. Locals are scoped to release in PC stack order.
template<class T>
struct Temp : hkArrayBase<T> {
    explicit Temp(int count, bool reserve = false) {
        auto& temp = hkMemoryRouter::getInstance().temp();
        if (reserve) {
            if (count) hkArrayUtil::_reserve(temp, this, count, sizeof(T));
        } else if (count) {
            int bytes = count * sizeof(T);
            this->m_data = static_cast<T*>(temp.bufAlloc(bytes));
            this->m_iCapacityState = bytes / int(sizeof(T));
            this->m_iElementCount = count;
        }
    }
    ~Temp() {
        if (this->m_iCapacityState >= 0)
            hkMemoryRouter::getInstance().temp().bufFree(this->m_data, this->getCapacity() * sizeof(T));
    }
    Temp(const Temp&) = delete;
    Temp& operator=(const Temp&) = delete;
};

static void resizeNodes(hkp3AxisSweep& sweep, int count) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int cap = sweep.nodeCapacity & 0x3fffffff;
    if (count > cap)
        hkArrayUtil::_reserve(heap, &sweep.m_kNodeCollection, count < 2*cap ? 2*cap : count, sizeof(Node));
    sweep.nodeCount = count;
}

static void sortNodes(Key* keys, int count, const Node* source, Node* sorted, Key* scratch) {
    for (int i = 0; i < 3; ++i) keys[count + i] = {0xffff, 0};
    sortSweepKeys(keys, (count + 3) & ~3, scratch);
    for (int i = 0; i < count; ++i) sorted[i] = source[keys[i].idx];
    sorted[count].m_usValue08 = 0xffff;
}

template<class Index>
static void gather(Node* out, const Node* nodes, int count, Index index) {
    Temp<Key> keys(count + 4), scratch(count + 4);
    for (int i = 0; i < count; ++i) {
        const auto id = static_cast<unsigned short>(index(i));
        keys[i] = {nodes[id].m_usValue08, id};
    }
    sortNodes(keys.m_data, count, nodes, out, scratch.m_data);
}
}

// @fnv 0x00d18400. Slot 6 is batch insertion, not a sequence of single
// insertions: candidates come from the original sweep before any merge.
void hkp3AxisSweep::UpdatePairs(const hkArrayBase<hkpBroadPhaseHandle*>& objects,
                                const hkArrayBase<hkAabb>& boxes,
                                hkArray<BroadPhaseCastCollector>& pairs) {
    using namespace fnv_sweep;
    if (boxes.m_iElementCount < 1) return;
    const int old = nodeCount, count = objects.m_iElementCount, edges = count * 2;
    Temp<EndPoint> x(edges), y(edges), z(edges);
    EndPoint* batch[] = {x.m_data, y.m_data, z.m_data};
    Temp<const Node*> hits(old, true);
    resizeNodes(*this, old + count);
    hkAabb combined;
    auto& low = combined.m_kMinimumCorner.m_vComponents;
    auto& high = combined.m_kMaximumCorner.m_vComponents;
    low = _mm_set1_ps(3.40282e38f);    // 0104DA48 = 7F7FFFEE
    high = _mm_set1_ps(-3.40282e38f);  // 0104E148 = FF7FFFEE
    for (int i = 0; i < count; ++i) {
        low = _mm_min_ps(low, boxes[i].m_kMinimumCorner.m_vComponents);
        high = _mm_max_ps(high, boxes[i].m_kMaximumCorner.m_vComponents);
        unsigned short lo[3], hi[3];
        quantizeSweepBox(*this, boxes[i], lo, hi, true);
        const auto id = static_cast<unsigned short>(old + i);
        nodes[old + i].unk0C = reinterpret_cast<unsigned>(objects[i]);
        objects[i]->m_id = old + i;
        for (int a = 0; a < 3; ++a) {
            batch[a][2*i] = {lo[a], id};
            batch[a][2*i + 1] = {hi[a], id};
        }
    }

    nodeCount = old;
    querySweep(*this, combined, [&](const Node& n) { hits.m_data[hits.m_iElementCount++] = &n; });
    resizeNodes(*this, old + count);
    for (auto* list : batch)
        if (edges > 1)
            hkAlgorithm_quickSortRecursive_class_hkp3AxisSweep_hkpBpEndPoint_class_hkAlgorithm_less_class_hkp3AxisSweep_hkpBpEndPoint(
                reinterpret_cast<unsigned*>(list), 0, edges - 1, 0);
    int split[3];
    for (int a = 0; a < 3; ++a)
        split[a] = m_kAxisEndPoints[a].insertTail(nodes, a, batch[a], edges);
    m_axis0.mergeBackward<0>(nodes, split[0], batch[0], edges);
    m_axis1.mergeBackward<1>(nodes, split[1], batch[1], edges);
    m_axis2.mergeBackward<2>(nodes, split[2], batch[2], edges);
    for (int i = 0; i < m_iMarkerCount; ++i) {
        auto& n = nodes[static_cast<FnvSweepMarker*>(unkD8)[i].node];
        n.m_usValue04 += edges;
        n.m_usValue06 += edges;
    }

    Temp<Node> added(count + 1);
    gather(added.m_data, nodes, count, [&](int i) { return old + i; });
    const int found = hits.m_iElementCount;
    Temp<Node> prior(found + 1);
    gather(prior.m_data, nodes, found, [&](int i) { return hits[i] - nodes; });
    collide1Axis(this, added.m_data, count, pairs);
    collide1Axis(added.m_data, count, prior.m_data, found, 0, pairs);
}
