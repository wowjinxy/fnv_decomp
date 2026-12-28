"""Win32 box display: constructor, materialized mesh, and transformed wireframe."""
from x86_display_convex import RADIUS
from x86_doors import block, edit
from x86_shape_builder import SHAPES

BOX = 'src/havok/common/visualize/shape/hkdisplaybox.cpp'
MESH = BOX[:-4] + '_rtm_variant.cpp'
CTOR = BOX.replace('displaybox', 'displaycylinder')
HEADER = '#include "fnv_win32_display_box.h"\n'
LAYOUT = '#include "fnv_win32_box_layout.h"\n#include <cstring>\n'

BUILD = '''
#include <new>
// @fnv 0x00de1f50
FUN_00de1f50::FUN_00de1f50(const DE1F50Vector4& v) : m_vector(v) {
    geometry = nullptr;
    type = 2;
    std::memset(transform, 0, sizeof(transform));
    transform[0] = transform[5] = transform[10] = 1.f;
}
void* FnvPhysics::createBox(const void* halfExtents) {
    DE1F50Vector4 extents;
    std::memcpy(&extents, halfExtents, sizeof(extents));
    const unsigned short size = sizeof(FUN_00de1f50);
    auto* p = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    std::memcpy(p + 4, &size, sizeof(size));
    return ::new (p) FUN_00de1f50(extents);
}
'''

WIRES = '''
void DisplayBoxVector::setTransformedPos_00c7f640(const SpawnedMatrix& matrix, const DisplayBoxVector& p) {
    __m128 input;
    std::memcpy(&input, &p, sizeof(input));
    FUN_00c7f640_cls transformed;
    transformed.setTransformedPos_00c7f640(&matrix, &input);
    std::memcpy(this, &transformed.m_vResult, sizeof(*this));
}

static_assert(offsetof(hkBoxGeometry, m_kMotionTransform) == 0x10);
static_assert(offsetof(hkBoxGeometry, m_vHalfExtents) == 0x60);
static_assert(sizeof(DisplayBoxVector) == 16);
void FUN_00de1f50::lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) {
    hkBoxGeometry view;
    std::memcpy(&view.m_kMotionTransform, transform, sizeof(transform));
    std::memcpy(&view.m_vHalfExtents, &m_vector, sizeof(m_vector));
    view.GetEdgeLines(reinterpret_cast<hkVector4Array&>(out), alloc);
}
'''

SOLID = '''
static_assert(offsetof(BoxBuild2190BoxShell, m_08) == 8);
static_assert(offsetof(BoxBuild2190BoxShell, m_vHalfExtents) == 0x60);
static_assert(sizeof(BoxBuild2190Geom) == 24 && offsetof(BoxBuild2190Geom, m_tris) == 12);
static_assert(sizeof(BoxBuild2190Tri) == 16);
void FUN_00de1f50::buildGeometry() {
    BoxBuild2190BoxShell view;
    std::memcpy(&view.m_kMotionTransform, transform, sizeof(transform));
    std::memcpy(&view.m_vHalfExtents, &m_vector, sizeof(m_vector));
    view.hkDisplayBox_buildGeometry();
    geometry = reinterpret_cast<hkGeometry*>(view.m_08);
}
'''


def display_box(text, path):
    if path == CTOR:
        if text.count('// @fnv ') != 2 or not text.rstrip().endswith('m_vector = v;\n}'):
            raise ValueError('Recheck DE1F50 constructor ownership')
        return LAYOUT + text[:text.index('struct DE1F50Vector4\n')] + BUILD
    if path == BOX:
        text = edit(text, 'const hkTransform& t, const DisplayBoxVector&', 'const SpawnedMatrix& t, const DisplayBoxVector&')
        text = edit(text, 'hkTransform m_kMotionTransform;\n    int unk50;', 'SpawnedMatrix m_kMotionTransform;\n    int unk50;')
        return LAYOUT + '#include "fnv_win32_mesh_transform.h"\n' + text + WIRES
    if path == MESH:
        text = block(text, 'typedef hkArray<hkVector4> hkVector4Array;', 'extern "C" __m128 _mm_setr_ps', '')
        text = block(text, 'struct BoxBuild2190AllocCtx\n', 'struct BoxBuild2190Tri\n', '')
        text = edit(text, 'hkTransform m_kMotionTransform;', 'SpawnedMatrix m_kMotionTransform;')
        text = edit(text, '        m_08->m_verts.m_data[i].setTransformedPos_00c7f640(m_kMotionTransform, m_08->m_verts.m_data[i]);', '''    {
        auto& v = m_08->m_verts.m_data[i].m_vComponents;
        FUN_00c7f640_cls result;
        result.setTransformedPos_00c7f640(&m_kMotionTransform, &v);
        v = result.m_vResult;
    }''')
        text = edit(text, '    BoxBuild2190Router* router = hkMemoryRouter_getInstance();\n', '')
        text = edit(text, 'router->m_10->alloc(', 'hkMemoryRouter::getInstance().heap().blockAlloc(')
        text = edit(text, 'hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()', 20)
        return LAYOUT + '#include "fnv_win32_mesh_transform.h"\n' + text + SOLID
    if path == SHAPES:
        text = block(text, 'struct FUN_00de1f50 : Display\n', 'struct FUN_00de4f20 : Display\n', '')
        return HEADER + edit(text, 'FUN_00de1f50* g = new FUN_00de1f50(s->getHalfExtents());',
                             'auto* g = static_cast<Display*>(FnvPhysics::createBox(&s->getHalfExtents()));')
    if path == RADIUS:
        text = edit(text, '    __declspec(noalias) OutputShape* FUN_00de1f50(const __m128*);\n', '')
        return HEADER + edit(text, '''        hkMemoryRouter& holder = hkMemoryRouter::getInstance();
        OutputShape* result = static_cast<OutputShape*>(holder.heap().blockAlloc(0x70));
        result->memorySize = 0x70;
        result = result->FUN_00de1f50(&dimensions);''',
                             '        auto* result = static_cast<OutputShape*>(FnvPhysics::createBox(&dimensions));')
    return text
