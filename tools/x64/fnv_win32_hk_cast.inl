#include "hkpBroadPhaseCastCollector.h"

int __cdecl getMinComponent(const float*, float*);

// DF89B0 initializes one ray with a vector-sized stride and no cache.
// The caller supplies the actual endpoints and origin.
inline hkpBroadPhase::RayCastBatchInput::RayCastBatchInput()
    : m_iCastCount(1), m_iEndpointStrideBytes(sizeof(hkVector4)), m_pBroadPhaseAabbCache(nullptr) {}

namespace fnv_sweep {
using Rays = hkpBroadPhase::RayCastBatchInput;
using BoxCast = hkpBroadPhase::AabbSweepInput;
static_assert(sizeof(Rays) == 0x20 && offsetof(Rays, m_iCastCount) == 0x10 &&
              offsetof(Rays, m_pCastEndpoints) == 0x14 && offsetof(Rays, m_iEndpointStrideBytes) == 0x18 &&
              offsetof(Rays, m_pBroadPhaseAabbCache) == 0x1c);
static_assert(sizeof(BoxCast) == 0x40 && offsetof(BoxCast, m_vTo) == 0x10 &&
              offsetof(BoxCast, m_vHalfExtents) == 0x20 && offsetof(BoxCast, m_pBroadPhaseAabbCache) == 0x30);

// Caches contain packed 32-bit words. Keep the same read path for live
// endpoints without relying on type-punning between the two representations.
struct CastAxis {
    const unsigned char* data;
    int last;
    EndPoint operator[](int i) const {
        EndPoint ep;
        std::memcpy(&ep, data + i * sizeof(ep), sizeof(ep));
        return ep;
    }
};

static __m128 castKeys(const hkp3AxisSweep& sweep, __m128 point) {
    __m128 v = _mm_mul_ps(_mm_add_ps(sweep.offset, point), sweep.scale);
    return _mm_add_ps(_mm_max_ps(_mm_min_ps(v, clip), _mm_setzero_ps()), bias);
}

struct CastOrigin {
    CastAxis axes[3];
    int first[3], after[3];
    Temp<unsigned char> flags;

    CastOrigin(const hkp3AxisSweep& sweep, const hkpBroadPhaseAabbCache* cache,
               __m128 low, __m128 high, unsigned char mask) : flags(sweep.nodeCount + 16) {
        auto* bits = flags.m_data;
        std::memset(bits, 0, (sweep.nodeCount / 16 + 1) * 16);
        const auto* cached = reinterpret_cast<const hkArrayBase<unsigned>*>(cache);
        for (int a = 0; a < 3; ++a, mask <<= 1) {
            const auto& live = sweep.m_kAxisEndPoints[a];
            const void* data = cache ? static_cast<const void*>(cached[a].m_data) : live.m_data;
            auto& axis = axes[a];
            axis = {static_cast<const unsigned char*>(data),
                    (cache ? cached[a].m_iElementCount : live.m_iElementCount) - 1};
            const auto lo = static_cast<unsigned short>(low.m128_u32[a] >> 7);
            const auto hi = static_cast<unsigned short>(high.m128_u32[a] >> 7);
            // Never step past the cached end marker (0xfffc), even at the clip limit.
            if (lo < axis[(axis.last + 1) / 2].m_uiFilterValue) {
                int i = 1;
                while (i < axis.last && axis[i].m_uiFilterValue <= lo)
                    bits[axis[i++].m_usIndex] ^= mask;
                first[a] = i;
                while (i < axis.last && axis[i].m_uiFilterValue <= hi) {
                    const auto ep = axis[i++];
                    if (!(ep.m_uiFilterValue & 1)) bits[ep.m_usIndex] ^= mask;
                }
                after[a] = i;
            } else {
                int i = axis.last;
                while (i > 1 && axis[i - 1].m_uiFilterValue > hi)
                    bits[axis[--i].m_usIndex] ^= mask;
                after[a] = i;
                while (i > 1 && axis[i - 1].m_uiFilterValue > lo) {
                    const auto ep = axis[--i];
                    if (ep.m_uiFilterValue & 1) bits[ep.m_usIndex] ^= mask;
                }
                first[a] = i;
            }
        }
    }
};

static void reportCast(const hkp3AxisSweep::Node& node, hkpBroadPhaseCastCollector& collector,
                       int index, float& best) {
    if (node.unk0C & 1) return; // Marker, not an object.
    const float hit = collector.ReleaseCollector(reinterpret_cast<const hkpBroadPhaseHandle*>(node.unk0C), index);
    best = best < hit ? best : hit;
}

struct CastCursor {
    int pos[3], step[3];
    float inverse[3], intercept[3], distance[3];

    void start(const CastOrigin& origin, int a, int index, int direction, float inv, float offset) {
        step[a] = direction;
        pos[a] = index - (direction < 0);
        inverse[a] = inv;
        intercept[a] = offset;
        update(origin, a);
    }

    void update(const CastOrigin& origin, int a) {
        const auto key = origin.axes[a][pos[a]].m_uiFilterValue;
        distance[a] = float(double(key) * inverse[a] - intercept[a]);
    }

    int closest() const {
        float minValue;
        return getMinComponent(distance, &minValue);
    }

