#include "hkp3AxisSweep.h"
#include "hkAabb.h"
#include "fnv_win32_hk_quant.h"
#include "hkpBroadPhaseHandle.h"
#include "fnv_win32_hk_broad_pair.h"
#include "fnv_win32_hk_sweep.h"
#include "hkMemoryRouter.h"
#include <cstring>
#include <new>

namespace fnv_sweep {
const __m128 bias = {65536.f, 65536.f, 65536.f, 65536.f};
const __m128 clip = {65532.f, 65532.f, 65532.f, 65532.f};
}

namespace {
struct FnvSweepMarker {
    unsigned short node, value;
    hkArrayBase<unsigned short> overlaps;
};

static_assert(sizeof(hkp3AxisSweep) == 0xe0 && sizeof(hkVector4) == 16);
static_assert(sizeof(hkp3AxisSweep::Node) == 16 && sizeof(hkp3AxisSweep::EndPoint) == 4);
static_assert(sizeof(FnvSweepMarker) == 16 && offsetof(FnvSweepMarker, overlaps) == 4);
static_assert(offsetof(hkp3AxisSweep, m_kAxisEndPoints) == 0xac &&
              offsetof(hkp3AxisSweep, m_iMarkerCount) == 0xd0 &&
              offsetof(hkp3AxisSweep, unkD8) == 0xd8 &&
              offsetof(hkp3AxisSweep, m_intToFloatFloorCorrection) == 0xdc);

constexpr int emptySweepCapacity = static_cast<int>(0x80000000u);

template<class Array>
void releaseSweepArray(Array& a, int stride) {
    auto& heap = hkMemoryRouter::getInstance().heap();
    const int state = a.m_iCapacityState;
    a.m_iElementCount = 0;
    if (state >= 0)
        heap.bufFree(a.m_data, (state & 0x3fffffff) * stride);
    a.m_data = nullptr;
    a.m_iCapacityState = emptySweepCapacity;
}
}

// @fnv 0x00d182a0
hkpBroadPhase* hk3AxisSweep16CreateBroadPhase(const hkVector4& low, const hkVector4& high, int count) {
    constexpr unsigned short bytes = sizeof(hkp3AxisSweep);
    auto* raw = static_cast<unsigned char*>(hkMemoryRouter::getInstance().heap().blockAlloc(bytes));
    std::memcpy(raw + 4, &bytes, sizeof bytes);
    return ::new (raw) hkp3AxisSweep(reinterpret_cast<const int*>(&low),
                                    reinterpret_cast<const int*>(&high), count);
}

