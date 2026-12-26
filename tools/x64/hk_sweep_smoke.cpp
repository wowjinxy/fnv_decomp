#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <fnv_native_havok_memory.h>
#include <fnv_win32_hk_radix.h>
#include <fnv_win32_hk_sweep.inl>
#include <fnv_win32_hk_search.inl>
#include "support.inl"

struct Heap final : bhkMemoryAllocator {
    int requests[12]{}, bytes[12]{}, freed[12]{};
    void* blocks[12]{};
    int used = 0, releases = 0;
    bool round = false, checkBlockFive = true;
    int wholeRecordBytes[12]{};
    void* blockAlloc(int n) override {
        int i = used++;
        assert(i < 12);
        if (!requests[i]) requests[i] = n;
        bytes[i] = n;
        blocks[i] = bhkMemoryAllocator::blockAlloc(n + 16);
        std::memset(blocks[i], 0xa5, n + 16);
        return blocks[i];
    }
    void* bufAlloc(int& n) override {
        requests[used] = n;
        if (round) n += 16;
        return blockAlloc(n);
    }
    void blockFree(void* p, int n) override {
        int i = 0;
        while (i < used && blocks[i] != p) ++i;
        assert(p && i < used);
        // DB06C0 returns whole-record capacity; check the actual allocation guard separately.
        assert(n == (wholeRecordBytes[i] ? wholeRecordBytes[i] : bytes[i]));
        for (int j = 0; j < 16; ++j)
            assert(static_cast<unsigned char*>(p)[bytes[i] + j] == 0xa5);
        if (checkBlockFive && i == 5) assert(*static_cast<unsigned*>(p) == 0);
        freed[releases++] = i;
        blocks[i] = nullptr;
        bhkMemoryAllocator::blockFree(p, n);
    }
};

__declspec(noinline) static void slots(hkpBroadPhase& phase, int count) {
    assert(phase.getType() == hkpBroadPhase::BROADPHASE_16BIT);
    assert(phase.GetBroadphaseType() == count - 1);
    assert(phase.GetAabbCacheSize() == 60);
    phase.ClearBroadPhase();
    assert(phase.GetBroadphaseType() == count - 1);
    hkVector4 low, high, factors, a, b;
    low.m_vComponents = _mm_setr_ps(123.f, 51.f, 9.f, 12.f);
    high.m_vComponents = _mm_setr_ps(2.f, 3.f, 4.f, 5.f);
    factors.m_vComponents = _mm_setr_ps(100.f, 101.f, 102.f, 103.f);
    phase.Set32BitOffsetAndScale(low, high, factors);
    phase.GetOffsetLowHigh32Bit(a, b);
    assert(!std::memcmp(&a, &low, 16) && !std::memcmp(&b, &high, 16));
    auto& sweep = static_cast<hkp3AxisSweep&>(phase);
    assert(!std::memcmp(&sweep.m_scale32bit, &factors, 16));
    assert(sweep.offset.m128_f32[3] == 0 && sweep.scale.m128_f32[3] == 0);
    assert(sweep.m_offsetHigh.m128_f32[3] == 0);
    assert(sweep.m_offsetHigh.m128_f32[0] == 123.f + 132.f / 65532.f);
    phase.GetWorldExtents(a, b);
    assert(a.m_vComponents.m128_f32[0] == -123 && a.m_vComponents.m128_f32[1] == -51);
    assert(a.m_vComponents.m128_f32[2] == -9 && std::signbit(a.m_vComponents.m128_f32[3]));
    const float wanted[] = {9, 75, 12, 65532};
    for (int i = 0; i != 4; ++i)
        assert(std::fabs(b.m_vComponents.m128_f32[i] - wanted[i]) < (i == 3 ? .01f : .0001f));
}

static void check(int count, int shift, bool round) {
    Heap heap;
    heap.round = round;
    hkMemoryRouter::getInstance().setHeap(&heap);
    hkVector4 lo, hi;
    const float values[] = {-123.f, -51.f, -9.f, 3.f, 9.f, 75.f, 12.f, 7.f};
    std::memcpy(&lo, values, 16);
    std::memcpy(&hi, values + 4, 16);
    auto* s = static_cast<hkp3AxisSweep*>(hk3AxisSweep16CreateBroadPhase(lo, hi, count));
    assert(s->m_memSizeAndFlags == 0xe0 && s->m_referenceCount == 1);
    assert(!s->m_lock && s->m_kMultiThreadCheck.count == 0x8000);
    assert(!std::memcmp(s->m_aabb, &lo, 16) && !std::memcmp(s->highBound, &hi, 16));
    auto* raw = reinterpret_cast<unsigned char*>(s);
    for (int i = 0x40; i < 0xa0; ++i) assert(raw[i] == (i < 0x70 ? 0 : 0xa5));
    unsigned correction;
    std::memcpy(&correction, &s->m_intToFloatFloorCorrection, 4);
    assert(correction == 0xbb800400u);
    const int power = 1 << shift;
    assert(s->unkD4 == shift && s->m_iMarkerCount == power - 1 && s->nodeCount == power);
    assert(heap.requests[0] == 224 && heap.requests[1] == 255 * 16);
    assert(heap.requests[2] == (2 * power + 510) * 4);
    assert(heap.requests[3] == 2048 && heap.requests[4] == 2048);
    const auto& root = s->nodes[0];
    assert(!root.m_usValue00 && !root.m_usValue02 && !root.m_usValue08 && !root.unk0C);
    assert(root.m_usValue04 == 1 && root.m_usValue06 == 1 && root.m_usValue0A == 2 * power - 1);
    for (int a = 0; a < 3; ++a) {
        int last = (a ? 2 : 2 * power) - 1;
        assert(s->m_kAxisEndPoints[a].m_iElementCount == last + 1);
        auto* p = reinterpret_cast<hkp3AxisSweep::EndPoint*>(s->m_kAxisEndPoints[a].m_data);
        assert(!p[0].m_uiFilterValue && !p[0].m_usIndex);
        assert(p[last].m_uiFilterValue == 0xfffd && !p[last].m_usIndex);
    }
    auto* markers = static_cast<FnvSweepMarker*>(s->unkD8);
    assert((markers == nullptr) == (power == 1));
    if (markers) {
        assert(heap.requests[5] == power * 16);
        assert(static_cast<char*>(s->unkD8) == static_cast<char*>(heap.blocks[5]) + 16);
    }
    for (int i = 1; i < power; ++i) {
        auto& m = markers[i - 1];
        auto& n = s->nodes[i];
        int v = i << (16 - shift);
        assert(m.node == i && m.value == v && !m.overlaps.m_data && !m.overlaps.m_iElementCount);
        assert(m.overlaps.m_iCapacityState == int(0x80000000));
        assert(!n.m_usValue00 && !n.m_usValue02 && n.m_usValue04 == 1 && n.m_usValue06 == 1);
        assert(n.m_usValue08 == 2*i - 1 && n.m_usValue0A == 2*i && n.unk0C == (i - 1)*16 + 1);
        assert(s->axis0[2*i-1].m_uiFilterValue == v && s->axis0[2*i].m_uiFilterValue == v + 1);
        assert(s->axis0[2*i-1].m_usIndex == i && s->axis0[2*i].m_usIndex == i);
    }
    unsigned short borrowed = 42;
    if (power == 8) {
        markers[1].overlaps.m_data = &borrowed;
        for (int i : {0, 2}) {
            auto& list = markers[i].overlaps;
            list.m_data = static_cast<unsigned short*>(heap.blockAlloc(6));
            list.m_iCapacityState = 0x40000003;
            list.m_iElementCount = 1;
        }
    }
    slots(*s, power);
    delete s;
    assert(borrowed == 42 && heap.releases == heap.used);
    int pos = 0;
    if (power == 256 && !round) assert(heap.freed[pos++] == 1);
    if (power == 8) assert(heap.freed[pos++] == 6 && heap.freed[pos++] == 7);
    if (markers) assert(heap.freed[pos++] == 5);
    for (int i : {4, 3, 2, (power == 256 && !round) ? 6 : 1, 0}) assert(heap.freed[pos++] == i);
    assert(pos == heap.used);
    hkMemoryRouter::getInstance().setHeap(nullptr);
}

