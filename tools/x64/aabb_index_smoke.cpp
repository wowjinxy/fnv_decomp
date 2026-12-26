#include <cstring>
#include <intrin.h>
#include <new>
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include "fnv_native_havok_memory.h"
#include "fnv_native_allocator.h"
#include <xmmintrin.h>
#include "hkVector4.h"
#include "hkAabb.h"
#include "fnv_win32_aabb_index.h"
using LocalM128 = __m128;
using DWORD = unsigned long;
extern LocalM128 DAT_01268460[];
#include "aabb_index.inl"

struct Heap final : bhkMemoryAllocator {
    int allocated = 0, released = 0;
    void* blockAlloc(int bytes) override {
        allocated += bytes;
        return bhkMemoryAllocator::blockAlloc(bytes);
    }
    void blockFree(void* p, int bytes) override {
        released += bytes;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};
struct Visits final : ClosestCollector {
    const TreeNode* first = nullptr;
    int count = 0;
    float distance = 0;
    float processLeaf(const TreeNode* leaf) override {
        if (!count++) first = leaf;
        return distance;
    }
};

static int traversal() {
    if (!FnvMemory::Initialize()) return 10;
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    AabbTree tree{};
    Visits visits;
    hkVector4 point;
    point.m_vComponents = _mm_setzero_ps();
    auto walk = [&] { hkVector4_ProcessEntries_00d1dbb0(&tree, point, &visits); };
    walk();
    if (visits.count) return 11;
    // Equal distances visit the second child first, so let the right
    // spine accumulate pending left leaves until the stack must grow.
    constexpr int depth = 130;
    TreeNode nodes[2 * depth + 1];
    for (int i = 0; i <= 2 * depth; ++i) {
        nodes[i].m_kBounds.m_kMinimumCorner.m_vComponents = _mm_setzero_ps();
        nodes[i].m_kBounds.m_kMaximumCorner.m_vComponents = _mm_setzero_ps();
        nodes[i].m_flags = i >= depth ? 0x80000000 : 0;
        nodes[i].m_children[0] = depth + 1 + i;
        nodes[i].m_children[1] = i + 1;
    }
    tree.m_kNodeCollection.nodes.m_iWordAt00 = reinterpret_cast<char*>(nodes);
    tree.m_pTreeNode = nodes + depth;
    walk();
    if (visits.count != 1 || visits.first != nodes + depth || heap.allocated || heap.released) return 12;
    tree.m_pTreeNode = nodes;
    visits = {};
    walk();
    if (visits.first != nodes + depth || visits.count != 1 ||
        heap.allocated != 1024 || heap.released != 1024) return 13;
    visits = {};
    visits.distance = 1.0f;
    walk();
    if (visits.count != depth + 1 || heap.allocated != 2048 || heap.released != 2048) return 14;
    visits = {};
    nodes[1].m_kBounds.m_kMinimumCorner.m_vComponents = _mm_set1_ps(2);
    nodes[1].m_kBounds.m_kMaximumCorner.m_vComponents = _mm_set1_ps(3);
    walk();
    if (visits.count != 1 || visits.first != nodes + depth + 1 || heap.allocated != 2048) return 15;
    hkMemoryRouter::replaceInstance(nullptr);
    return 0;
}

static int hits() {
    static_assert(sizeof(TreeNodeD1C) == 48 && sizeof(QueryNode) == 20);
    static_assert(offsetof(TreeD1C, m_kNodeCollection) == 0x1c &&
                  offsetof(QueryTree16, m_kNodeManager) == 0x1c);
    struct alignas(16) Job { Inner in; int guard; };
    static_assert(sizeof(Job) == 48);
    TreeD1C full{};
    QueryTree16 compact{};
    TreeNodeD1C a[2]{};
    QueryNode b[2]{};
    full.m_pTreeNode = a;
    full.m_kNodeCollection.base = reinterpret_cast<int*>(a);
    compact.m_pAabbRootNode = b;
    compact.m_kNodeManager.nodes.unk00 = reinterpret_cast<int>(b);
    compact.m_kAabbMin.m_vComponents = _mm_setzero_ps();
    compact.m_kAabbInverseScale.m_vComponents = _mm_set1_ps(1.0f / 32768);
    int leaf[2]{}, output[2][6]{};
    Job jobs[2]{};
    for (int i = 0; i < 2; ++i) {
        a[i].m_kBounds.m_kMinimumCorner.m_vComponents = _mm_setzero_ps();
        a[i].m_kBounds.m_kMaximumCorner.m_vComponents = _mm_set1_ps(1);
        a[i].m_flags = b[i].m_usNodeValue = 0x8000;
        a[i].m_next = b[i].m_iSkipNodeIndex = i ? 0x7fff : 1;
        a[i].m_data = 50 + i;
        b[i].m_kLeafData.m_ulUserData = leaf + i;
        for (auto& axis : b[i].m_iBufferSize.m_kMaximumCorner) axis = 3;
        hkAabb box;
        box.m_kMinimumCorner.m_vComponents = box.m_kMaximumCorner.m_vComponents = _mm_set1_ps(i * 2.0f);
        std::memcpy(&jobs[i].in, &box, sizeof(box));
        jobs[i].in.m_20 = 4;
        jobs[i].in.m_24 = reinterpret_cast<int>(output[i]);
        jobs[i].in.m_28 = -1;
        jobs[i].guard = 93;
    }
    Frame frame{};
    frame.m_20 = reinterpret_cast<int>(&full);
    frame.m_24 = reinterpret_cast<int>(&compact);
    frame.m_2C = &jobs[0].in;
    frame.m_30 = 2;
    aabbPasses(&frame);
    if (jobs[0].in.m_28 != 4 || jobs[1].in.m_28 != 2 ||
        output[0][0] != 50 || output[0][1] != 51) return 20;
    for (int i = 0; i < 2; ++i) {
        int n = jobs[i].in.m_28;
        if (output[i][n - 2] != reinterpret_cast<int>(leaf) ||
            output[i][n - 1] != reinterpret_cast<int>(leaf + 1) ||
            output[i][n] || jobs[i].guard != 93) return 21;
    }
    // D1C848 checks the limit after writing. Provide a spare output slot.
    frame.m_30 = 1;
    jobs[0].in.m_20 = 2;
    std::memset(output, 0, sizeof(output));
    aabbPasses(&frame);
    if (jobs[0].in.m_28 != 2 || output[0][2] != reinterpret_cast<int>(leaf) ||
        output[0][3] != 0) return 22;
    return 0;
}

int main() {
    if (int rc = hits()) return rc;
    static_assert(sizeof(TreeNode) == 48 && sizeof(Block32) == 32);
    TreeNode nodes[3];
    AabbTree tree{};
    tree.m_kNodeCollection.nodes.m_iWordAt00 = reinterpret_cast<char*>(nodes);
    S00d9a4c0_Cls bounds{tree.m_kNodeCollection.nodes};
    for (int i = 0; i != 3; ++i) {
        if (tree.m_kNodeCollection.ComputeValue_00d9a4c0(i) != nodes + i ||
            bounds.ComputeValue_00d9a4c0(i) != reinterpret_cast<Block32*>(nodes + i)) return 1;
    }
    AabbQ& box = nodes[2].m_kBounds;
    box.m_kMinimumCorner.m_vComponents = _mm_setr_ps(-2, -3, -4, 0);
    box.m_kMaximumCorner.m_vComponents = _mm_setr_ps(2, 3, 4, 0);
    hkVector4 point;
    point.m_vComponents = _mm_setr_ps(0, 3, -4, 100);
    if (distanceToBox(box, point) != 0) return 2;
    point.m_vComponents = _mm_setr_ps(-5, 7, 4, 100);
    if (distanceToBox(box, point) != 25) return 3;
    point.m_vComponents = _mm_setr_ps(2, 3, 6, -100);
    if (distanceToBox(box, point) != 4) return 4;
    return traversal();
}