// @fnv 0x00d13bd0
hkp3AxisSweep::hkp3AxisSweep(const int* worldMin, const int* worldMax, int numMarkers) {
    std::memcpy(m_aabb, worldMin, sizeof m_aabb);
    std::memcpy(highBound, worldMax, sizeof highBound);
    m_kNodeCollection = {nullptr, 0, emptySweepCapacity};
    for (auto& axis : m_kAxisEndPoints)
        axis = {nullptr, 0, emptySweepCapacity};

    int shift = -1;
    for (int n = numMarkers ? numMarkers : 1; n > 0; n >>= 1) ++shift;
    hkArrayUtil::_reserve(hkMemoryRouter::getInstance().heap(), &m_kNodeCollection, 255, sizeof(Node));

    // D13CB5: x87 midpoint calculations with single-precision stores before
    // the SIMD conversion. The last subtraction precedes the final store.
    offset = m_offsetHigh = _mm_setzero_ps();
    scale = _mm_set1_ps(1.f);
    float lo = 10.f, hi = 11.f;
    for (int step = 0; step < 23; ++step) {
        const float mid = static_cast<float>((double(hi) + lo) * 0.5);
        __m128 v = _mm_mul_ps(_mm_add_ps(_mm_set1_ps(mid + 1.f), offset), scale);
        v = _mm_max_ps(_mm_min_ps(v, fnv_sweep::clip), _mm_setzero_ps());
        v = _mm_add_ps(v, fnv_sweep::bias);
        unsigned bits;
        std::memcpy(&bits, &v, sizeof bits);
        if (static_cast<unsigned short>((bits >> 7) | 1) < 12) lo = mid;
        else hi = mid;
    }
    scale = _mm_setzero_ps();
    m_intToFloatFloorCorrection = static_cast<float>((double(hi) + lo) * 0.5 - 11.0);

    auto expand = [this]() -> Node& {
        auto& heap = hkMemoryRouter::getInstance().heap();
        if (nodeCount == (nodeCapacity & 0x3fffffff))
            hkArrayUtil::_reserveMore(heap, &m_kNodeCollection, sizeof(Node));
        return *::new (nodes + nodeCount++) Node;
    };
    Node& first = expand();
    first.m_usValue00 = first.m_usValue02 = first.m_usValue08 = 0;
    first.unk0C = 0;
    const unsigned power = 1u << (shift & 31);
    auto append = [](Axis& axis, EndPoint value) {
        ::new (reinterpret_cast<EndPoint*>(axis.m_data) + axis.m_iElementCount++) EndPoint(value);
    };
    for (int a = 0; a != 3; ++a) {
        hkArrayUtil::_reserve(hkMemoryRouter::getInstance().heap(), &m_kAxisEndPoints[a],
                              a ? 512 : 2 * power + 510, sizeof(EndPoint));
    }
    for (auto& axis : m_kAxisEndPoints) append(axis, {0, 0});

    unkD4 = shift;
    m_iMarkerCount = power - 1;
    unkD8 = nullptr;
    if (m_iMarkerCount)
        unkD8 = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(),
                                          m_iMarkerCount * sizeof(FnvSweepMarker));
    for (int i = 0; i < m_iMarkerCount; ++i) {
        auto* marker = ::new (static_cast<FnvSweepMarker*>(unkD8) + i) FnvSweepMarker;
        marker->node = static_cast<unsigned short>(nodeCount);
        marker->value = static_cast<unsigned short>(unsigned(i + 1) << ((16 - shift) & 31));
        auto& node = expand();
        node.m_usValue08 = static_cast<unsigned short>(m_axis0.m_iElementCount);
        append(m_axis0, {marker->value, marker->node});
        node.m_usValue0A = static_cast<unsigned short>(m_axis0.m_iElementCount);
        append(m_axis0, {static_cast<unsigned short>(marker->value | 1), marker->node});
        node.unk0C = (i * sizeof(FnvSweepMarker)) | 1;
        node.m_usValue00 = node.m_usValue02 = 0;
        node.m_usValue04 = node.m_usValue06 = 1;
    }
    // D14058 copies node zero back to the retained root. Address it by
    // index so the writes still target live storage if reserveMore moved it.
    nodes[0].m_usValue0A = static_cast<unsigned short>(m_axis0.m_iElementCount);
    nodes[0].m_usValue04 = static_cast<unsigned short>(m_axis1.m_iElementCount);
    nodes[0].m_usValue06 = static_cast<unsigned short>(m_axis2.m_iElementCount);
    for (auto& axis : m_kAxisEndPoints) append(axis, {0xfffd, 0});
}

// @fnv 0x00d182e0
hkp3AxisSweep::~hkp3AxisSweep() throw() {
    auto* markers = static_cast<FnvSweepMarker*>(unkD8);
    for (int i = 0; i < m_iMarkerCount; ++i) {
        releaseSweepArray(markers[i].overlaps, sizeof(unsigned short));
        markers[i].~FnvSweepMarker();
    }
    hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), markers);
    for (int a = 2; a >= 0; --a)
        releaseSweepArray(m_kAxisEndPoints[a], sizeof(EndPoint));
    releaseSweepArray(m_kNodeCollection, sizeof(Node));
}

// PC vtable 010CD5CC. The historical name of slot 9 is misleading:
// D11620 returns the node count excluding the root, not the type (slot 3).
// @fnv 0x00d10ac0
hkpBroadPhase::BroadPhaseType hkp3AxisSweep::getType() const {
    return BROADPHASE_16BIT;
}

// @fnv 0x00d11620
int hkp3AxisSweep::GetBroadphaseType() const { return nodeCount - 1; }