__declspec(noinline) static void boxes(hkpBroadPhase& phase) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    s.scale = _mm_setr_ps(2, 4, 8, 0);
    s.offset = _mm_setr_ps(1, 2, 3, 4);
    // Retain the root and three markers, then add two non-marker nodes.
    for (int a = 0; a < 3; ++a) {
        auto& axis = s.m_kAxisEndPoints[a];
        auto* ep = reinterpret_cast<hkp3AxisSweep::EndPoint*>(axis.m_data);
        for (int i = 0; i <= 9; ++i)
            ::new (ep + i) hkp3AxisSweep::EndPoint{static_cast<unsigned short>(i + 8 * (1 << a)), 0};
        axis.m_iElementCount = 10;
    }
    ::new (s.nodes + 4) hkp3AxisSweep::Node{2, 3, 6, 7, 1, 5, 0};
    ::new (s.nodes + 5) hkp3AxisSweep::Node{6, 7, 9, 9, 5, 9, 2};
    s.nodeCount = 6;
    hkpBroadPhaseHandle a, b;
    a.m_id = 4;
    b.m_id = 5;
    hkAabb box;
    phase.getAabb(&a, box);
    const float corners[] = {3.5f, 2.5f, 1.375f, -4.f, 5.5f, 3.5f, 1.875f, -4.f};
    assert(!std::memcmp(&box, corners, sizeof corners));
    assert(phase.AreAabbsOverlapping(&a, &b) && phase.AreAabbsOverlapping(&b, &a));
    for (auto* lower : {&s.nodes[5].m_usValue08, &s.nodes[5].m_usValue00, &s.nodes[5].m_usValue02}) {
        ++*lower;
        assert(!phase.AreAabbsOverlapping(&a, &b) && !phase.AreAabbsOverlapping(&b, &a));
        --*lower;
    }
    hkAabb first, last, fixed[3];
    hkpBroadPhaseHandle root;
    phase.getAabb(&root, first);
    phase.getAabb(&b, last);
    for (int capacity : {1, 3}) {
        hkArray<hkAabb> out(fixed, 0, capacity);
        phase.GetAllAabbs(out);
        assert((out.m_data == fixed) == (capacity == 3));
        assert(out.m_iElementCount == 3 && phase.GetAabbCacheSize() == 108);
        assert(!std::memcmp(out.m_data, &first, sizeof first));
        assert(!std::memcmp(out.m_data + 1, &box, sizeof box));
        assert(!std::memcmp(out.m_data + 2, &last, sizeof last));
    }
}

struct Scratch final : bhkMemoryAllocator {
    alignas(16) unsigned mask[16];
    int allocations = 0, releases = 0;
    void* bufAlloc(int& bytes) override {
        assert(bytes == 48 && allocations == releases);
        ++allocations;
        bytes = 51; // partial words are not counted in the returned capacity
        std::memset(mask, 0xff, sizeof mask);
        return mask;
    }
    void bufFree(void* p, int bytes) override {
        assert(p == mask && bytes == 48 && ++releases == allocations);
        for (int i = 8; i < 16; ++i) assert(mask[i] == ~0u);
    }
};

__declspec(noinline) static void requery(hkpBroadPhase& phase, hkpBroadPhaseHandle& handle,
                                       hkArray<BroadPhaseCastCollector>& result) {
    phase.ReQuerySingleObject(&handle, result);
}

static void intervals(hkMemoryRouter& router) {
    Heap heap;
    Scratch scratch;
    router.setHeap(&heap);
    router.setTemp(&scratch);
    hkVector4 bounds;
    bounds.m_vComponents = _mm_setzero_ps();
    auto* s = static_cast<hkp3AxisSweep*>(hk3AxisSweep16CreateBroadPhase(bounds, bounds, 2));
    hkpBroadPhaseHandle handles[128];
    for (int i = 2; i != 128; ++i) {
        handles[i].m_id = i;
        ::new (s->nodes + i) hkp3AxisSweep::Node{2, 4, 5, 8, 0, 0, reinterpret_cast<unsigned>(&handles[i])};
    }
    s->nodeCount = 128;
    auto* m = static_cast<FnvSweepMarker*>(s->unkD8);
    unsigned short list[] = {2, 3, 4, 4, 5};
    m->overlaps.m_data = list;
    m->overlaps.m_iElementCount = 5;
    using Ep = hkp3AxisSweep::EndPoint;
    Ep endpoints[] = {{0,0}, {32768,1}, {32768,3}, {32768,6}, {32769,1}, {32771,5},
                      {32772,2}, {32774,34}, {32775,3}, {32776,127}, {32777,2}, {65533,0}};
    std::memcpy(s->axis0, endpoints, sizeof endpoints);
    s->m_axis0.m_iElementCount = 12;
    s->nodes[1].m_usValue0A = 4;
    s->nodes[2].m_usValue08 = 6;
    s->nodes[2].m_usValue0A = 10;
    s->nodes[2].unk0C = 0; // pair A must be the argument, not this payload
    s->nodes[6].m_usValue02 = 9; // outside Z
    s->nodes[127].unk0C = 1; // marker, not an object
    BroadPhaseCastCollector original[3] = {{handles, handles + 1}};
    for (int capacity : {1, 3}) {
        hkArray<BroadPhaseCastCollector> out(original, 1, capacity);
        requery(*s, handles[2], out);
        assert(scratch.mask[0] == ((1u << 3) | (1u << 6)));
        assert(scratch.mask[1] == 4 && !scratch.mask[2] && scratch.mask[3] == 0x80000000u);
        for (int i = 4; i < 8; ++i) assert(!scratch.mask[i]);
        assert(out.m_iElementCount == 3 && (out.m_data == original) == (capacity == 3));
        assert(out.m_data[0].m_kPointA == handles && out.m_data[0].m_kPointB == handles + 1);
        assert(out.m_data[1].m_kPointA == handles + 2 && out.m_data[1].m_kPointB == handles + 3);
        assert(out.m_data[2].m_kPointA == handles + 2 && out.m_data[2].m_kPointB == handles + 34);
    }
    // Bucket zero starts at endpoint one. Clear exactly one 16-byte block at 127.
    alignas(16) unsigned mask[8];
    std::memset(mask, 0xff, sizeof mask);
    s->nodes[2].m_usValue0A = 9;
    s->setBitsBasedOnXInterval(127, 10, &s->nodes[2], 2, mask);
    assert(mask[0] == ((1u << 3) | (1u << 5) | (1u << 6)));
    assert(mask[1] == 4 && !mask[2] && !mask[3] && mask[4] == ~0u);
    delete s;
    assert(scratch.allocations == 2 && scratch.releases == 2);
    assert(heap.used == 8 && heap.releases == 8 && heap.requests[6] == 16 && heap.requests[7] == 32);
    router.setTemp(nullptr);
    router.setHeap(nullptr);
}

static void checkEndpoints(const hkp3AxisSweep& s, unsigned yzBoundary = 0) {
    for (int a = 0; a != 3; ++a) {
        const auto& axis = s.m_kAxisEndPoints[a];
        auto* data = reinterpret_cast<hkp3AxisSweep::EndPoint*>(axis.m_data);
        assert(axis.m_iElementCount == 2 * (s.nodeCount - (a ? s.m_iMarkerCount : 0)));
        for (int i = 0; i < axis.m_iElementCount; ++i) {
            const auto& ep = data[i];
            assert(ep.m_usIndex < s.nodeCount);
            const auto& n = s.nodes[ep.m_usIndex];
            const bool high = ep.m_uiFilterValue & 1;
            const unsigned pos = a == 0 ? (high ? n.m_usValue0A : n.m_usValue08)
                               : a == 1 ? (high ? n.m_usValue04 : n.m_usValue00)
                                        : (high ? n.m_usValue06 : n.m_usValue02);
            assert(i == pos);
            if (!i || i == axis.m_iElementCount - 1) {
                assert(ep.m_usIndex == (a ? yzBoundary : 0) && ep.m_uiFilterValue == (i ? 0xfffd : 0));
            } else {
                assert(data[i-1].m_uiFilterValue <= ep.m_uiFilterValue);
                if (data[i-1].m_uiFilterValue == ep.m_uiFilterValue)
                    assert(data[i-1].m_usIndex < ep.m_usIndex);
            }
        }
    }
}

