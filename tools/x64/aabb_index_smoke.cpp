#include <cstring>
#include <xmmintrin.h>
#include "hkVector4.h"
#include "fnv_win32_aabb_index.h"
using LocalM128 = __m128;
#include "aabb_index.inl"

int main() {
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
    return 0;
}