// @fnv 0x00d10ff0
void hkp3AxisSweep::ClearBroadPhase() {} // single ret in slot 13

// @fnv 0x00d11630
int hkp3AxisSweep::GetAabbCacheSize() const {
    return 24 * (nodeCount - m_iMarkerCount) + 36;
}

// @fnv 0x00d1a2a0
void hkp3AxisSweep::GetOffsetLowHigh32Bit(hkVector4& low, hkVector4& high) const {
    low.m_vComponents = m_offsetLow32bit;
    high.m_vComponents = m_offsetHigh32bit;
}

// @fnv 0x00d11020
void hkp3AxisSweep::Set32BitOffsetAndScale(const hkVector4& low, const hkVector4& high,
                                          const hkVector4& factors) {
    __m128 lower, upper;
    std::memcpy(&lower, m_aabb, sizeof lower);
    m_offsetLow32bit = low.m_vComponents;
    m_offsetHigh32bit = high.m_vComponents;
    m_scale32bit = factors.m_vComponents;
    std::memcpy(&upper, highBound, sizeof upper);
    const __m128 span = _mm_sub_ps(upper, lower);
    float xyz[4];
    _mm_storeu_ps(xyz, span);
    const __m128 inv = _mm_setr_ps(1.f / xyz[0], 1.f / xyz[1], 1.f / xyz[2], 0.f);
    offset = low.m_vComponents;
    m_offsetHigh = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(1.f / 65532.f), span), offset);
    scale = _mm_mul_ps(inv, _mm_set1_ps(65532.f));
    auto zeroW = [](__m128 v) {
        return _mm_shuffle_ps(v, _mm_unpackhi_ps(v, _mm_setzero_ps()), 0xc4);
    };
    scale = zeroW(scale);
    offset = zeroW(offset);
    m_offsetHigh = zeroW(m_offsetHigh);
}

// @fnv 0x00d10e10
void hkp3AxisSweep::GetWorldExtents(hkVector4& low, hkVector4& high) const {
    low.m_vComponents = _mm_xor_ps(offset, _mm_set1_ps(-0.f));
    const __m128 x = _mm_shuffle_ps(scale, _mm_unpackhi_ps(scale, _mm_set1_ps(1.f)), 0xc4);
    const __m128 r = _mm_rcp_ps(x);
    const __m128 refined = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, x), r));
    high.m_vComponents = _mm_mul_ps(_mm_set1_ps(65532.f), refined);
    high.m_vComponents = _mm_add_ps(low.m_vComponents, high.m_vComponents);
}

// @fnv 0x00d119c0
void hkp3AxisSweep::getAabb(const hkpBroadPhaseHandle* handle, hkAabb& box) const {
    getAabbFromNode(nodes[handle->m_id], box);
}

// @fnv 0x00d11650
void hkp3AxisSweep::getAabbFromNode(const Node& n, hkAabb& box) const {
    // PC stores single-precision reciprocals before multiplying. Preserve
    // the endpoint's low bit on both sides, including the upper sentinel.
    const float x = 1.f / scale.m128_f32[0];
    const float y = 1.f / scale.m128_f32[1];
    const float z = 1.f / scale.m128_f32[2];
    const auto point = [&](unsigned ix, unsigned iy, unsigned iz) {
        const __m128 p = _mm_setr_ps(x * axis0[ix].m_uiFilterValue,
                                     y * axis1[iy].m_uiFilterValue,
                                     z * axis2[iz].m_uiFilterValue, 0.f);
        return _mm_sub_ps(p, offset);
    };
    box.m_kMinimumCorner.m_vComponents = point(n.m_usValue08, n.m_usValue00, n.m_usValue02);
    box.m_kMaximumCorner.m_vComponents = point(n.m_usValue0A, n.m_usValue04, n.m_usValue06);
}