static hkAabbUint32 packedBox(unsigned low, unsigned high) {
    hkAabbUint32 box{};
    for (int i = 0; i < 3; ++i) {
        box.m_kMinimumCorner[i] = (i ? 10u : low) << 15;
        box.m_kMaximumCorner[i] = (i ? 100u : high) << 15;
    }
    return box;
}

__declspec(noinline) static void edit(hkpBroadPhase& phase) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    auto& list = static_cast<FnvSweepMarker*>(s.unkD8)->overlaps;
    hkVector4 bias, scale;
    bias.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(bias, bias, scale);
    hkAabb box;
    box.m_kMinimumCorner.m_vComponents = _mm_setr_ps(100, 10, 10, 0);
    box.m_kMaximumCorner.m_vComponents = _mm_setr_ps(50000, 100, 100, 0);
    hkpBroadPhaseHandle a, b, c;
    hkArray<BroadPhaseCastCollector> pairs;
    phase.addObject(&a, box, pairs);
    assert(a.m_id == 2 && !pairs.m_iElementCount);
    assert(s.axis0[1].m_uiFilterValue == 100 && s.axis0[4].m_uiFilterValue == 50001);
    checkEndpoints(s);
    phase.addObject(&b, packedBox(101, 50000), pairs);
    assert(b.m_id == 3 && pairs.m_iElementCount == 1);
    assert(pairs.m_data[0].m_kPointA == &b && pairs.m_data[0].m_kPointB == &a);
    phase.addObject(&c, box, pairs);
    assert(c.m_id == 4 && pairs.m_iElementCount == 3 && list.m_iElementCount == 3);
    for (int i = 0; i < 3; ++i) assert(list.m_data[i] == i + 2);
    checkEndpoints(s);
    pairs.m_iElementCount = 0;
    phase.RemoveBroadPhaseObject(&a, pairs);
    assert(pairs.m_iElementCount == 2 && pairs.m_data[0].m_kPointB == &b && pairs.m_data[1].m_kPointB == &c);
    assert(a.m_id == 2 && c.m_id == 2 && b.m_id == 3);
    assert(list.m_iElementCount == 2 && list.m_data[0] == 2 && list.m_data[1] == 3);
    checkEndpoints(s);
    pairs.m_iElementCount = 0;
    phase.ReQuerySingleObject(&c, pairs);
    assert(pairs.m_iElementCount == 1 && pairs.m_data[0].m_kPointB == &b);
    phase.RemoveBroadPhaseObject(&b, pairs);
    phase.RemoveBroadPhaseObject(&c, pairs);
    assert(!list.m_iElementCount && s.nodeCount == 2);
    checkEndpoints(s);
}

static void growth(hkpBroadPhase& phase) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    hkpBroadPhaseHandle handles[260];
    hkArray<BroadPhaseCastCollector> pairs;
    for (int i = 0; i < 260; ++i) {
        phase.addObject(&handles[i], packedBox(2 + 8*i, 4 + 8*i), pairs);
        assert(handles[i].m_id == i + 1 && !pairs.m_iElementCount);
    }
    assert(s.nodeCapacity >= 261 && s.m_axis0.m_iCapacityState >= 522);
    checkEndpoints(s);
    for (int i = 0; i < 260; ++i) {
        phase.RemoveBroadPhaseObject(&handles[i], pairs);
        assert(s.nodeCount == 260 - i && !pairs.m_iElementCount);
        checkEndpoints(s);
    }
}

struct QueryCollector final : hkpBroadPhaseCastCollector {
    const hkpBroadPhaseHandle* results[132]{};
    int count = 0;
    float ReleaseCollector(const hkpBroadPhaseHandle* handle, int index) override {
        assert(index == 0 && count < 132);
        results[count++] = handle;
        return count & 1 ? 0.f : -1.f;
    }
};

__declspec(noinline) static void cacheQueries(hkpBroadPhase& phase, const hkpBroadPhaseHandle* objects) {
    const void* empty = nullptr;
    hkpCollidable a(empty, empty, 0), b(empty, empty, 0), c(empty, empty, 0);
    hkpCollidable* collidables[] = {&c, &a, &b};
    const int order[] = {2, 0, 1};
    for (int i = 0; i < 3; ++i)
        std::memcpy(collidables[i]->m_broadPhaseHandle.pad0, &objects[order[i]].m_id, 4);
    auto& stack = hkMemoryRouter::getInstance().stack();
    alignas(128) unsigned char scratch[256];
    std::memset(scratch, 0x65, sizeof scratch);
    stack.m_next = scratch;
    assert(phase.GetAabbCacheSize() == 36 + 24 * 131);
    for (int n : {0, 3}) {
        alignas(16) unsigned char left[160], right[160];
        std::memset(left, 0x57, sizeof left);
        std::memset(right, 0x57, sizeof right);
        hkArrayBase<hkpCollidable*> list(collidables, n, 3);
        phase.CalcAabbCache(list, reinterpret_cast<hkpBroadPhaseAabbCache*>(left));
        assert(stack.m_next.val() == scratch);
        for (unsigned i = n * 4; i < sizeof scratch; ++i) assert(scratch[i] == 0x65);
        hkAabb box;
        box.m_kMinimumCorner.m_vComponents = _mm_setr_ps(30000, 50, 50, 0);
        box.m_kMaximumCorner.m_vComponents = _mm_setr_ps(n ? 32784.f : 31000.f, 50, 50, 0);
        phase.CalcAabbCache(box, reinterpret_cast<hkpBroadPhaseAabbCache*>(right));
        int size = 2 * n + 2;
        for (auto* raw : {left, right}) {
            auto* axes = reinterpret_cast<hkArrayBase<unsigned>*>(raw);
            for (int i = 0; i < 3; ++i) {
                auto& axis = axes[i];
                assert(axis.m_iElementCount == size && unsigned(axis.m_iCapacityState) == (0x80000000u | size));
                auto* data = reinterpret_cast<unsigned*>(raw + 36) + i * size;
                assert(data == axis.m_data && !data[0] && data[size - 1] == 0xfffc);
                for (int j = 0; j < n; ++j) {
                    const unsigned id = objects[j].m_id << 16;
                    assert(data[1 + (i ? j : j*2)] == (id | (i ? 10 : 32768 + j*8)));
                    assert(data[2 + (i ? n+j-1 : j*2)] == (id | (i ? 101 : 32773 + j*8)));
                }
            }
            for (unsigned i = 36 + 12 * size; i < sizeof left; ++i) assert(raw[i] == 0x57);
        }
        assert(!std::memcmp(left + 36, right + 36, 12 * size));
    }
    stack.m_next = nullptr;
}

