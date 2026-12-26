#include "hkAabbUint32.h"
#include "fnv_asm_helpers.h"
#include "fnv_win32_havok_zero.h"

// @fnv 0x00d11da0
void hkp3AxisSweep::Axis::insert(Node*, unsigned id, unsigned short low, unsigned short high,
                                 unsigned short* lowIndex, unsigned short* highIndex) {
    const int needed = m_iElementCount + 2;
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int capacity = m_iCapacityState & 0x3fffffff;
    const int doubled = capacity * 2;
    if (capacity < needed)
        hkArrayUtil::_reserve(heap, this, needed < doubled ? doubled : needed, sizeof(EndPoint));

    auto* entries = reinterpret_cast<EndPoint*>(m_data);
    int i = m_iElementCount - 1;
    m_iElementCount = needed;
    entries[i + 2] = entries[i]; // always move the upper sentinel
    --i;
    auto place = [&](unsigned short key, int shift) {
        while (key < entries[i].m_uiFilterValue ||
               (key == entries[i].m_uiFilterValue && id < entries[i].m_usIndex)) {
            entries[i + shift] = entries[i];
            --i;
        }
        entries[i + shift] = {key, static_cast<unsigned short>(id)};
        return static_cast<unsigned short>(i + shift);
    };
    *highIndex = place(high, 2);
    *lowIndex = place(low, 1);
}

// @fnv 0x00d11960
void hkp3AxisSweep::Axis::remove(int lowIndex, int highIndex) {
    auto* entries = reinterpret_cast<EndPoint*>(m_data);
    int i = lowIndex;
    for (; i < highIndex - 1; ++i) entries[i] = entries[i + 1];
    m_iElementCount -= 2;
    for (; i < m_iElementCount; ++i) entries[i] = entries[i + 2];
}

// @fnv 0x00d10b30 (insert), 0x00d10d10 (remove)
// Match signed PCMPGTW and wrapping word arithmetic. Capture both thresholds
// before updating any node and leave the 32-bit handle payload untouched.
template<bool Insert>
static void __stdcall relocateSweepNodes(hkp3AxisSweep::Node* nodes, int count,
                                          const hkp3AxisSweep::Node* changed) {
    const auto cut = *changed;
    const auto shift = [](unsigned short& position, unsigned short lo, unsigned short hi) {
        const int v = static_cast<short>(position);
        const int crossed = (v > static_cast<short>(lo - (Insert ? 1 : 0))) +
                            (v > static_cast<short>(hi - (Insert ? 2 : 0)));
        position = static_cast<unsigned short>(position + (Insert ? crossed : -crossed));
    };
    for (int i = 0; i < count; ++i) {
        auto& n = nodes[i];
        shift(n.m_usValue00, cut.m_usValue00, cut.m_usValue04);
        shift(n.m_usValue04, cut.m_usValue00, cut.m_usValue04);
        shift(n.m_usValue02, cut.m_usValue02, cut.m_usValue06);
        shift(n.m_usValue06, cut.m_usValue02, cut.m_usValue06);
        shift(n.m_usValue08, cut.m_usValue08, cut.m_usValue0A);
        shift(n.m_usValue0A, cut.m_usValue08, cut.m_usValue0A);
    }
}

// @fnv 0x00d114e0
void hkp3AxisSweep::addObject(hkpBroadPhaseHandle* object, const hkAabb& aabb,
                              hkArray<BroadPhaseCastCollector>& pairs) {
    auto quantize = [this](__m128 point, __m128 bias, void* out) {
        __m128 value = _mm_mul_ps(_mm_add_ps(bias, point), m_scale32bit);
        value = _mm_max_ps(_mm_min_ps(value, _mm_set1_ps(2147352576.f)), DAT_01267e30);
        int lanes[4];
        for (int i = 0; i < 4; ++i) lanes[i] = fnv_FloatToInt(value.m128_f32[i]);
        std::memcpy(out, lanes, sizeof lanes);
    };
    hkAabbUint32 packed;
    static_assert(sizeof(packed) == 32 && offsetof(hkAabbUint32, m_kMaximumCorner) == 16);
    quantize(aabb.m_kMinimumCorner.m_vComponents, m_offsetLow32bit, &packed);
    quantize(aabb.m_kMaximumCorner.m_vComponents, m_offsetHigh32bit, packed.m_kMaximumCorner);
    addObject(object, packed, pairs); // virtual slot 5
}