// @fnv 0x00d11fa0
void hkp3AxisSweep::GetAllAabbs(hkArray<hkAabb>& out) const {
    const int count = nodeCount - m_iMarkerCount;
    auto& router = hkMemoryRouter::getInstance();
    if ((out.m_iCapacityState & 0x3fffffff) < count)
        hkArrayUtil::_reserve(router.heap(), &out, count, sizeof(hkAabb));
    out.m_iElementCount = nodeCount - m_iMarkerCount;
    int dest = 0;
    for (int i = 0; i < nodeCount; ++i) {
        if (!(nodes[i].unk0C & 1))
            getAabbFromNode(nodes[i], out.m_data[dest++]);
    }
}

static bool sweepOverlapsYZ(const hkp3AxisSweep::Node& a, const hkp3AxisSweep::Node& b) {
    using Node = hkp3AxisSweep::Node;
    const auto minYZ = [](const Node& n) { return n.m_usValue00 | (unsigned(n.m_usValue02) << 16); };
    const auto maxYZ = [](const Node& n) { return n.m_usValue04 | (unsigned(n.m_usValue06) << 16); };
    return !(((maxYZ(b) - minYZ(a)) | (maxYZ(a) - minYZ(b))) & 0x80008000u);
}

// @fnv 0x00d11470
bool hkp3AxisSweep::AreAabbsOverlapping(const hkpBroadPhaseHandle* first,
                                       const hkpBroadPhaseHandle* second) const {
    const Node& a = nodes[first->m_id];
    const Node& b = nodes[second->m_id];
    const unsigned xy = (unsigned(b.m_usValue0A) - a.m_usValue08) |
                        (unsigned(a.m_usValue0A) - b.m_usValue08) |
                        (unsigned(b.m_usValue04) - a.m_usValue00) |
                        (unsigned(a.m_usValue04) - b.m_usValue00);
    if (xy & 0x8000) return false;
    // D11470 tests both sign bits after two packed 32-bit subtractions.
    // A pair of independent signed comparisons loses the low-half borrow.
    return sweepOverlapsYZ(a, b);
}

static unsigned seedSweepBits(const hkp3AxisSweep& sweep, int count, int x,
                              int excluded, unsigned* bits) {
    const auto* axis0 = sweep.axis0;
    // The padded scratch area includes another 128 bits at an exact boundary.
    std::memset(bits, 0, ((count >> 7) + 1) * 16);
    const auto flip = [bits](unsigned id) { bits[id >> 5] ^= 1u << (id & 31); };
    unsigned cursor = 1; // skip the root
    if (sweep.m_iMarkerCount) {
        const int bucket = x >> ((16 - sweep.unkD4) & 31);
        if (bucket > 0) {
            const auto& marker = static_cast<const FnvSweepMarker*>(sweep.unkD8)[bucket - 1];
            flip(marker.node);
            for (int i = 0; i < marker.overlaps.m_iElementCount; ++i) {
                const auto id = marker.overlaps.m_data[i];
                if (id != excluded) flip(id);
            }
            const auto& n = sweep.nodes[marker.node];
            cursor = n.m_usValue08 + 1;
            // Starts inside the marker interval will be encountered again.
            for (unsigned i = cursor; i < n.m_usValue0A; ++i) {
                const unsigned id = axis0[i].m_usIndex;
                if (!(axis0[i].m_uiFilterValue & 1))
                    bits[id >> 5] &= ~(1u << (id & 31));
            }
        }
    }
    return cursor;
}

// @fnv 0x00d112c0
void hkp3AxisSweep::setBitsBasedOnXInterval(int count, int x, const Node* query,
                                           unsigned short index, unsigned* bits) const {
    const unsigned begin = query->m_usValue08;
    const unsigned end = query->m_usValue0A;
    unsigned cursor = seedSweepBits(*this, count, x, index, bits);
    const auto flip = [bits](unsigned id) { bits[id >> 5] ^= 1u << (id & 31); };
    for (; cursor < begin; ++cursor) flip(axis0[cursor].m_usIndex);
    for (++cursor; cursor < end; ++cursor)
        if (!(axis0[cursor].m_uiFilterValue & 1)) flip(axis0[cursor].m_usIndex);
}

enum class SweepAction { Query, Add, Remove };