__declspec(noinline) static void query(hkpBroadPhase& phase) {
    auto& sweep = static_cast<hkp3AxisSweep&>(phase);
    hkVector4 zero, scale;
    zero.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(zero, zero, scale);
    hkpBroadPhaseHandle objects[130];
    auto check = [&](float x, float y, float z, float high, int first, int count) {
        hkAabb box;
        box.m_kMinimumCorner.m_vComponents = _mm_setr_ps(x, y, z, 1000);
        box.m_kMaximumCorner.m_vComponents = _mm_setr_ps(high, y, z, -1000);
        BroadPhaseCastCollector borrowed[] = {{objects, objects}};
        hkArray<BroadPhaseCastCollector> pairs(borrowed, 1, 1);
        phase.FindOverlappingPairs(box, pairs);
        QueryCollector collector;
        sweep.CollectAabbCastResults(box, &collector);
        assert(collector.count == count && pairs.m_iElementCount == count + 1);
        assert(pairs.m_data[0].m_kPointA == objects && pairs.m_data[0].m_kPointB == objects);
        assert((pairs.m_data == borrowed) == (count == 0));
        for (int i = 0; i < count; ++i) {
            assert(!pairs.m_data[i + 1].m_kPointA);
            assert(pairs.m_data[i + 1].m_kPointB == objects + first + i);
            assert(collector.results[i] == objects + first + i);
        }
    };
    check(-100, 50, 50, 80000, 0, 0);
    hkArray<BroadPhaseCastCollector> pairs;
    for (int i = 0; i < 130; ++i) {
        const unsigned x = 32768 + 8*i;
        phase.addObject(objects + i, packedBox(x, x + 4), pairs);
    }
    assert(!pairs.m_iElementCount);
    check(-100, 50, 50, 80000, 0, 130);
    check(32768, 10, 100, 32768, 0, 1);
    check(32772, 100, 10, 32772, 0, 1);
    check(32774, 10, 100, 32774, 0, 0);
    check(32776, 20, 20, 32800, 1, 4);
    check(32776, 102, 20, 32800, 0, 0);
    check(32776, 20, 6, 32800, 0, 0);
    cacheQueries(phase, objects);
    for (int i = 129; i >= 0; --i) phase.RemoveBroadPhaseObject(objects + i, pairs);
    check(0, 50, 50, 65532, 0, 0);
}

template<int A>
static void remapAxis() {
    using Sweep = hkp3AxisSweep;
    Sweep::EndPoint data[] = {{0,0}, {10,4}, {14,1}, {16,2}, {20,3}, {21,4},
                              {25,2}, {29,3}, {45,1}, {0xfffd,0}, {111,222}};
    Sweep::Axis axis{reinterpret_cast<UnsignedShortPair*>(data), 10, int(0x8000000a)};
    Sweep::Node nodes[3], expected[3];
    std::memset(nodes, 0xac, sizeof nodes);
    std::memcpy(expected, nodes, sizeof nodes);
    int map[] = {0, -1, 2, -7, 1};
    const Sweep::EndPoint want[] = {{0,0}, {10,1}, {16,2}, {21,1}, {25,2}, {0xfffd,0}};
    for (int i = 0; i < 6; ++i) {
        auto& n = expected[want[i].m_usIndex];
        bool high = want[i].m_uiFilterValue & 1;
        if (A == 0) (high ? n.m_usValue0A : n.m_usValue08) = i;
        if (A == 1) (high ? n.m_usValue04 : n.m_usValue00) = i;
        if (A == 2) (high ? n.m_usValue06 : n.m_usValue02) = i;
    }
    axis.removeBatch<A>(nodes, hkArrayBase<int>(map, 5, 5));
    assert(axis.m_iElementCount == 6 && unsigned(axis.m_iCapacityState) == 0x8000000a);
    assert(!std::memcmp(data, want, sizeof want) && !std::memcmp(nodes, expected, sizeof nodes));
    assert(data[10].m_uiFilterValue == 111 && data[10].m_usIndex == 222);
    int drop[] = {-1, -1, -1};
    axis.removeBatch<A>(nodes, hkArrayBase<int>(drop, 3, 3));
    axis.removeBatch<A>(nodes, hkArrayBase<int>());
    assert(!axis.m_iElementCount && !std::memcmp(nodes, expected, sizeof nodes));
}

template<int A>
static void mergeAxis(hkMemoryRouter& router, bool grow, bool equalLimit) {
    using Sweep = hkp3AxisSweep;
    using Ep = Sweep::EndPoint;
    Heap heap;
    heap.round = true;
    router.setHeap(&heap);
    Ep storage[11] = {{0,0}, {10,1}, {12,2}, {19,1}, {31,2}, {0xfffd,0}};
    storage[10] = {111,222};
    const unsigned short last = equalLimit ? 0xfffd : 19;
    const Ep batch[] = {{0,3}, {10,4}, {15,3}, {last,4}};
    const Ep want[] = {{0,0}, {0,3}, {10,1}, {10,4}, {12,2}, {15,3},
                       {19,1}, {last,4}, {31,2}, {0xfffd,0}};
    Ep expected[10];
    std::memcpy(expected, want, sizeof want);
    if (equalLimit) {
        expected[7] = want[8];
        expected[8] = want[7];
    }
    Sweep::Axis axis{reinterpret_cast<UnsignedShortPair*>(storage), 6,
                     int(grow ? 0x80000006u : 0x8000000au)};
    Sweep::Node nodes[5], after[5];
    std::memset(nodes, 0xac, sizeof nodes);
    std::memcpy(after, nodes, sizeof nodes);
    auto write = [&](int i) {
        auto& n = after[expected[i].m_usIndex];
        bool high = expected[i].m_uiFilterValue & 1;
        if (A == 0) (high ? n.m_usValue0A : n.m_usValue08) = i;
        if (A == 1) (high ? n.m_usValue04 : n.m_usValue00) = i;
        if (A == 2) (high ? n.m_usValue06 : n.m_usValue02) = i;
    };
    int split = axis.insertTail(nodes, A, batch, 4);
    assert(split == (equalLimit ? 9 : 8) && axis.m_iElementCount == 10);
    for (int i = split; i < 10; ++i) write(i);
    assert(!std::memcmp(nodes, after, sizeof nodes));
    axis.mergeBackward<A>(nodes, split, batch, 4);
    for (int i = 1; i < split; ++i) write(i);
    assert(!std::memcmp(nodes, after, sizeof nodes));
    assert(!std::memcmp(axis.m_data, expected, sizeof expected));
    assert(storage[10].m_uiFilterValue == 111 && storage[10].m_usIndex == 222);
    if (grow) {
        assert(heap.used == 1 && heap.requests[0] == 48 && axis.m_iCapacityState == 16);
        assert(storage[5].m_uiFilterValue == 0xfffd && storage[5].m_usIndex == 0);
    } else {
        assert(!heap.used && unsigned(axis.m_iCapacityState) == 0x8000000a);
    }
    releaseSweepArray(axis, sizeof(Ep));
    assert(heap.releases == heap.used);
    router.setHeap(nullptr);
}

static void radix(hkMemoryRouter& router) {
    SweepSortKey keys[] = {{0x100,9}, {0xff,8}, {1,7}, {0xff,6}, {0x8000,5},
                           {0xffff,4}, {0xffff,3}, {0xffff,2}, {111,222}};
    SweepSortKey scratch[9]{};
    const unsigned low[] = {9,5,7,8,6,4,3,2}, full[] = {7,8,6,9,5,4,3,2};
    sortSweepKeys(keys, 0, scratch);
    sortSweepKeys(keys, (5 + 3) & ~3, scratch);
    for (int i = 0; i < 8; ++i) {
        assert(scratch[i].idx == low[i] && keys[i].idx == full[i]);
        assert(!i || keys[i-1].key <= keys[i].key);
    }
    assert(keys[8].key == 111 && keys[8].idx == 222 && !scratch[8].key && !scratch[8].idx);

    Heap temp;
    temp.round = true;
    temp.wholeRecordBytes[2] = 5 * sizeof(S06c0_Rec); // 176 allocated, five complete records.
    router.setTemp(&temp);
    const unsigned values[] = {0x80000001u,1,0,0x10001,1,0xffffffff,0xffffffff,0xffffffff};
    const int order[] = {2,1,4,3,0,5,6,7};
    S06c0_Rec records[8], original[8];
    for (int i = 0; i < 8; ++i) {
        std::memset(&records[i], i + 1, sizeof records[i]);
        records[i].first.x = values[i];
    }
    std::memcpy(original, records, sizeof records);
    SortRecordsByKey(records, 5);
    for (int i = 0; i < 8; ++i)
        assert(!std::memcmp(records + i, original + order[i], sizeof records[i]));
    assert(temp.used == 3 && temp.releases == 3 && temp.requests[0] == 64 &&
           temp.requests[1] == 64 && temp.requests[2] == 160);
    assert(temp.bytes[2] == 176 && temp.freed[0] == 1 && temp.freed[1] == 2 && temp.freed[2] == 0);
    router.setTemp(nullptr);
}

