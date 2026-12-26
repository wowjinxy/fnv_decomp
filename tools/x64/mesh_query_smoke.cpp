#include <xmmintrin.h>
#include <cmath>
#include <cstdlib>
#include <intrin.h>
#include <new>
#include <limits>
#include <initializer_list>
#include "fnv_win32_clamped_acos.h"
#include "hkArray.h"
#include "hkMemoryRouter.h"
#include "hkVector4.h"
#include "fnv_native_havok_memory.h"
#include "fnv_native_allocator.h"
#include "fnv_win32_aabb_index.h"
#include "fnv_win32_mesh_query.h"
#include "fnv_win32_mesh_edge.h"

FnvHavok::MeshEdgeStorage FnvHavok::meshEdgeStorage{};
__m128 DAT_01267e30{};
using LocalM128 = __m128;
#include "mesh_query.inl"

static FUN_00e13660_cls mesh{};
static MeshVertex vertices[3];
static MeshTriangle triangle, second;
static TreeNode nodes[3];

struct Heap final : bhkMemoryAllocator {
    int releases = 0;
    void* expected = nullptr;
    void blockFree(void* p, int bytes) override {
        if (p != expected || bytes != 0x60) std::abort();
        ++releases;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

static bool near3(__m128 v, float x, float y, float z) {
    return std::fabs(v.m128_f32[0] - x) < 0.00001f &&
           std::fabs(v.m128_f32[1] - y) < 0.00001f &&
           std::fabs(v.m128_f32[2] - z) < 0.00001f;
}
static void bind(TreeNode& leaf, MeshTriangle* t) {
    leaf.m_flags = 0x80000000;
    std::memcpy(leaf.m_children, &t, sizeof(t));
}
static void query(__m128 p, MeshResult& hit) {
    alignas(16) MeshPoint point;
    std::memcpy(&point, &p, sizeof(point));
    mesh.locate(&point, &hit);
}

int main() {
    const float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();
    for (float x : {-inf, -1.01f, -1.f, -.99999f, -.5f, -0.f, 0.f, .5f, .99999f, 1.f, 1.01f, inf}) {
        const float expected = x >= 1 ? 0.f : x <= -1 ? 3.1415927410125732f :
                               static_cast<float>(std::acos(static_cast<double>(x)));
        if (ClampedAcos(x) != expected) return 21;
    }
    if (!std::isnan(ClampedAcos(nan))) return 22;
    alignas(16) unsigned char storage[sizeof(MeshResult)];
    std::memset(storage, 0x71, sizeof(storage));
    const auto* result = new (storage) MeshResult;
    unsigned bits;
    std::memcpy(&bits, &result->m_fHitFraction, 4);
    if (bits != 0x7f7fffee || result->m_kHitFlags.data || result->m_bHasHit.m_type ||
        result->m_bHasHit.m_loc.m_tri || result->m_bHasHit.m_loc.m_uiEdgeIndex)
        return 1;
    for (int i = 0; i < 64; ++i)
        if (storage[i] != (i < 48 ? 0 : 0x71)) return 2;

    if (!FnvMemory::Initialize()) return 20;
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    mesh.m_hasVertexNormals = true;
    static_assert(sizeof(AabbTree) <= sizeof(mesh.tree));
    auto* tree = new (mesh.tree) AabbTree{};
    __m128 point = _mm_setr_ps(3, 4, 0, 1);
    __m128 dir = point;
    bool inside = true;
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != result->m_fHitFraction ||
        inside || std::memcmp(&dir, &DAT_01267e30, 16)) return 3;

    for (int i = 0; i < 3; ++i) {
        vertices[i].m_vContactPosition.m_vComponents = _mm_setr_ps(i == 1 ? 4 : 0, i == 2 ? 4 : 0, 0, 0);
        vertices[i].m_vHitNormal.m_vComponents = _mm_setr_ps(1, i, 0, 0);
        triangle.m_kVertices[i] = vertices + i;
    }
    triangle.m_kTriangleNormal.m_vComponents = _mm_setr_ps(0, 0, 1, 0);
    bind(nodes[1], &triangle);
    tree->m_pTreeNode = nodes + 1;
    point = _mm_setr_ps(-3, -4, 0, 1);
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != 25 || !inside ||
        !near3(dir, -0.6f, -0.8f, 0)) return 4;
    vertices[0].m_vHitNormal.m_vComponents = _mm_setr_ps(-1, 0, 0, 0);
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != 25 || inside) return 5;
    if (mesh.squaredDistanceToPoint(point, point, nullptr) != 25 ||
        !near3(point, -0.6f, -0.8f, 0)) return 6;

    MeshResult hit;
    query(_mm_setr_ps(1, 1, -2, 5), hit);
    if (hit.m_bHasHit.m_type != 1 || !hit.m_kHitFlags ||
        std::fabs(hit.m_fHitFraction - 4.0f) > 0.00001f ||
        !near3(hit.m_dir.m_vComponents, 0, 0, -1) ||
        !near3(hit.m_bary.m_vComponents, .5f, .25f, .25f) ||
        !near3(hit.m_kPoint.m_vComponents, 1, 1, 0)) return 7;
    second = triangle;
    second.m_kTriangleNormal.m_vComponents = _mm_setr_ps(1, 0, 0, 0);
    triangle.m_ppLinks[0] = reinterpret_cast<unsigned>(&second) | 2;
    query(_mm_setr_ps(2, -1, 0, 0), hit);
    if (hit.m_bHasHit.m_type != 2 || hit.m_bHasHit.m_loc.m_uiEdgeIndex ||
        !near3(hit.m_vHitNormal.m_vComponents, 1, 0, 1) ||
        !near3(hit.m_bary.m_vComponents, .5f, .5f, 0) || hit.m_fHitFraction != 1) return 8;
    query(_mm_setr_ps(3, 3, 0, 0), hit);
    if (hit.m_bHasHit.m_type != 2 || hit.m_bHasHit.m_loc.m_uiEdgeIndex != 1 ||
        hit.m_fHitFraction != 2 || !near3(hit.m_bary.m_vComponents, 0, .5f, .5f)) return 9;
    query(_mm_setr_ps(0, 3, 0, 0), hit);
    if (hit.m_bHasHit.m_type != 2 || hit.m_bHasHit.m_loc.m_uiEdgeIndex != 2 ||
        hit.m_fHitFraction != 0 || !near3(hit.m_bary.m_vComponents, .25f, 0, .75f)) return 10;

    for (int i = 0; i < 3; ++i) {
        query(triangle.position(i).m_vComponents, hit);
        if (hit.m_bHasHit.m_type != 3 || hit.m_bHasHit.m_loc.m_uiEdgeIndex != i ||
            hit.m_fHitFraction != 0 || hit.m_bary(i) != 1) return 11;
    }

    // Equal-distance leaves: D1DBB0 visits the right child first and
    // E221E0 must keep that first hit on a tie.
    bind(nodes[2], &second);
    tree->m_pTreeNode = nodes;
    tree->m_kNodeCollection.nodes.m_iWordAt00 = reinterpret_cast<char*>(nodes);
    nodes[0].m_children[0] = 1;
    nodes[0].m_children[1] = 2;
    for (auto& node : nodes) {
        node.m_kBounds.m_kMinimumCorner.m_vComponents = _mm_setzero_ps();
        node.m_kBounds.m_kMaximumCorner.m_vComponents = _mm_setr_ps(4, 4, 0, 0);
    }
    query(_mm_setr_ps(1, 1, 2, 0), hit);
    if (hit.m_bHasHit.m_loc.m_tri != reinterpret_cast<unsigned>(&second) ||
        !near3(hit.m_vHitNormal.m_vComponents, 1, 0, 0) || heap.releases) return 12;

    const __m128 a = triangle.position(0).m_vComponents;
    const __m128 b = triangle.position(1).m_vComponents;
    const __m128 c = triangle.position(2).m_vComponents;
    point = _mm_setr_ps(1, -2, 0, 0);
    if (hkGeometryProcessing_squaredDistanceFromPointToTriangle(point, a, b, c, dir, nullptr) != 4 ||
        !near3(dir, 0, -2, 0)) return 13;
    if (hkGeometryProcessing_squaredDistanceFromPointToLine(point, a, b, dir, nullptr) != 4) return 14;
    float t = 0;
    if (!std::isnan(hkGeometryProcessing_squaredDistanceFromPointToLine(point, a, a, dir, &t)) ||
        !std::isnan(t)) return 15;

    MeshPoint packet;
    std::memcpy(&packet, &point, sizeof(packet));
    heap.expected = heap.blockAlloc(sizeof(ClosestQuery));
    ClosestCollector* policy = new (heap.expected) ClosestQuery(packet);
    if (policy->processLeaf(nodes + 1) != 4) return 16;
    delete policy;
    if (heap.releases != 1 || triangle.m_kVertices[1] != vertices + 1) return 17;
    hkMemoryRouter::replaceInstance(nullptr);
    return 0;
}