static int sweepMarkerIndex(const hkArrayBase<unsigned short>& list, unsigned short id) {
    for (int i = 0; i < list.m_iElementCount; ++i)
        if (list.m_data[i] == id) return i;
    return -1; // PC assumes the marker already contains the object.
}

static void appendSweepPair(hkArray<BroadPhaseCastCollector>& pairs,
                            const hkpBroadPhaseHandle* first, hkpBroadPhaseHandle* second) {
    auto& router = hkMemoryRouter::getInstance();
    if (pairs.m_iElementCount == (pairs.m_iCapacityState & 0x3fffffff))
        hkArrayUtil::_reserveMore(router.heap(), &pairs, sizeof(BroadPhaseCastCollector));
    if (pairs.m_data)
        ::new (pairs.m_data + pairs.m_iElementCount) BroadPhaseCastCollector{
            const_cast<hkpBroadPhaseHandle*>(first), second};
    ++pairs.m_iElementCount;
}

static void updateSweepMarker(hkArrayBase<unsigned short>& list, unsigned short id, bool add) {
    if (add) {
        auto& owner = hkMemoryRouter::getInstance();
        if (list.m_iElementCount == (list.m_iCapacityState & 0x3fffffff))
            hkArrayUtil::_reserveMore(owner.heap(), &list, sizeof(unsigned short));
        list.m_data[list.m_iElementCount++] = id;
    } else {
        const int pos = sweepMarkerIndex(list, id);
        --list.m_iElementCount;
        if (pos != list.m_iElementCount) list.m_data[pos] = list.m_data[list.m_iElementCount];
    }
}

static void sweepPairs(const hkp3AxisSweep& sweep, const hkpBroadPhaseHandle* object,
                       hkArray<BroadPhaseCastCollector>& pairs, SweepAction action) {
    const int count = sweep.nodeCount;
    int bytes = ((count >> 5) + 8) * 4;
    auto* bits = static_cast<unsigned*>(hkMemoryRouter::getInstance().temp().bufAlloc(bytes));
    const int capacity = bytes / 4;
    const auto& query = sweep.nodes[object->m_id];
    const auto id16 = static_cast<unsigned short>(object->m_id);
    sweep.setBitsBasedOnXInterval(count, sweep.axis0[query.m_usValue08].m_uiFilterValue,
                                 &query, id16, bits);
    const int words = (sweep.nodeCount >> 5) + 1;
    for (int word = 0; word < words; ++word) {
        unsigned mask = bits[word];
        for (int id = word * 32; mask; ++id, mask >>= 1) {
            if (!(mask & 1)) continue;
            const auto& other = sweep.nodes[id];
            if (!sweepOverlapsYZ(query, other)) continue;
            if (other.unk0C & 1) {
                if (action == SweepAction::Query) continue;
                auto& list = reinterpret_cast<FnvSweepMarker*>(
                    sweep.m_markerBase + (other.unk0C & ~1u))->overlaps;
                updateSweepMarker(list, id16, action == SweepAction::Add);
                continue;
            }
            appendSweepPair(pairs, object, reinterpret_cast<hkpBroadPhaseHandle*>(other.unk0C));
        }
    }
    auto& router = hkMemoryRouter::getInstance();
    if (capacity > 0) router.temp().bufFree(bits, (capacity & 0x3fffffff) * 4);
}

// @fnv 0x00d14100
void hkp3AxisSweep::ReQuerySingleObject(const hkpBroadPhaseHandle* object,
                                        hkArray<BroadPhaseCastCollector>& pairs) const {
    sweepPairs(*this, object, pairs, SweepAction::Query);
}

#include "fnv_win32_hk_sweep_edit.inl"
#include "fnv_win32_hk_query.inl"
#include "fnv_win32_hk_cache.inl"
#include "fnv_win32_hk_remap.inl"
#include "fnv_win32_hk_merge.inl"
#include "fnv_win32_hk_batch_pairs.inl"
#include "fnv_win32_hk_batch.inl"
#include "fnv_win32_hk_batch_remove.inl"
#include "fnv_win32_hk_defragment.inl"
#include "fnv_win32_hk_crossings.inl"
#include "fnv_win32_hk_cast.inl"