static void batchPairs(hkp3AxisSweep& sweep) {
    using Node = hkp3AxisSweep::Node;
    hkpBroadPhaseHandle handles[5];
    auto node = [&](unsigned short lo, unsigned short hi, int i) -> Node {
        handles[i].m_id = 9 + i;
        return {4, 8, 8, 12, lo, hi, reinterpret_cast<unsigned>(&handles[i])};
    };
    const Node end{0, 0, 0, 0, 0xffff, 0, 0};
    const Node marker{0, 0, 16, 16, 7, 8, 1};
    Node a[] = {node(1, 9, 0), node(3, 7, 1), node(4, 6, 2), end};
    a[2].m_usValue00 = 9; // disjoint Y
    Node b[] = {node(1, 5, 3), node(2, 3, 4), marker, end};
    hkArray<BroadPhaseCastCollector> out;
    auto check = [&](int pos, int i, int j) {
        assert(out.m_data[pos].m_kPointA == handles + i);
        assert(out.m_data[pos].m_kPointB == handles + j);
    };
    hkp3AxisSweep::collide1Axis(&sweep, a, 3, out);
    assert(out.m_iElementCount == 1);
    check(0, 0, 1);
    auto& list = static_cast<FnvSweepMarker*>(sweep.unkD8)->overlaps;
    assert(!list.m_iElementCount);
    sweep.collide1Axis(a, 3, b, 3, 0, out);
    assert(out.m_iElementCount == 4);
    check(1, 0, 3);
    check(2, 0, 4);
    check(3, 1, 3);
    assert(list.m_iElementCount == 1 && list.m_data[0] == 9);
    Node early[] = {marker, end};
    early[0].m_usValue08 = 0;
    early[0].m_usValue04 = 8; // include a[1], exclude a[2] starting at Y=9
    sweep.collide1Axis(a + 1, 2, early, 1, 0, out);
    assert(list.m_iElementCount == 2 && list.m_data[1] == 10);
    sweep.collide1Axis(a, 3, b + 2, 1, 1, out);
    assert(list.m_iElementCount == 2);
    sweep.collide1Axis(a, 3, b + 2, 1, 2, out);
    assert(list.m_iElementCount == 1 && list.m_data[0] == 10);
    sweep.collide1Axis(a + 1, 2, early, 1, 2, out);
    assert(!list.m_iElementCount && out.m_iElementCount == 4);
    sweep.collide1Axis(a, 3, &end, 0, 1, out);
    Node single[] = {a[0], marker, end};
    hkp3AxisSweep::collide1Axis(&sweep, single, 2, out);
    assert(out.m_iElementCount == 4);
}

__declspec(noinline) static void batchEdit(hkpBroadPhase& phase) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    hkVector4 bias, scale;
    bias.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(bias, bias, scale);
    hkArray<BroadPhaseCastCollector> pairs;
    hkArrayBase<hkpBroadPhaseHandle*> empty;
    hkArrayBase<hkAabb> noBoxes;
    phase.UpdatePairs(empty, noBoxes, pairs);
    const int base = 1 + s.m_iMarkerCount;
    assert(s.nodeCount == base && !pairs.m_iElementCount);
    hkpBroadPhaseHandle handles[6];
    phase.addObject(handles, packedBox(100, 200), pairs);
    hkAabb boxes[5];
    hkpBroadPhaseHandle* input[5];
    for (int i = 0; i < 5; ++i) {
        input[i] = handles + i + 1;
        boxes[i].m_kMinimumCorner.m_vComponents = _mm_setr_ps(100, 10, 10, 0);
        boxes[i].m_kMaximumCorner.m_vComponents = _mm_setr_ps(200, 100, 100, 0);
    }
    boxes[2].m_kMinimumCorner.m_vComponents.m128_f32[1] = 500;
    boxes[2].m_kMaximumCorner.m_vComponents.m128_f32[1] = 600;
    phase.UpdatePairs({input, 5, 5}, {boxes, 5, 5}, pairs);
    checkEndpoints(s);
    assert(s.nodeCount == base + 6 && pairs.m_iElementCount == 10);
    auto expect = [&](int pos, int i, int j) {
        assert(pairs.m_data[pos].m_kPointA == handles + i);
        assert(pairs.m_data[pos].m_kPointB == handles + j);
    };
    int k = 0;
    for (int i : {1,2,4,5})
        for (int j : {1,2,4,5}) if (i < j) expect(k++, i, j);
    for (int i : {1,2,4,5}) expect(k++, i, 0);
    for (int i = 0; i < 6; ++i) assert(handles[i].m_id == base + i);
    pairs.m_iElementCount = 0;
    hkpBroadPhaseHandle* remove[] = {handles + 5, handles + 1};
    phase.RemoveObjectBatch({remove, 2, 2}, pairs);
    checkEndpoints(s);
    assert(!handles[1].m_id && !handles[5].m_id && handles[4].m_id == base + 1);
    assert(s.nodeCount == base + 4 && pairs.m_iElementCount == 7);
    expect(0, 1, 5);
    hkpBroadPhaseHandle* rest[] = {handles + 2, handles + 4, handles + 3, handles};
    pairs.m_iElementCount = 0;
    phase.RemoveObjectBatch({rest, 4, 4}, pairs);
    assert(pairs.m_iElementCount == 3 && s.nodeCount == base);
    for (auto& h : handles) assert(!h.m_id);
    checkEndpoints(s);
    if (s.m_iMarkerCount) {
        auto& list = static_cast<FnvSweepMarker*>(s.unkD8)->overlaps;
        for (int i = 0; i < 4; ++i) phase.addObject(handles + i, packedBox(100, 50000), pairs);
        assert(list.m_iElementCount == 4);
        hkpBroadPhaseHandle* drop[] = {handles, handles + 1};
        phase.RemoveObjectBatch({drop, 2, 2}, pairs);
        assert(list.m_iElementCount == 2 && list[0] == base + 1 && list[1] == base);
        assert(handles[2].m_id == base + 1 && handles[3].m_id == base);
        checkEndpoints(s);
        phase.RemoveBroadPhaseObject(handles + 3, pairs);
        phase.RemoveBroadPhaseObject(handles + 2, pairs);
        assert(!list.m_iElementCount);
    }
}

