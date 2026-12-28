"""Win32 010D0F84: D58510 is the cylinder, not the adjacent capsule or box."""
from x86_display_box import BOX, CTOR
from x86_display_convex import RADIUS
from x86_doors import edit, block
from x86_shape_builder import SHAPES

MESH = CTOR[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
HEADER = '#include "fnv_win32_display_cylinder.h"\n'

CYLINDER = '''
#include <new>
void __stdcall nullsub_78(int, int);
struct FUN_00d58510 final : FUN_00da2560 {
    Vector4D22DC0 m_kA, m_kB;
    float m_fBoundRadius;
    int m_iA, m_iB;
    FUN_00d58510(const Vector4D22DC0&, const Vector4D22DC0&, float, int, int) throw();
    void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) override {
        nullsub_78(reinterpret_cast<int>(&out), reinterpret_cast<int>(&alloc));
    }
    void buildGeometry() override { FnvPhysics::buildCylinder(this); }
};
static_assert(sizeof(FUN_00d58510) == 0x90);
static_assert(offsetof(FUN_00d58510, m_kA) == 0x60 && offsetof(FUN_00d58510, m_kB) == 0x70);
static_assert(offsetof(FUN_00d58510, m_fBoundRadius) == 0x80);
static_assert(offsetof(FUN_00d58510, m_iA) == 0x84 && offsetof(FUN_00d58510, m_iB) == 0x88);

void* FnvPhysics::createCylinder(const void* top, const void* bottom, float radius, int sides, int heights) {
    Vector4D22DC0 a, b;
    std::memcpy(&a, top, sizeof(a));
    std::memcpy(&b, bottom, sizeof(b));
    const unsigned short size = sizeof(FUN_00d58510);
    auto* p = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    std::memcpy(p + 4, &size, sizeof(size));
    return ::new (p) FUN_00d58510(a, b, radius, sides, heights);
}

'''

WRAP = '''
static_assert(offsetof(CylinderMeshBuilder, m_08) == 8);
static_assert(offsetof(CylinderMeshBuilder, m_60) == 0x60 && offsetof(CylinderMeshBuilder, m_70) == 0x70);
static_assert(offsetof(CylinderMeshBuilder, m_80) == 0x80);
static_assert(offsetof(CylinderMeshBuilder, m_84) == 0x84 && offsetof(CylinderMeshBuilder, m_88) == 0x88);
static_assert(sizeof(Geometry) == 24 && offsetof(Geometry, triangles) == 12);
static_assert(sizeof(Face) == 16 && sizeof(MathVector) == 16);
void FnvPhysics::buildCylinder(void* cylinder) {
    hkDisplayCylinder_buildGeometry(static_cast<CylinderMeshBuilder*>(cylinder));
}
'''


def display_cylinder(text, path):
    if path == BOX:
        text = block(text, 'struct ReferencedD22DC0\n', '// @fnv 0x00d58510', CYLINDER)
        return HEADER + edit(text, '    : ShapeD22DC0(9), m_iA(iA), m_iB(iB)\n{', '''    : m_iA(iA), m_iB(iB)
{
    geometry = nullptr;
    type = 9;
    std::memset(transform, 0, sizeof(transform));
    transform[0] = transform[5] = transform[10] = 1.f;''')
    if path == MESH:
        text = block(text, 'struct DE1F50Vector4\n', 'extern "C" void _ReadWriteBarrier();', '')
        text = block(text, 'extern float DAT_010c7180', 'struct Quaternion;', '''
#include "hkMemoryRouter.h"
#include "hkMemoryAllocator.h"
#include "hkArray.h"
#include <stddef.h>
''')
        for offset, operand in [('7180', '1,0,0,0'), ('7190', '0,1,0,0'), ('71a0', '0,0,1,0')]:
            text = edit(text, '*(const __m128*)DAT_010c' + offset, '_mm_setr_ps(' + operand + ')')
        text = edit(text, '*(const __m128*)DAT_010c71e0', '_mm_set1_ps(-0.5f)', 2)
        text = edit(text, '        Mgr* mgr = hkMemoryRouter_getInstance();\n', '', 2)
        text = edit(text, 'void* allocator = mgr->m_10;', 'auto& allocator = hkMemoryRouter::getInstance().heap();')
        text = edit(text, 'hkArrayUtil__reserve(allocator,', 'hkArrayUtil::_reserve(allocator,')
        text = edit(text, 'mgr->m_10->v04(24)', 'hkMemoryRouter::getInstance().heap().blockAlloc(24)')
        return HEADER + text + WRAP
    if path == SHAPES:
        text = block(text, 'struct FUN_00d58510 : Display\n', 'struct FUN_00de4f20 : Display\n', '')
        return HEADER + edit(text, 'FUN_00d58510* g = new FUN_00d58510(a, b, s->FUN_00d571a0(), 9, 1);',
                             'auto* g = static_cast<Display*>(FnvPhysics::createCylinder(&a, &b, s->FUN_00d571a0(), 9, 1));')
    if path == RADIUS:
        text = edit(text, '    __declspec(noalias) OutputShape* FUN_00d58510(const __m128*, const __m128*, float, int, int);\n', '')
        return HEADER + edit(text, '''        hkMemoryRouter& holder = hkMemoryRouter::getInstance();
        OutputShape* result = static_cast<OutputShape*>(holder.heap().blockAlloc(0x90));
        result->memorySize = 0x90;
        result = result->FUN_00d58510(&end.value, &start.value, radius + additional, 9, 1);''',
                             '        auto* result = static_cast<OutputShape*>(FnvPhysics::createCylinder(&end.value, &start.value, radius + additional, 9, 1));')
    return text
