#include "fnv_win32_hk_byte_array.inl"

namespace fnv_sweep {
using Pairs = hkArray<BroadPhaseCastCollector>;

// @fnv 0x00d11bc0 / 0x00d11c10. The moving object is first for both events.
static void __fastcall emitOverlap(const Node* a, const Node* b, Pairs& out) {
    appendSweepPair(out, reinterpret_cast<hkpBroadPhaseHandle*>(a->unk0C),
                    reinterpret_cast<hkpBroadPhaseHandle*>(b->unk0C));
}

// @fnv 0x00d11c60 / 0x00d11d00. Only X has markers. Use the supplied
// node index for marker lists; the tagged second handle is a byte offset.
template<bool Begin>
static void __fastcall crossMarker(char* markers, const Node* a, unsigned id, const Node* b, Pairs& out) {
    if (b->unk0C & 1) {
        auto& marker = *reinterpret_cast<FnvSweepMarker*>(markers + (b->unk0C & ~1u));
        updateSweepMarker(marker.overlaps, static_cast<unsigned short>(id), Begin);
    } else {
        emitOverlap(a, b, out);
    }
}

template<int A>
static unsigned short& position(Node& n, bool high) {
    if constexpr (A == 0) return high ? n.m_usValue0A : n.m_usValue08;
    if constexpr (A == 1) return high ? n.m_usValue04 : n.m_usValue00;
    return high ? n.m_usValue06 : n.m_usValue02;
}

template<int A>
static bool overlapsOtherAxes(const Node& a, const Node& b) {
    if constexpr (A == 0) return sweepOverlapsYZ(a, b);
    int flags = (a.m_usValue0A - b.m_usValue08) | (b.m_usValue0A - a.m_usValue08);
    if constexpr (A == 1)
        flags |= (a.m_usValue06 - b.m_usValue02) | (b.m_usValue06 - a.m_usValue02);
    else
        flags |= (a.m_usValue04 - b.m_usValue00) | (b.m_usValue04 - a.m_usValue00);
    return !(flags & 0x8000);
}

// Expand first, then contract. A complete crossing must report both
// events even if the moving object finishes clear of the other one.
template<int A>
static void updateAxis(hkp3AxisSweep& s, unsigned id, unsigned low, unsigned high, Pairs& added, Pairs& removed) {
    auto& axis = s.m_kAxisEndPoints[A];
    auto* edges = reinterpret_cast<EndPoint*>(axis.m_data);
    auto& node = s.nodes[id];
    const auto move = [&](bool upper, int step, unsigned target) {
        auto& index = position<A>(node, upper);
        int i = index;
        // Endpoints zero and count-1 are boundaries even when a marker
        // has subsequently written its ID there during defragmentation.
        while (i + step > 0 && i + step < axis.m_iElementCount - 1) {
            const auto next = edges[i + step];
            const unsigned key = next.m_uiFilterValue;
            if (target == key) {
                if (step < 0 ? id >= next.m_usIndex : id <= next.m_usIndex) break;
                if (upper && step > 0 && !next.m_usIndex) break;
            } else if (step < 0 ? target > key : target < key) break;

            edges[i] = next;
            auto& other = s.nodes[next.m_usIndex];
            const bool otherHigh = (key & 1) != 0;
            position<A>(other, otherHigh) = static_cast<unsigned short>(i);
            i += step;
            if (upper == otherHigh || !overlapsOtherAxes<A>(node, other)) continue;
            const bool begin = upper == (step > 0);
            if constexpr (A == 0) {
                if (begin) crossMarker<true>(s.m_markerBase, &node, id, &other, added);
                else crossMarker<false>(s.m_markerBase, &node, id, &other, removed);
            } else {
                emitOverlap(&node, &other, begin ? added : removed);
            }
        }
        index = static_cast<unsigned short>(i);
        edges[i] = {static_cast<unsigned short>(target), static_cast<unsigned short>(id)};
    };
    move(false, -1, low);
    move(true, 1, high);
    move(true, -1, high);
    move(false, 1, low);
}

static void moveBox(hkp3AxisSweep& s, unsigned id, const unsigned short* low, const unsigned short* high,
                    Pairs& added, Pairs& removed) {
    updateAxis<0>(s, id, low[0], high[0], added, removed);
    updateAxis<1>(s, id, low[1], high[1], added, removed);
    updateAxis<2>(s, id, low[2], high[2], added, removed);
}
}

// @fnv 0x00d12040
void hkp3AxisSweep::UpdateAabbs(hkpBroadPhaseHandle* objects[], const hkAabb* boxes, int count,
                                fnv_sweep::Pairs& added, fnv_sweep::Pairs& removed) {
    for (int i = 0; i < count; ++i) {
        unsigned short low[3], high[3];
        quantizeSweepBox(*this, boxes[i], low, high, true);
        fnv_sweep::moveBox(*this, objects[i]->m_id, low, high, added, removed);
    }
}