// Cross both initial capacities, with one overlap per adjacent pair.
__declspec(noinline) static void batchGrowth(hkpBroadPhase& phase, hkMemoryRouter& router) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    auto* original = &router.temp();
    const int base = s.nodeCount;
    constexpr int count = 260;
    assert(s.nodeCapacity < base + count);
    hkpBroadPhaseHandle handles[count];
    hkpBroadPhaseHandle* input[count];
    hkAabb boxes[count];
    for (int i = 0; i < count; ++i) {
        const float x = 100.f + 20.f * i;
        boxes[i].m_kMinimumCorner.m_vComponents = _mm_setr_ps(x, 10, 10, 0);
        boxes[i].m_kMaximumCorner.m_vComponents = _mm_setr_ps(x + 24, 100, 100, 0);
        input[i] = &handles[i];
    }
    hkArray<BroadPhaseCastCollector> pairs;
    Heap add;
    add.round = true;
    add.checkBlockFive = false;
    router.setTemp(&add);
    phase.UpdatePairs({input, count, count}, {boxes, count, count}, pairs);
    router.setTemp(original);
    const int addOrder[] = {4,7,6,10,9,8,5,3,2,1,0};
    assert(add.used == 11 && add.releases == 11 && !std::memcmp(add.freed, addOrder, sizeof(addOrder)));
    assert(s.nodeCount == base + count && pairs.m_iElementCount == count - 1);
    for (int i = 0; i < count - 1; ++i) {
        assert(pairs[i].m_kPointA == &handles[i] && pairs[i].m_kPointB == &handles[i+1]);
    }
    checkEndpoints(s);
    for (int i = 0; i < count/2; ++i) {
        input[i] = &handles[2*i];
        input[count/2+i] = &handles[2*i+1];
    }
    Heap drop;
    drop.round = true;
    drop.checkBlockFive = false;
    router.setTemp(&drop);
    phase.RemoveObjectBatch({input, count/2, count/2}, pairs);
    router.setTemp(original);
    const int dropOrder[] = {2,1,7,6,5,4,3,0};
    assert(drop.used == 8 && drop.releases == 8 && !std::memcmp(drop.freed, dropOrder, sizeof(dropOrder)));
    assert(s.nodeCount == base + count/2 && pairs.m_iElementCount == 2*(count - 1));
    for (int i = 0; i < count; i += 2) {
        assert(!handles[i].m_id);
        assert(s.nodes[handles[i+1].m_id].unk0C == reinterpret_cast<unsigned>(&handles[i+1]));
    }
    checkEndpoints(s);
    phase.RemoveObjectBatch({input + count/2, count/2, count/2}, pairs);
    assert(s.nodeCount == base && pairs.m_iElementCount == 2*(count - 1));
    checkEndpoints(s);
}

__declspec(noinline) static void compact(hkpBroadPhase& phase, hkMemoryRouter& router) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    assert(s.m_iMarkerCount == 1);
    auto& marker = *static_cast<FnvSweepMarker*>(s.unkD8);
    phase.Defragment();
    // D16273 calls D11790 for markers too. Its four Y/Z stores use
    // the two boundary slots on each axis, not extra marker endpoints.
    checkEndpoints(s, 1);
    hkArray<BroadPhaseCastCollector> pairs;
    hkpBroadPhaseHandle handles[4];
    phase.addObject(handles, packedBox(40000, 55000), pairs);
    phase.addObject(handles + 1, packedBox(200, 50000), pairs);
    phase.addObject(handles + 2, packedBox(100, 50000), pairs);
    phase.addObject(handles + 3, packedBox(100, 300), pairs);
    assert(marker.overlaps.m_iElementCount == 2);
    auto* original = &router.temp();
    Heap scratch;
    scratch.round = true;
    router.setTemp(&scratch);
    phase.Defragment();
    router.setTemp(original);
    assert(scratch.used == 3 && scratch.releases == 3);
    const int sizes[] = {96,24,24}, order[] = {2,1,0};
    assert(!std::memcmp(scratch.requests, sizes, sizeof sizes));
    assert(!std::memcmp(scratch.freed, order, sizeof order));
    for (int pass = 0; pass < 2; ++pass) {
        checkEndpoints(s, 4);
        assert(handles[2].m_id == 1 && handles[3].m_id == 2 && handles[1].m_id == 3);
        assert(marker.node == 4 && handles[0].m_id == 5);
        assert(marker.overlaps.m_iElementCount == 2 && marker.overlaps[0] == 3 && marker.overlaps[1] == 1);
        if (!pass) phase.Defragment();
    }
    for (auto& handle : handles) phase.RemoveBroadPhaseObject(&handle, pairs);
    assert(marker.overlaps.m_iElementCount == 0 && marker.node == 1);
    checkEndpoints(s, 1);
}

__declspec(noinline) static void crossings(hkpBroadPhase& phase, bool packed) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    hkVector4 zero, scale;
    zero.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(zero, zero, scale);
    hkArray<BroadPhaseCastCollector> added, removed;
    hkpBroadPhaseHandle h[3];
    hkpBroadPhaseHandle* input[] = {h, h+1, h+2};
    phase.UpdateAabbs(nullptr, nullptr, 0, added, removed);
    phase.UpdateAabbsUint32(nullptr, nullptr, 0, added, removed);
    auto box = [](int axis, int lo, int hi) {
        auto b = packedBox(10, 100);
        b.m_kMinimumCorner[axis] = lo << 15;
        b.m_kMaximumCorner[axis] = hi << 15;
        return b;
    };
    auto move = [&](int axis, int lo, int hi, int n = 1) {
        hkAabb f[3];
        hkAabbUint32 p[3];
        for (int i = 0; i < n; ++i) {
            p[i] = box(axis, lo + i*200, hi + i*200);
            f[i].m_kMinimumCorner.m_vComponents = _mm_set1_ps(10);
            f[i].m_kMaximumCorner.m_vComponents = _mm_set1_ps(100);
            f[i].m_kMinimumCorner.m_vComponents.m128_f32[axis] = float(lo + i*200);
            f[i].m_kMaximumCorner.m_vComponents.m128_f32[axis] = float(hi + i*200);
        }
        added.m_iElementCount = removed.m_iElementCount = 0;
        if (packed) phase.UpdateAabbsUint32(input, p, n, added, removed);
        else phase.UpdateAabbs(input, f, n, added, removed);
        checkEndpoints(s);
    };
    auto expect = [&](const hkArray<BroadPhaseCastCollector>& out, int first, int second = 0) {
        assert(out.m_iElementCount == (first ? (second ? 2 : 1) : 0));
        for (int i = 0; i < out.m_iElementCount; ++i) {
            assert(out.m_data[i].m_kPointA == h);
            assert(out.m_data[i].m_kPointB == h + (i ? second : first));
        }
    };
    for (int axis = 0; axis < 3; ++axis) {
        for (int i = 0; i < 3; ++i)
            phase.addObject(h+i, box(axis, 10 + 200*i, 100 + 200*i), added);
        move(axis, 610, 700);
        expect(added, 1, 2);
        expect(removed, 1, 2);
        move(axis, 10, 100);
        expect(added, 2, 1);
        expect(removed, 2, 1);
        move(axis, 210, 300);
        expect(added, 1);
        expect(removed, 0);
        move(axis, 210, 300);
        expect(added, 0);
        expect(removed, 0);
        move(axis, 10, 100, 3);
        expect(added, 0);
        expect(removed, 1);
        for (auto& handle : h) phase.RemoveBroadPhaseObject(&handle, removed);
        checkEndpoints(s);
        // Cross a separated box on the moving axis, once for each
        // possible separation axis. Neither crossing can report a pair.
        for (int other = 0; other < 3; ++other) {
            if (other == axis) continue;
            phase.addObject(h, box(axis, 10, 100), added);
            auto far = box(axis, 210, 300);
            far.m_kMinimumCorner[other] = 500u << 15;
            far.m_kMaximumCorner[other] = 600u << 15;
            phase.addObject(h + 1, far, added);
            move(axis, 410, 500);
            expect(added, 0);
            expect(removed, 0);
            phase.RemoveBroadPhaseObject(h + 1, removed);
            phase.RemoveBroadPhaseObject(h, removed);
        }
    }
    auto& list = static_cast<FnvSweepMarker*>(s.unkD8)->overlaps;
    phase.addObject(h, packedBox(100, 200), added);
    move(0, 100, 40000);
    assert(list.m_iElementCount == 1 && list[0] == h->m_id);
    expect(added, 0);
    move(0, 39000, 40000);
    assert(!list.m_iElementCount);
    expect(removed, 0);
    move(0, 100, 200);
    assert(!list.m_iElementCount);
    expect(added, 0);
    expect(removed, 0);
    phase.RemoveBroadPhaseObject(h, removed);
}

