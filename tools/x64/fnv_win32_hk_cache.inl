#include "hkpCollidable.h"

static_assert(offsetof(hkpCollidable, m_broadPhaseHandle) == 0x14);
static_assert(offsetof(hkpTypedBroadPhaseHandle, pad0) == 0);
static_assert(offsetof(hkMemoryRouter, m_stack) == 0 && offsetof(hkStackMemory, m_next) == 0);

void __cdecl hkAlgorithm_quickSortRecursive_class_hkp3AxisSweep_hkpBpEndPoint_class_hkAlgorithm_less_class_hkp3AxisSweep_hkpBpEndPoint(
    unsigned*, int, int, int);

// @fnv 0x00d13950
static void writeSweepCache(const hkp3AxisSweep& sweep, const hkp3AxisSweep::Node* const* input,
                            int count, hkpBroadPhaseAabbCache* output) {
    using Axis = hkArrayBase<unsigned>;
    static_assert(sizeof(Axis) == 12);
    auto* axes = reinterpret_cast<Axis*>(output);
    auto* storage = reinterpret_cast<unsigned*>(axes + 3);
    const int capacity = 2 * count + 2;
    for (int a = 0; a < 3; ++a) {
        auto* data = storage + a * capacity;
        ::new (axes + a) Axis(data, 1, capacity);
        data[0] = 0;
    }
    for (int i = 0; i < count; ++i) {
        const auto& n = *input[i];
        auto append = [&](int axis, const hkp3AxisSweep::EndPoint* data, int lo, int hi) {
            auto& out = axes[axis];
            std::memcpy(out.m_data + out.m_iElementCount++, data + lo, 4);
            std::memcpy(out.m_data + out.m_iElementCount++, data + hi, 4);
        };
        append(0, sweep.axis0, n.m_usValue08, n.m_usValue0A);
        append(1, sweep.axis1, n.m_usValue00, n.m_usValue04);
        append(2, sweep.axis2, n.m_usValue02, n.m_usValue06);
    }
    for (int a = 0; a < 3; ++a) {
        if (count)
            hkAlgorithm_quickSortRecursive_class_hkp3AxisSweep_hkpBpEndPoint_class_hkAlgorithm_less_class_hkp3AxisSweep_hkpBpEndPoint(
                axes[a].m_data + 1, 0, 2 * count - 1, 0);
    }
    // The cache's high sentinel differs from the live sweep's 0xfffd.
    for (int a = 0; a < 3; ++a)
        axes[a].m_data[axes[a].m_iElementCount++] = 0xfffc;
}

// @fnv 0x00d159a0
void hkp3AxisSweep::CalcAabbCache(const hkAabb& box, hkpBroadPhaseAabbCache* output) const {
    hkArrayBase<const Node*> hits;
    if (nodeCount > 0)
        hkArrayUtil::_reserve(hkMemoryRouter::getInstance().temp(), &hits, nodeCount, sizeof(Node*));
    querySweep(*this, box, [&](const Node& n) { hits.m_data[hits.m_iElementCount++] = &n; });
    writeSweepCache(*this, hits.m_data, hits.m_iElementCount, output);
    hits.m_iElementCount = 0;
    if (hits.m_iCapacityState >= 0)
        hkMemoryRouter::getInstance().temp().bufFree(hits.m_data, hits.getCapacity() * sizeof(Node*));
}

// @fnv 0x00d15f10
void hkp3AxisSweep::CalcAabbCache(const hkArrayBase<hkpCollidable*>& list,
                                 hkpBroadPhaseAabbCache* output) const {
    auto* base = static_cast<unsigned char*>(hkMemoryRouter::getInstance().stack().m_next.val());
    auto** hits = reinterpret_cast<const Node**>(base);
    const int count = list.m_iElementCount;
    if (count) hkMemoryRouter::getInstance().stack().m_next = base + ((count * 4 + 127) & ~127);
    for (int i = 0; i < count; ++i) {
        unsigned id;
        std::memcpy(&id, list.m_data[i]->m_broadPhaseHandle.pad0, sizeof id);
        hits[i] = nodes + id;
    }
    writeSweepCache(*this, hits, count, output);
    hkMemoryRouter::getInstance().stack().m_next = base;
}