// @fnv 0x00d12b80
void hkp3AxisSweep::UpdateAabbsUint32(hkpBroadPhaseHandle* objects[], const hkAabbUint32* boxes, int count,
                                      fnv_sweep::Pairs& added, fnv_sweep::Pairs& removed) {
    for (int i = 0; i < count; ++i) {
        unsigned short low[3], high[3];
        unpackSweepBox(boxes[i], low, high);
        fnv_sweep::moveBox(*this, objects[i]->m_id, low, high, added, removed);
    }
}

// @fnv 0x00d10f00. Move objects the opposite way via slot 20; both
// offset pairs depend on the actual displacement, not the requested one.
void hkp3AxisSweep::ShiftBroadPhase(const hkVector4& distance, hkVector4& effective, fnv_sweep::Pairs& added) {
    static_assert(offsetof(hkp3AxisSweep, m_offsetLow32bit) == 0x70 &&
                  offsetof(hkp3AxisSweep, m_offsetHigh32bit) == 0x80 &&
                  offsetof(hkp3AxisSweep, m_scale32bit) == 0x90);
    const auto signs = _mm_set1_ps(-0.f);
    hkVector4 opposite, applied;
    opposite.m_vComponents = _mm_xor_ps(distance.m_vComponents, signs);
    ShiftAllObjects(opposite, applied, added);
    auto advance = [&](const __m128& factors, __m128& low, __m128& high) {
        low = _mm_add_ps(low, applied.m_vComponents);
        const auto xyz1 = _mm_shuffle_ps(factors, _mm_unpackhi_ps(factors, _mm_set1_ps(1.f)), 0xc4);
        const auto r = _mm_rcp_ps(xyz1);
        const auto step = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, xyz1), r));
        high = _mm_add_ps(step, low);
    };
    advance(scale, offset, m_offsetHigh);
    advance(m_scale32bit, m_offsetLow32bit, m_offsetHigh32bit);
    effective.m_vComponents = _mm_xor_ps(applied.m_vComponents, signs);
}

// @fnv 0x00d175f0. Effective displacement uses the full signed integer,
// endpoint shifts its low 32 bits. Keep W intact even for aliased input.
void hkp3AxisSweep::ShiftAllObjects(const hkVector4& distance, hkVector4& effective, fnv_sweep::Pairs& added) {
    auto rounded = distance.m_vComponents;
    unsigned delta[3];
    for (int a = 0; a < 3; ++a) {
        const double factor = scale.m128_f32[a];
        const auto shift = static_cast<__int64>(factor * rounded.m128_f32[a]) & ~1LL;
        delta[a] = static_cast<unsigned>(shift);
        rounded.m128_f32[a] = static_cast<float>(shift / factor);
    }
    effective.m_vComponents = rounded;
    fnv_sweep::Pairs removed;
    for (int a = 0; a < 3; ++a) {
        const auto& axis = m_kAxisEndPoints[a];
        auto* edges = reinterpret_cast<EndPoint*>(axis.m_data);
        const int step = static_cast<int>(delta[a]) < 0 ? 1 : -1;
        const int end = step > 0 ? axis.m_iElementCount - 1 : 0;
        for (int i = step > 0 ? 1 : axis.m_iElementCount - 2; i != end; i += step) {
            auto& ep = edges[i];
            const unsigned value = ep.m_uiFilterValue;
            if (value < 2 || value > 0xfffb) continue;
            const int shifted = static_cast<int>(value + delta[a]);
            ep.m_uiFilterValue = static_cast<unsigned short>(
                shifted < 0 ? value & 1 : shifted >= 0xfffc ? 0xfffc | (value & 1) : shifted);
            if (ep.m_uiFilterValue != 0 && ep.m_uiFilterValue != 0xfffd) continue;
            const auto& n = nodes[ep.m_usIndex];
            const unsigned short low[] = {axis0[n.m_usValue08].m_uiFilterValue,
                axis1[n.m_usValue00].m_uiFilterValue, axis2[n.m_usValue02].m_uiFilterValue};
            const unsigned short high[] = {axis0[n.m_usValue0A].m_uiFilterValue,
                axis1[n.m_usValue04].m_uiFilterValue, axis2[n.m_usValue06].m_uiFilterValue};
            const unsigned id = reinterpret_cast<hkpBroadPhaseHandle*>(n.unk0C)->m_id;
            fnv_sweep::moveBox(*this, id, low, high, added, removed);
        }
    }
}