__declspec(noinline) static void shiftObjects(hkpBroadPhase& phase) {
    auto& s = static_cast<hkp3AxisSweep&>(phase);
    hkVector4 zero, scale, distance;
    zero.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(zero, zero, scale);
    hkArray<BroadPhaseCastCollector> pairs;
    hkpBroadPhaseHandle a, b;
    phase.addObject(&a, packedBox(40, 50), pairs);
    phase.addObject(&b, packedBox(10, 20), pairs);
    distance.m_vComponents = _mm_setr_ps(-3.75f, 3.75f, -0.75f, 42);
    phase.ShiftAllObjects(distance, distance, pairs);
    const float expected[] = {-4, 2, 0, 42};
    assert(!std::memcmp(&distance, expected, sizeof expected));
    checkEndpoints(s);
    assert(s.axis0[1].m_uiFilterValue == 6 && s.axis1[1].m_uiFilterValue == 12);
    assert(s.axis2[1].m_uiFilterValue == 10 && !pairs.m_iElementCount);
    distance.m_vComponents = _mm_setr_ps(-80, 0, 0, 0);
    phase.ShiftAllObjects(distance, distance, pairs);
    // D17722 reorders only at 0 and 0xfffd, not at 1. The clipped
    // highs retain their original scan order, unlike an ordinary move.
    const hkp3AxisSweep::EndPoint clipped[] = {{0,0},{0,1},{0,2},{1,2},{1,1},{0xfffd,0}};
    assert(s.m_axis0.m_iElementCount == 6 && !std::memcmp(s.axis0, clipped, sizeof clipped));
    assert(s.nodes[a.m_id].m_usValue08 == 1 && s.nodes[a.m_id].m_usValue0A == 4);
    assert(s.nodes[b.m_id].m_usValue08 == 2 && s.nodes[b.m_id].m_usValue0A == 3);
    assert(pairs.m_iElementCount == 1 && pairs[0].m_kPointA == &a && pairs[0].m_kPointB == &b);
    phase.RemoveBroadPhaseObject(&b, pairs);
    phase.RemoveBroadPhaseObject(&a, pairs);
    checkEndpoints(s);
    pairs.m_iElementCount = 0;
    phase.addObject(&a, packedBox(65500, 65510), pairs);
    phase.addObject(&b, packedBox(65470, 65480), pairs);
    distance.m_vComponents = _mm_setr_ps(80, 0, 0, 0);
    phase.ShiftAllObjects(distance, distance, pairs);
    const hkp3AxisSweep::EndPoint top[] = {{0,0},{65532,2},{65532,1},{65533,1},{65533,2},{65533,0}};
    assert(s.m_axis0.m_iElementCount == 6 && !std::memcmp(s.axis0, top, sizeof top));
    assert(s.nodes[a.m_id].m_usValue08 == 2 && s.nodes[a.m_id].m_usValue0A == 3);
    assert(s.nodes[b.m_id].m_usValue08 == 1 && s.nodes[b.m_id].m_usValue0A == 4);
    assert(pairs.m_iElementCount == 1 && pairs[0].m_kPointA == &b && pairs[0].m_kPointB == &a);
    phase.RemoveBroadPhaseObject(&a, pairs);
    phase.RemoveBroadPhaseObject(&b, pairs);
    checkEndpoints(s);

    // Non-integral shift, aliased input/output. Low and high offsets
    // use different scales, and W is negated twice in the returned shift.
    scale.m_vComponents = _mm_setr_ps(2, 4, 8, 16);
    phase.Set32BitOffsetAndScale(zero, zero, scale);
    pairs.m_iElementCount = 0;
    phase.addObject(&a, packedBox(10, 100), pairs);
    distance.m_vComponents = _mm_setr_ps(3.75f, -3.75f, 0.f, -8.f);
    phase.ShiftBroadPhase(distance, distance, pairs);
    const float result[] = {4, -2, -0.f, -8};
    const float low[] = {-4, 2, 0, 8};
    assert(!std::memcmp(&distance, result, sizeof result));
    assert(!std::memcmp(&s.offset, low, sizeof low) && !std::memcmp(&s.m_offsetLow32bit, low, sizeof low));
    for (int i = 0; i < 4; ++i) {
        const float inv = i == 3 ? 1.f : 1.f / scale.m_vComponents.m128_f32[i];
        assert(std::fabs(s.m_offsetHigh.m128_f32[i] - (low[i] + 1.f)) < 1.e-6f);
        assert(std::fabs(s.m_offsetHigh32bit.m128_f32[i] - (low[i] + inv)) < 1.e-6f);
    }
    assert(s.axis0[1].m_uiFilterValue == 6 && s.axis1[1].m_uiFilterValue == 12);
    assert(s.axis2[1].m_uiFilterValue == 10 && !pairs.m_iElementCount);
    phase.RemoveBroadPhaseObject(&a, pairs);
    checkEndpoints(s);
}

struct CastRecorder final : hkpBroadPhaseCastCollector {
    const hkpBroadPhaseHandle* hits[24]{};
    int indices[24]{}, count = 0;
    float limit = 1.f;
    float ReleaseCollector(const hkpBroadPhaseHandle* handle, int index) override {
        assert(count < 24);
        hits[count] = handle;
        indices[count++] = index;
        return limit;
    }
};

__declspec(noinline) static void castQueries(hkpBroadPhase& phase, hkMemoryRouter& router) {
    hkVector4 zero, scale;
    zero.m_vComponents = _mm_setzero_ps();
    scale.m_vComponents = _mm_set1_ps(32768.f);
    phase.Set32BitOffsetAndScale(zero, zero, scale);
    hkpBroadPhaseHandle h[6];
    hkArray<BroadPhaseCastCollector> pairs;
    phase.addObject(h, packedBox(90, 110), pairs);
    phase.addObject(h + 1, packedBox(80, 120), pairs);
    phase.addObject(h + 2, packedBox(150, 158), pairs);
    phase.addObject(h + 3, packedBox(150, 160), pairs);
    phase.addObject(h + 4, packedBox(200, 220), pairs);
    phase.addObject(h + 5, packedBox(40, 60), pairs);
    alignas(128) unsigned char arena[256]{};
    router.stack().m_next = arena;
    struct Endpoint { hkVector4 to; unsigned char padding[16]; } ends[2];
    ends[0].to.m_vComponents = _mm_setr_ps(240, 50, 50, 0);
    ends[1].to.m_vComponents = _mm_setr_ps(20, 50, 50, 0);
    hkpBroadPhase::RayCastBatchInput rays;
    rays.m_vFrom.m_vComponents = _mm_setr_ps(100, 50, 50, 0);
    rays.m_pCastEndpoints = &ends[0].to;
    CastRecorder all;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 5 && all.hits[0] == h && all.hits[1] == h + 1 && all.hits[4] == h + 4);
    rays.m_iCastCount = 2;
    rays.m_iEndpointStrideBytes = sizeof(Endpoint);
    all.count = 0;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 8 && all.hits[7] == h + 5 && all.indices[7] == 1);
    for (int i = 0; i < 4; ++i)
        assert(all.hits[i] == h + i / 2 && all.indices[i] == i % 2);
    CastRecorder separate[2];
    separate[0].limit = .5f;
    phase.RayCast(rays, separate, sizeof(CastRecorder));
    assert(separate[0].count == 4 && separate[1].count == 3);
    assert(separate[1].hits[2] == h + 5 && separate[1].indices[2] == 1);
    assert(router.stack().m_next.val() == arena);

    // X=150 is reached at exactly this fraction; only a strictly lower
    // collector limit should suppress the pair. The origin overlaps h[0:2].
    const float correction = static_cast<hkp3AxisSweep&>(phase).m_intToFloatFloorCorrection;
    ends[0].to.m_vComponents = _mm_setr_ps(228, 50, 50, 0);
    rays.m_iCastCount = 1;
    all.limit = (150.f - (100.f - correction)) / 128.f;
    all.count = 0;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 4);
    all.limit = std::nextafter(all.limit, 0.f);
    all.count = 0;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 2);

    // Cast to an equal-distance pair: lowering the limit at the first
    // hit must not suppress the second endpoint with that same key.
    rays.m_vFrom.m_vComponents = _mm_setr_ps(130, 50, 50, 0);
    ends[0].to.m_vComponents = _mm_setr_ps(258, 50, 50, 0);
    all.count = 0;
    all.limit = 0.f;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 2 && all.hits[0] != all.hits[1]);
    assert((all.hits[0] == h + 2 || all.hits[0] == h + 3) &&
           (all.hits[1] == h + 2 || all.hits[1] == h + 3));

    hkpBroadPhase::AabbSweepInput box;
    box.m_vFrom.m_vComponents = rays.m_vFrom.m_vComponents;
    box.m_vTo.m_vComponents = _mm_setr_ps(146, 50, 50, 0);
    box.m_vHalfExtents.m_vComponents = _mm_setr_ps(6, 2, 2, 0);
    all.count = 0;
    phase.CastSweptAabb(box, all);
    assert(all.count == 2 && all.hits[0] != all.hits[1]);
    all.count = 0;
    all.limit = 1.f;
    box.m_vFrom.m_vComponents = _mm_setr_ps(230, 50, 50, 0);
    box.m_vTo.m_vComponents = _mm_setr_ps(50, 50, 50, 0);
    phase.CastSweptAabb(box, all);
    assert(all.count == 6 && all.hits[0] == h + 4 && all.hits[5] == h + 5);

    alignas(16) unsigned char memory[256];
    auto* cache = reinterpret_cast<hkpBroadPhaseAabbCache*>(memory);
    hkAabb region;
    region.m_kMinimumCorner.m_vComponents = _mm_setr_ps(205, 50, 50, 0);
    region.m_kMaximumCorner.m_vComponents = _mm_setr_ps(210, 50, 50, 0);
    phase.CalcAabbCache(region, cache);
    box.m_pBroadPhaseAabbCache = cache;
    all.count = 0;
    phase.CastSweptAabb(box, all);
    assert(all.count == 1 && all.hits[0] == h + 4);
    rays.m_pBroadPhaseAabbCache = cache;
    rays.m_vFrom.m_vComponents = _mm_setr_ps(65532, 50, 50, 0);
    ends[0].to.m_vComponents = _mm_setr_ps(20, 50, 50, 0);
    box.m_vFrom.m_vComponents = _mm_setr_ps(100, 50, 50, 0);
    box.m_vTo.m_vComponents = _mm_setr_ps(70000, 50, 50, 0);
    box.m_vHalfExtents.m_vComponents = _mm_setr_ps(65500, 1, 1, 0);
    all.count = 0;
    phase.CastSweptAabb(box, all);
    assert(all.count == 1 && all.hits[0] == h + 4);
    all.count = 0;
    phase.RayCast(rays, &all, 0);
    assert(all.count == 1 && all.hits[0] == h + 4);
    assert(router.stack().m_next.val() == arena);
    router.stack().m_next = nullptr;
    checkEndpoints(static_cast<hkp3AxisSweep&>(phase));
}