    // Consume all events with this key before applying a reduced hit fraction.
    template<class Visit>
    void advance(const CastOrigin& origin, int a, Visit visit) {
        const auto& axis = origin.axes[a];
        const auto key = axis[pos[a]].m_uiFilterValue;
        do {
            const auto ep = axis[pos[a]];
            if (!ep.m_usIndex) {
                distance[a] = 2.f;
                return;
            }
            visit(ep);
            pos[a] += step[a];
        } while (axis[pos[a]].m_uiFilterValue == key);
        update(origin, a);
    }
};

// D16300 / D16C50 use the same signed, relative threshold. The moving
// box tracks two faces; a ray tracks just one point.
static void castDirection(const hkp3AxisSweep& sweep, const CastOrigin& origin, __m128 delta,
                          __m128 low, __m128 high, __m128 to, CastCursor& rear, CastCursor* front) {
    const __m128 scaled = _mm_mul_ps(delta, sweep.scale);
    for (int a = 0; a < 3; ++a) {
        const float d = scaled.m128_f32[a];
        const bool reverse = front ? !(d > 0.f) : d < 0.f;
        const int step = reverse ? -1 : 1;
        const auto coord = [&](const __m128& point) {
            return float((double(point.m128_f32[a]) + sweep.offset.m128_f32[a]) * sweep.scale.m128_f32[a]);
        };
        const float start = coord(reverse ? high : low);
        constexpr double epsilon = 1.1920928955078125e-07;
        const float magnitude = d < 0.f ? -d : d;
        const bool inactive = magnitude < start * epsilon || magnitude < coord(to) * epsilon;
        const float inv = inactive ? 0.f : 1.f / d;
        const auto intercept = [&](float x) {
            return inactive ? -2.f : inv * (x - sweep.m_intToFloatFloorCorrection);
        };
        rear.start(origin, a, reverse ? origin.after[a] : origin.first[a], step, inv, intercept(start));
        if (front)
            front->start(origin, a, reverse ? origin.first[a] : origin.after[a], step, inv,
                         intercept(coord(reverse ? low : high)));
    }
}
} // namespace fnv_sweep

// @fnv 0x00d16300
void hkp3AxisSweep::RayCast(const RayCastBatchInput& input, hkpBroadPhaseCastCollector* base,
                            int collectorStride) const {
    using namespace fnv_sweep;
    const auto from = input.m_vFrom.m_vComponents;
    const auto keys = castKeys(*this, from);
    CastOrigin origin(*this, input.m_pBroadPhaseAabbCache, keys, keys, 0x11);
    auto* flags = origin.flags.m_data;
    const int count = input.m_iCastCount;
    auto& stack = hkMemoryRouter::getInstance().stack();
    auto* best = static_cast<float*>(stack.m_next.val());
    stack.m_next = reinterpret_cast<unsigned char*>(best) + ((count * 4 + 127) & ~127);
    const auto collector = [&](int ray) -> hkpBroadPhaseCastCollector& {
        return *reinterpret_cast<hkpBroadPhaseCastCollector*>(
            reinterpret_cast<unsigned char*>(base) + ray * collectorStride);
    };
    for (int r = 0; r < count; ++r) best[r] = 1.f;
    // Report initial overlaps in node order across the entire batch.
    for (int i = 1; i < nodeCount; ++i)
        if (flags[i] == 0x77)
            for (int r = 0; r < count; ++r)
                reportCast(nodes[i], collector(r), r, best[r]);

    flags[0] = 0x88;
    for (int r = 0; r < count; ++r) {
        __m128 to;
        std::memcpy(&to, reinterpret_cast<const unsigned char*>(input.m_pCastEndpoints)
                    + r * input.m_iEndpointStrideBytes, sizeof(to));
        CastCursor cursor;
        castDirection(*this, origin, _mm_sub_ps(to, from), from, from, to, cursor, nullptr);
        for (;;) {
            const int a = cursor.closest();
            if (cursor.distance[a] > best[r]) break;
            cursor.advance(origin, a, [&](EndPoint ep) {
                const auto id = ep.m_usIndex;
                flags[id] ^= 0x10 << a;
                if (flags[id] >= 0x70) reportCast(nodes[id], collector(r), r, best[r]);
            });
        }
        // Restore the working high nibble from the saved origin for the next ray.
        if (r + 1 < count)
            for (int i = 0; i < nodeCount; ++i) flags[i] = (flags[i] & 15) * 0x11;
    }
    stack.m_next = best;
}

// @fnv 0x00d16c50
void hkp3AxisSweep::CastSweptAabb(const AabbSweepInput& input, hkpBroadPhaseCastCollector& collector) const {
    using namespace fnv_sweep;
    const auto from = input.m_vFrom.m_vComponents;
    const auto to = input.m_vTo.m_vComponents;
    const auto low = _mm_sub_ps(from, input.m_vHalfExtents.m_vComponents);
    const auto high = _mm_add_ps(from, input.m_vHalfExtents.m_vComponents);
    CastOrigin origin(*this, input.m_pBroadPhaseAabbCache, castKeys(*this, low), castKeys(*this, high), 1);
    auto* flags = origin.flags.m_data;
    float best = 1.f;
    for (int i = 1; i < nodeCount; ++i)
        if (flags[i] == 7) reportCast(nodes[i], collector, 0, best);

    CastCursor rear, front;
    castDirection(*this, origin, _mm_sub_ps(to, from), low, high, to, rear, &front);
    for (;;) {
        const int f = front.closest(), b = rear.closest();
        const bool leading = front.distance[f] < rear.distance[b];
        auto& cursor = leading ? front : rear;
        const int a = leading ? f : b;
        if (cursor.distance[a] > best) break;
        const int flip = leading ^ (cursor.step[a] < 0);
        cursor.advance(origin, a, [&](EndPoint ep) {
            const int mask = ((ep.m_uiFilterValue & 1) ^ flip) << a;
            const auto id = ep.m_usIndex;
            flags[id] ^= mask;
            if (leading && mask && flags[id] == 7) reportCast(nodes[id], collector, 0, best);
        });
    }
}
