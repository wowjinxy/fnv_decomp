#include <cassert>
#include <cstddef>
#include <cstring>
#include <xmmintrin.h>
#include "hkMemoryRouter.h"
#include "hkArray.h"
#include "fnv_native_havok_memory.h"
#include "arrays.inl"

static_assert(sizeof(S00c70de0_ArrayLocalForm) == 12 && sizeof(ArrayVectorLocal_00c70de0) == 16);
static_assert(sizeof(MeshArray<int>) == 12 && sizeof(MeshTriangle) == 16);

struct Heap : bhkMemoryAllocator {
    int allocations = 0, releases = 0, oldBytes = 0;
    void* bufAlloc(int& bytes) override {
        ++allocations;
        bytes += 4;
        void* p = blockAlloc(bytes);
        std::memset(p, 0x5a, bytes);
        return p;
    }
    void* bufRealloc(void* old, int previous, int& bytes) override {
        oldBytes = previous;
        return hkMemoryAllocator::bufRealloc(old, previous, bytes);
    }
    void blockFree(void* p, int bytes) override {
        ++releases;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

template<int Stride>
static void checkVertexGrowth(Heap& heap) {
    struct Item { unsigned char bytes[Stride]; };
    Item input[3]{};
    input[1].bytes[Stride-1] = 0x27;
    hkArrayBase<Item> data(input, 2, 3);
    const int allocated = heap.allocations, freed = heap.releases;
    data.GrowArrayCapacity(heap, 3);
    assert(data.m_data == input && heap.allocations == allocated);
    data.GrowArrayCapacity(heap, 4);
    assert(data.m_data != input && data.getSize() == 2 && data.getCapacity() == 6 + 4/Stride);
    assert(data.m_data[1].bytes[Stride-1] == 0x27 && data.m_data[2].bytes[0] == 0x5a);
    assert(heap.releases == freed);
    const int old = data.getCapacity();
    data._setSize(heap, 2 * old + 1);
    assert(data.getSize() == 2 * old + 1 && data.getCapacity() == data.getSize() + 4/Stride);
    assert(heap.oldBytes == old * Stride && data.m_data[1].bytes[Stride-1] == 0x27);
    heap.bufFree(data.m_data, data.getCapacity() * Stride);
    assert(heap.allocations == allocated + 2 && heap.releases == freed + 2);
}

template<class T>
static void checkTagGrowth(Heap& heap) {
    T local[] = {T(12), T(63), T(47)};
    TagArray<T> values;
    values.data = local;
    values.size = 2;
    values.capacity = int(0x80000003u);
    const int freed = heap.releases;
    values.reserve(&heap, 3);
    assert(values.data == local);
    values.reserve(&heap, 5);
    assert(values.data != local && values.size == 2);
    assert(values.capacity == 6 + int(4 / sizeof(T)));
    assert(values.data[0] == T(12) && values.data[1] == T(63));
    assert(reinterpret_cast<unsigned char*>(values.data + 2)[0] == 0x5a);
    assert(heap.releases == freed && local[2] == T(47));
    values.release(&heap);
    assert(heap.releases == freed + 1 && !values.size);
}

int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        S00c70de0_ArrayLocalForm hull;
        hull.reserve(18);
        assert(hull.getCapacity() == 18 && !hull.m_iElementCount);
        ArrayVectorLocal_00c70de0 point{};
        for (int i = 0; i < 19; ++i) {
            point.component(0) = float(i);
            hull.AddBack(point);
        }
        assert(hull.getCapacity() == 36 && hull.m_iElementCount == 19);
        assert(heap.oldBytes == 18 * 16 && heap.releases == 1);
        for (int i = 0; i < 19; ++i)
            assert(hull.m_data[i].component(0) == float(i));
    }
    assert(heap.releases == 2);
    int borrowed[] = {13, 29, 41};
    MeshArray<int> map{borrowed, 2, int(0x80000003u)};
    map.reserve(&heap, 3);
    assert(map.data == borrowed && heap.allocations == 2);
    map.reserve(&heap, 4);
    assert(map.data != borrowed && map.size == 2 && map.cap == 7);
    assert(map[0] == 13 && map[1] == 29 && map[2] == 0x5a5a5a5a);
    assert(borrowed[2] == 41 && heap.releases == 2);
    map.reset();
    map.reset();
    MeshArray<MeshTriangle> faces{nullptr, 0, int(0x80000000u)};
    faces.SetSizeAndGrow(3);
    assert(faces.size == 3 && faces.cap == 3);
    faces[2] = {3, 4, 5, 11};
    faces.SetSizeAndGrow(8);
    assert(faces.cap == 8 && heap.oldBytes == 48 && faces[2].material == 11);
    faces.destroy();
    assert(heap.allocations == 5 && heap.releases == 5);
    static_assert(sizeof(CollisionAgentMapRecord) == 8 && sizeof(KeyAgentPairA) == 8);
    AgentArray agents{};
    agents.init();
    agents.reserve(4);
    auto records = agents.expandByUnchecked(4);
    assert(records == agents.m_kStorage && heap.allocations == 5);
    records[3].m_key = 42;
    agents.reserve(5);
    assert(agents.getCapacity() == 8 && agents.m_data != records);
    assert(agents.m_data[3].m_key == 42 && agents.m_iElementCount == 4);
    assert(heap.releases == 5 && records[3].m_key == 42);
    heap.bufFree(agents.m_data, 64);
    KeyAgentPairA first{37, nullptr};
    AgentPairArrayLocalForm pairs{&first, 1, int(0x80000001u)};
    pairs.AllocatePair() = {71, nullptr};
    assert(pairs[0].m_key == 37 && pairs[1].m_key == 71 && pairs.getCapacity() == 2);
    pairs.removeAt(0);
    assert(pairs.GetLogicalSize() == 1 && pairs[0].m_key == 71 && first.m_key == 37);
    heap.bufFree(pairs.m_data, 16);
    assert(heap.allocations == 7 && heap.releases == 7);
    checkVertexGrowth<1>(heap);
    checkVertexGrowth<2>(heap);
    checkVertexGrowth<4>(heap);
    checkVertexGrowth<16>(heap);
    checkVertexGrowth<224>(heap);
    checkTagGrowth<char>(heap);
    checkTagGrowth<float>(heap);
    assert(heap.allocations == 19 && heap.releases == 19);
    hkMemoryRouter::replaceInstance(nullptr);
}