// D61D00 and D14A60 share the same TLS router but grow through different
// allocators. Check the actual generated callers with borrowed initial storage.
static void routerUsers(hkMemoryRouter& router) {
    Heap heap, temp;
    router.setHeap(&heap);
    router.setTemp(&temp);
    struct LocalBuffer : StringBuf { char text[128]; } buf;
    static_assert(sizeof(StringBuf) == 12);
    buf.hkStringBuf_ctor();
    assert(buf.Begin() == buf.text && buf.GetCapacity() == 128);
    buf.hkStringBuf_printf("%s:%d", "short", 7);
    assert(!std::strcmp(buf.Begin(), "short:7") && !temp.used);
    buf.hkStringBuf_printf("%0200d", 1);
    assert(buf.Begin() != buf.text && buf.m_iReferenceCount == 201);
    assert(buf.Begin()[0] == '0' && buf.Begin()[199] == '1' && !buf.Begin()[200]);
    assert(temp.used == 1 && !heap.used);
    temp.bufFree(buf.Begin(), buf.GetCapacity());

    LocalVec active{};
    active.m_00 = active.m_0c;
    active.m_08 = int(0x80000100u);
    auto* ids = reinterpret_cast<ShortVec*>(&active);
    for (unsigned short i = 0; i < 256; ++i) PushShort(ids, i);
    assert(!heap.used);
    PushShort(ids, 256);
    assert(heap.used == 1 && heap.requests[0] == 1024 && active.m_00[255].v == 255);
    FreeLocalVec(active);
    assert(heap.releases == 1 && temp.releases == 1);
    router.setHeap(nullptr);
    router.setTemp(nullptr);
}

static void mutations(hkMemoryRouter& router) {
    radix(router);
    for (bool grow : {false, true}) {
        for (bool limit : {false, true}) {
            mergeAxis<0>(router, grow, limit);
            mergeAxis<1>(router, grow, limit);
            mergeAxis<2>(router, grow, limit);
        }
    }
    bhkMemoryAllocator heap, temp;
    router.setHeap(&heap);
    router.setTemp(&temp);
    hkVector4 lo, hi;
    remapAxis<0>();
    remapAxis<1>();
    remapAxis<2>();
    lo.m_vComponents = _mm_setzero_ps();
    hi.m_vComponents = _mm_set1_ps(65532.f);
    auto* phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 2);
    castQueries(*phase, router);
    delete phase;
    phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 2);
    crossings(*phase, false);
    crossings(*phase, true);
    batchEdit(*phase);
    batchPairs(static_cast<hkp3AxisSweep&>(*phase));
    edit(*phase);
    delete phase;
    phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 2);
    compact(*phase, router);
    delete phase;
    phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 0);
    phase->Defragment();
    checkEndpoints(static_cast<hkp3AxisSweep&>(*phase));
    batchEdit(*phase);
    batchGrowth(*phase, router);
    shiftObjects(*phase);
    delete phase;
    phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 0);
    growth(*phase);
    query(*phase);
    delete phase;
    phase = hk3AxisSweep16CreateBroadPhase(lo, hi, 4);
    query(*phase);
    delete phase;
    hkp3AxisSweep::Node nodes[] = {{2,3,4,5,0x8000,0x7fff,123}};
    hkp3AxisSweep::Node cut{2,2,4,4,0x8000,0x8002,456};
    relocateSweepNodes<false>(nodes, 1, &cut);
    auto& n = nodes[0];
    assert(n.m_usValue00 == 2 && n.m_usValue02 == 2 && n.m_usValue04 == 3 && n.m_usValue06 == 3);
    assert(n.m_usValue08 == 0x8000 && n.m_usValue0A == 0x7ffd && n.unk0C == 123);
    router.setTemp(nullptr);
    router.setHeap(nullptr);
}

static void lowerBounds() {
    struct Key { unsigned short value, id; };
    Key entries[83]{};
    for (int n : {0, 1, 16, 17, 18, 32, 81}) {
        for (int i = 1; i <= n; ++i)
            entries[i] = {static_cast<unsigned short>(0x7ffe + i / 3), static_cast<unsigned short>(i)};
        entries[n+1] = {0xfffd, 0};
        for (unsigned short key : {0, 1, 0x7ffe, 0x7fff, 0x8000, 0x8001, 0x8008, 0xfffc, 0xfffd}) {
            auto* expected = entries + 1;
            while (expected->value < key) ++expected;
            assert(sweepLowerBound(entries + 1, entries + n, key) == expected);
        }
    }
}

int main() {
    lowerBounds();
    hkMemoryRouter router;
    hkMemoryRouter::replaceInstance(&router);
    routerUsers(router);
    intervals(router);
    mutations(router);
    Heap heap;
    router.setHeap(&heap);
    hkVector4 bounds;
    bounds.m_vComponents = _mm_setzero_ps();
    auto* phase = hk3AxisSweep16CreateBroadPhase(bounds, bounds, 4);
    boxes(*phase);
    delete phase;
    assert(heap.used == 7 && heap.releases == 7 && heap.requests[6] == 96);
    router.setHeap(nullptr);
    for (bool round : {false, true}) {
        check(0, 0, round);
        check(1, 0, round);
        check(3, 1, round);
        check(8, 3, round);
        check(256, 8, round);
    }
    hkMemoryRouter::replaceInstance(nullptr);
}
