#include "fnv_win32_hk_search.h"
#include "hkpBroadPhaseCastCollector.h"

static_assert(offsetof(hkp3AxisSweep, offset) == 0x40 &&
              offsetof(hkp3AxisSweep, m_offsetHigh) == 0x50 &&
              offsetof(hkp3AxisSweep, scale) == 0x60);

static void quantizeSweepBox(const hkp3AxisSweep& sweep, const hkAabb& box, unsigned short* lo,
                             unsigned short* hi, bool individual = false) {
    // D14F75: query the 16-bit sweep directly. This is not the separate
    // 32-bit addObject quantizer. Round before selecting the endpoint bit.
    const auto convert = [&](const hkVector4& point, __m128 offset, unsigned short* out, bool high) {
        // D1866B adds the offset to the point. D188B5 adds the combined
        // bounds to the offset, in the same order as the box query.
        __m128 v = individual ? _mm_add_ps(point.m_vComponents, offset) : _mm_add_ps(offset, point.m_vComponents);
        v = _mm_mul_ps(v, sweep.scale);
        v = _mm_max_ps(_mm_min_ps(v, fnv_sweep::clip), _mm_setzero_ps());
        v = _mm_add_ps(v, fnv_sweep::bias);
        for (int i = 0; i < 3; ++i) {
            const unsigned value = v.m128_u32[i] >> 7;
            out[i] = static_cast<unsigned short>(high ? value | 1 : value & 0xfffe);
        }
    };
    convert(box.m_kMinimumCorner, sweep.offset, lo, false);
    convert(box.m_kMaximumCorner, sweep.m_offsetHigh, hi, true);
}

template<class Hit>
static void querySweep(const hkp3AxisSweep& sweep, const hkAabb& box, Hit hit) {
    const int count = sweep.nodeCount;
    int bytes = ((count >> 5) + 8) * 4;
    auto* bits = static_cast<unsigned*>(hkMemoryRouter::getInstance().temp().bufAlloc(bytes));
    const int capacity = bytes / 4;
    unsigned short lo[3], hi[3];
    quantizeSweepBox(sweep, box, lo, hi);

    // Unlike a handle requery, the input has no node to exclude or skip.
    auto* ep = sweep.axis0 + seedSweepBits(sweep, count, lo[0], -1, bits);
    const auto flip = [bits](unsigned id) { bits[id >> 5] ^= 1u << (id & 31); };
    for (; ep->m_uiFilterValue < lo[0]; ++ep) flip(ep->m_usIndex);
    for (; ep->m_uiFilterValue < hi[0]; ++ep)
        if (!(ep->m_uiFilterValue & 1)) flip(ep->m_usIndex);

    hkp3AxisSweep::Node bounds{};
    const auto search = [&](int axis, unsigned short& begin, unsigned short& end) {
        const auto& entries = sweep.m_kAxisEndPoints[axis];
        const auto* base = reinterpret_cast<const hkp3AxisSweep::EndPoint*>(entries.m_data);
        const auto* last = base + (entries.m_iElementCount - 2);
        begin = static_cast<unsigned short>(sweepLowerBound(base + 1, last, lo[axis]) - base);
        end = static_cast<unsigned short>(sweepLowerBound(base + 1, last, hi[axis]) - (base + 1));
    };
    search(1, bounds.m_usValue00, bounds.m_usValue04);
    search(2, bounds.m_usValue02, bounds.m_usValue06);

    const auto* nodes = sweep.nodes;
    const int words = (sweep.nodeCount >> 5) + 1;
    for (int word = 0; word < words; ++word) {
        unsigned mask = bits[word];
        for (int id = word * 32; mask; ++id, mask >>= 1) {
            if (!(mask & 1)) continue;
            const auto& n = nodes[id];
            if (sweepOverlapsYZ(bounds, n) && !(n.unk0C & 1))
                hit(n);
        }
    }
    if (capacity > 0) hkMemoryRouter::getInstance().temp().bufFree(bits, (capacity & 0x3fffffff) * 4);
}

// @fnv 0x00d14ef0
void hkp3AxisSweep::FindOverlappingPairs(const hkAabb& box,
                                         hkArray<BroadPhaseCastCollector>& pairs) const {
    querySweep(*this, box, [&](const Node& n) {
        appendSweepPair(pairs, nullptr, reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C));
    });
}

// @fnv 0x00d154a0
void hkp3AxisSweep::CollectAabbCastResults(const hkAabb& box, hkpBroadPhaseCastCollector* out) const {
    // D15886 and the other three unrolled calls discard the float.
    querySweep(*this, box, [&](const Node& n) {
        out->ReleaseCollector(reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C), 0);
    });
}
