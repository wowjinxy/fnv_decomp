"""Win32: E13210 -> D1DBB0 -> E221E0 -> DE9F10 -> DE9E10."""

ROOT = 'src/havok/common/internal/geometryprocessing/'
MESH = ROOT + 'mesh/hkgpmesh.cpp'
LINE = ROOT + 'hkgeometryprocessing_gs_nogs_variant_rtm_variant.cpp'
TRIANGLE = ROOT + 'hkgeometryprocessing.cpp'
HEADER = '#include "fnv_win32_triangle.h"'
EDGE = 'hkGeometryProcessing_squaredDistanceFromPointToLine'
FACE = 'hkGeometryProcessing_squaredDistanceFromPointToTriangle'


def port_triangle(source, path):
    def edit(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review {path} distance binding: {old}')
        source = source.replace(old, new)

    def span(start, stop, new):
        i = source.index(start)
        edit(source[i:source.index(stop, i)], new)

    if path == LINE:
        span('extern __declspec(align(16)) float DAT_010c7160[4];', '// @fnv 0x00de9e10', HEADER + '\n')
        edit('float* arg1, float* arg2, float* arg3, float* result, float* optionalResult',
             'const __m128& arg1, const __m128& arg2, const __m128& arg3, __m128& result, float* optionalResult')
        for n in range(1, 4):
            edit(f'_mm_load_ps(arg{n})', f'arg{n}')
        edit('_mm_load_ps(DAT_010c7160)', '_mm_setzero_ps()')
        edit('_mm_load_ss(&DAT_01012054)', '_mm_set_ss(-1.0f)')
        edit('_mm_store_ps(result, _mm_mul_ps(_mm_shuffle_ps(neg, neg, 0), v));',
             'result = _mm_mul_ps(_mm_shuffle_ps(neg, neg, 0), v);')
    elif path == TRIANGLE:
        # These are read-only compiler constants, not the runtime zero at 01267E30.
        edit('extern const hkVector4 DAT_010c7160;', HEADER)
        edit('geometryQuad(DAT_010c7160)', 'geometry_sse::_mm_set_ss(0.0f)', 3)
        edit('extern const float DAT_01012054, DAT_01012068, DAT_0106c2e0;',
             'static constexpr float geometryThird = 0.3333333432674408f;')
        edit('extern const float DAT_0106c2e0;', '')
        edit('DAT_0106c2e0', 'geometryThird', 4)
        edit('ScalarValue(DAT_01012068)', 'ScalarValue(1.0f)')
        edit('normalOut.scale(DAT_01012054);', 'normalOut.scale(-1.0f);')
        span('float __cdecl ' + EDGE + '(', '// Computes the squared distance from a point to a triangle', '')
        span('float __cdecl ' + FACE + '(', '    GeomVector plane =', 'float __cdecl ' + FACE + '''(
    const __m128& point, const __m128& a, const __m128& b, const __m128& c,
    __m128& normal, __m128* weights)
{
    static_assert(sizeof(GeomVector) == 16 && alignof(GeomVector) == 16);
    const GeomVector p(asGeometryQuad(point)), p0(asGeometryQuad(a));
    const GeomVector p1(asGeometryQuad(b)), p2(asGeometryQuad(c));
    GeomVector normalOut, bary;
    GeomVector* baryOut = weights ? &bary : nullptr;
''')
        for i, ends in enumerate(('a, b', 'b, c', 'c, a')):
            edit(f'{EDGE}(p, p{i}, p{(i+1)%3}, normals[{i}],',
                 f'{EDGE}(point, {ends}, edgeNormals[{i}],')
        edit('GeomVector normals[3];', '__m128 edgeNormals[3];')
        edit('normalOut = normals[edge];', 'normal = edgeNormals[edge];')
        edit('        return distances[edge];',
             '        if (weights) *weights = asSharedQuad(bary.data);\n        return distances[edge];')
        edit('        return distance * distance;', '''        normal = asSharedQuad(normalOut.data);
        if (weights) *weights = asSharedQuad(bary.data);
        return distance * distance;''')
    elif path == MESH:
        span('struct FUN_00e221e0_Vertex {', 'struct PoolItemAB {', '')
        span('namespace fnv_00e22db0 {', '}  // namespace fnv_00e22db0', '')
        edit('}  // namespace fnv_00e22db0', '')
        span('extern const void* DAT_010eadc8;', 'extern "C" __m128 _mm_load_ss(', COLLECTOR)
        edit('hkVector4_ProcessEntries_00d1dbb0(tree, x, &q);',
             'hkVector4_ProcessEntries_00d1dbb0(reinterpret_cast<AabbTree*>(tree), q.m_kPoint, &q);')
    return source


COLLECTOR = '''#include "fnv_win32_closest.h"
#include "fnv_win32_triangle.h"

struct ClosestQuery final : ClosestCollector {
    hkVector4 m_kPoint;
    float m_fHitFraction;
    hkVec4 m_closest;
    hkVec4 m_bary;
    MeshTriangle* m_tri;

    explicit ClosestQuery(const MeshPoint& p) : m_fHitFraction(3.40282e+38f), m_tri(nullptr) {
        static_assert(sizeof(p) == sizeof(m_kPoint));
        std::memcpy(&m_kPoint.m_vComponents, &p, sizeof(p));
        m_closest.m_vComponents = DAT_01267e30;
    }
    // @fnv 0x00e22db0
    ~ClosestQuery() override = default;
    static void operator delete(void* p, size_t bytes) {
        hkMemoryRouter::getInstancePtr()->heap().blockFree(p, static_cast<int>(bytes));
    }
    float processLeaf(const TreeNode* leaf) override;
};
static_assert(sizeof(ClosestQuery) == 0x60 && alignof(ClosestQuery) == 16);
static_assert(offsetof(ClosestQuery, m_kPoint) == 0x10 && offsetof(ClosestQuery, m_fHitFraction) == 0x20);
static_assert(offsetof(ClosestQuery, m_closest) == 0x30 && offsetof(ClosestQuery, m_bary) == 0x40);
static_assert(offsetof(ClosestQuery, m_tri) == 0x50 && offsetof(MeshTriangle, m_kVertices) == 8);
static_assert(offsetof(MeshVertex, m_vContactPosition) == 0x10);

// @fnv 0x00e221e0
float ClosestQuery::processLeaf(const TreeNode* leaf) {
    // A leaf stores a borrowed triangle in place of the first child index.
    MeshTriangle* tri;
    static_assert(sizeof(tri) == sizeof(leaf->m_children[0]));
    std::memcpy(&tri, leaf->m_children, sizeof(tri));
    __m128 direction, weights;
    float dist = hkGeometryProcessing_squaredDistanceFromPointToTriangle(
        m_kPoint.m_vComponents, tri->position(0).m_vComponents, tri->position(1).m_vComponents,
        tri->position(2).m_vComponents, direction, &weights);
    if (dist < m_fHitFraction) {
        m_fHitFraction = dist;
        m_closest.m_vComponents = direction;
        m_bary.m_vComponents = weights;
        m_tri = tri;
    }
    return m_fHitFraction;
}

'''