static void unpackSweepBox(const hkAabbUint32& box, unsigned short* lo, unsigned short* hi) {
    for (int i = 0; i < 3; ++i) {
        lo[i] = static_cast<unsigned short>((box.m_kMinimumCorner[i] >> 15) & 0xfffe);
        const unsigned top = box.m_kMaximumCorner[i] >> 15;
        hi[i] = static_cast<unsigned short>((top == 0xffff ? top : top + 1) | 1);
    }
}

// @fnv 0x00d142b0
void hkp3AxisSweep::addObject(hkpBroadPhaseHandle* object, const hkAabbUint32& box,
                              hkArray<BroadPhaseCastCollector>& pairs) {
    unsigned short lo[3], hi[3];
    unpackSweepBox(box, lo, hi);
    const int id = nodeCount;
    auto& heap = hkMemoryRouter::getInstance().heap();
    if (id == (nodeCapacity & 0x3fffffff))
        hkArrayUtil::_reserveMore(heap, &m_kNodeCollection, sizeof(Node));
    auto* n = ::new (nodes + nodeCount++) Node{};
    m_axis0.insert(nodes, id, lo[0], hi[0], &n->m_usValue08, &n->m_usValue0A);
    m_axis1.insert(nodes, id, lo[1], hi[1], &n->m_usValue00, &n->m_usValue04);
    m_axis2.insert(nodes, id, lo[2], hi[2], &n->m_usValue02, &n->m_usValue06);
    relocateSweepNodes<true>(nodes, id, n);
    n->unk0C = reinterpret_cast<unsigned>(object);
    object->m_id = id;
    sweepPairs(*this, object, pairs, SweepAction::Add);
}

// @fnv 0x00d14600
void hkp3AxisSweep::RemoveBroadPhaseObject(hkpBroadPhaseHandle* object,
                                           hkArray<BroadPhaseCastCollector>& pairs) {
    const unsigned id = object->m_id;
    const auto shortId = static_cast<unsigned short>(id);
    const int last = nodeCount - 1;
    Node& n = nodes[id];
    sweepPairs(*this, object, pairs, SweepAction::Remove);
    m_axis0.remove(n.m_usValue08, n.m_usValue0A);
    m_axis1.remove(n.m_usValue00, n.m_usValue04);
    m_axis2.remove(n.m_usValue02, n.m_usValue06);
    relocateSweepNodes<false>(nodes, nodeCount, &n);
    if (id < static_cast<unsigned>(last)) {
        n = nodes[last];
        axis0[n.m_usValue08].m_usIndex = shortId;
        axis0[n.m_usValue0A].m_usIndex = shortId;
        if (n.unk0C & 1) {
            reinterpret_cast<FnvSweepMarker*>(m_markerBase + (n.unk0C & ~1u))->node = shortId;
        } else {
            axis1[n.m_usValue00].m_usIndex = shortId;
            axis1[n.m_usValue04].m_usIndex = shortId;
            axis2[n.m_usValue02].m_usIndex = shortId;
            axis2[n.m_usValue06].m_usIndex = shortId;
            reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C)->m_id = id;
            if (m_iMarkerCount) {
                auto* markers = static_cast<FnvSweepMarker*>(unkD8);
                const int shift = (16 - shiftBits) & 31;
                int start = axis0[n.m_usValue08].m_uiFilterValue >> shift;
                const int end = axis0[n.m_usValue0A].m_uiFilterValue >> shift;
                if (start && nodes[markers[start - 1].node].m_usValue0A > n.m_usValue08) --start;
                for (int i = start; i < end; ++i) {
                    auto& list = markers[i].overlaps;
                    list.m_data[sweepMarkerIndex(list, static_cast<unsigned short>(last))] = shortId;
                }
            }
        }
        _fixDeterministicOrderAfterNodeIdWasDecreased(id);
    }
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int capacity = nodeCapacity & 0x3fffffff;
    if (capacity < last)
        hkArrayUtil::_reserve(heap, &m_kNodeCollection, last < capacity * 2 ? capacity * 2 : last, sizeof(Node));
    nodeCount = last;
}
