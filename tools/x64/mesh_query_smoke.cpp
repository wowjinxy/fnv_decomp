#include <xmmintrin.h>
#include <cmath>
#include <cstdlib>
#include <intrin.h>
#include <new>
#include "fnv_win32_mesh_query.h"
#include "fnv_win32_mesh_edge.h"

FnvHavok::MeshEdgeStorage FnvHavok::meshEdgeStorage{};
__m128 DAT_01267e30{};
const void* DAT_010eadc8 = nullptr;
#include "mesh_query.inl"

static FUN_00e13660_cls mesh{};
static MeshVertex vertices[3];
static MeshTriangle triangle;
static int calls;

// Isolated test input only: the tree traversal and error logger are not linked.
void __cdecl hkVector4_ProcessEntries_00d1dbb0(void* tree, const MeshPoint* p, ClosestQuery* q) {
    if (tree != mesh.tree || (reinterpret_cast<unsigned>(p) & 15) ||
        std::memcmp(p, &q->m_kPoint, 16) || q->m_tri || q->m_fHitFraction != 3.40282e+38f)
        std::abort();
    if (calls++ == 0) return;
    q->m_tri = &triangle;
    q->m_fHitFraction = 25;
    q->m_closest.m_vComponents = _mm_setr_ps(3, 4, 0, 0);
    q->m_bary.m_vComponents = _mm_setr_ps(0.25f, 0.25f, 0.5f, 0);
}

int main() {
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

    mesh.m_hasVertexNormals = true;
    for (int i = 0; i < 3; ++i) {
        vertices[i].m_vContactPosition.m_vComponents = _mm_setzero_ps();
        triangle.m_kVertices[i] = vertices + i;
    }
    triangle.m_kTriangleNormal.m_vComponents = _mm_setr_ps(-1, 0, 0, 0);
    __m128 point = _mm_setr_ps(3, 4, 0, 1);
    __m128 dir = point;
    bool inside = true;
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != result->m_fHitFraction ||
        inside || std::memcmp(&dir, &DAT_01267e30, 16)) return 3;
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != 25 || !inside ||
        dir.m128_f32[0] != 0.6f || dir.m128_f32[1] != 0.8f) return 4;
    triangle.m_kTriangleNormal.m_vComponents = _mm_setr_ps(1, 0, 0, 0);
    if (mesh.squaredDistanceToPoint(point, dir, &inside) != 25 || inside) return 5;
    if (mesh.squaredDistanceToPoint(point, point, nullptr) != 25 ||
        point.m128_f32[0] != 0.6f || point.m128_f32[1] != 0.8f || calls != 4) return 6;
    return 0;
}
