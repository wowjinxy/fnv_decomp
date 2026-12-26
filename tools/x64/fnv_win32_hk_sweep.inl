#include "hkp3AxisSweep.h"
#include "fnv_win32_hk_sweep.h"
#include "hkMemoryRouter.h"
#include <cstring>
#include <new>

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
        v = _mm_max_ps(_mm_min_ps(v, _mm_set1_ps(65532.f)), _mm_setzero_ps());
        v = _mm_add_ps(v, _mm_set1_ps(65536.f));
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
