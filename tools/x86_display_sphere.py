"""Map the Win32 sphere constructor and its two separate display methods."""
from x86_doors import block, edit
from x86_shape_builder import SHAPES

SPHERE = 'src/havok/common/visualize/shape/hkdisplaysphere.cpp'
RECURSE = SPHERE[:-4] + '_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
MESH = SPHERE[:-4] + '_rtm_variant.cpp'
HEADER = '#include "fnv_win32_display_sphere.h"\n'
HEAP = '''
#include "hkMemoryRouter.h"
#include "hkArray.h"
'''

CLASS = '''
#include <cstring>
#include <new>
#include "fnv_win32_display_base.h"
void __stdcall nullsub_91(int, int);

// 010EA630 shares the display destructor, but slot 3 returns immediately
// (E0AF40, ret 8). Slot 4 actually builds the icosphere.
struct FUN_00e0af50 final : FUN_00da2560 {
    hkVector4 m_vec;
    int m_kPointA, m_kPointB;
    FUN_00e0af50(const hkVector4&, int, int);
    void lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) override {
        nullsub_91(reinterpret_cast<int>(&out), reinterpret_cast<int>(&alloc));
    }
    void buildGeometry() override { FnvPhysics::buildSphere(this); }
};
static_assert(sizeof(FUN_00e0af50) == 0x80 && offsetof(FUN_00e0af50, m_vec) == 0x60);
static_assert(offsetof(FUN_00e0af50, m_kPointA) == 0x70 && offsetof(FUN_00e0af50, m_kPointB) == 0x74);
void* FnvPhysics::createSphere(const void* centerAndRadius, int sides, int rings) {
    hkVector4 input;
    std::memcpy(&input, centerAndRadius, sizeof(input));
    const unsigned short size = sizeof(FUN_00e0af50);
    char* p = static_cast<char*>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    std::memcpy(p+4, &size, 2);
    return ::new (p) FUN_00e0af50(input, sides, rings);
}
'''


def display_sphere(text, path):
    if path == SPHERE:
        text = block(text, 'struct FUN_008cd6a0_Class\n', '// @fnv 0x00e0af50', HEADER + CLASS)
        return block(text, '    FUN_008cd6a0_Class& t =', '\n}', '''    geometry = nullptr;
    type = 1;
    FnvHavok::writeRotation(transform, &FnvHavok::identity);
    std::memcpy(transform + 12, &aVec, sizeof(aVec));''')
    if path == RECURSE:
        text = block(text, 'struct __declspec(align(16)) hkVec4f', 'struct SubdivVecArray',
                     HEADER + HEAP + 'extern "C" void _ReadBarrier();\n')
        text = block(text, '    AllocatorHolder* holder =', '    int need =',
                     '    auto& alloc = hkMemoryRouter::getInstance().heap();\n')
        text = edit(text, 'hkArrayUtil__reserve(alloc, array, need, 16);',
                    'hkArrayUtil::_reserve(alloc, array, need, 16);')
        return text + '''
static_assert(sizeof(SubdivMesh) == 24 && offsetof(SubdivMesh, m_tris) == 12);
static_assert(sizeof(SubdivTri) == 16 && sizeof(hkVector4) == 16);
'''
    if path == MESH:
        text = block(text, 'struct __declspec(align(16)) hkVec4f', 'struct SphereBuildVertex', HEADER + HEAP + '''
extern "C" void _ReadWriteBarrier();
// PC E0B360 multiplies the radius by these two doubles before rounding.
static constexpr double DAT_010ea650 = 0.52573108673095703125;
static constexpr double DAT_010ea648 = 0.850650787353515625;
''')
        text = block(text, 'extern "C" void __cdecl hkArrayUtil__reserve(', 'struct SphereMeshBuilder', '')
        text = block(text, '    SphereBuildMemory* holder =', '    SphereBuildGeometry* geo;',
                     '    auto* raw = static_cast<SphereBuildGeometry*>(hkMemoryRouter::getInstance().heap().blockAlloc(24));\n')
        for name, var in [('vertex', 'va'), ('face', 'fa')]:
            text = edit(text, f'    SphereBuildMemory* {name}Holder = hkMemoryRouter_getInstance();\n'
                              f'    SphereBuildAllocator* {var} = {name}Holder->m_10;',
                        f'    auto& {var} = hkMemoryRouter::getInstance().heap();')
        text = edit(text, 'hkArrayUtil__reserve(', 'hkArrayUtil::_reserve(', 2)
        text = edit(text, '_subdivideRecursive(m_08,', '_subdivideRecursive(reinterpret_cast<SubdivMesh*>(m_08),')
        return text + '''
static_assert(sizeof(SphereBuildGeometry) == 24 && offsetof(SphereBuildGeometry, faces) == 12);
static_assert(sizeof(SphereBuildVertex) == 16 && sizeof(SphereBuildFace) == 16);
static_assert(offsetof(SphereMeshBuilder, m_08) == 8 && offsetof(SphereMeshBuilder, m_6c) == 0x6c);
void FnvPhysics::buildSphere(void* sphere) {
    static_cast<SphereMeshBuilder*>(sphere)->hkDisplaySphere_buildGeometry();
}
'''
    if path == SHAPES:
        text = block(text, 'struct FUN_00e0af50 : Display\n', 'struct FUN_00d22dc0 : Display\n',
                     'static_assert(sizeof(SphereRec) == 16);\n')
        return HEADER + edit(text, 'FUN_00e0af50* g = new FUN_00e0af50(sphere, m_kEnvironment.m_iSecondValue, m_kEnvironment.m_iFirstValue);',
                             'auto* g = static_cast<Display*>(FnvPhysics::createSphere(&sphere, m_kEnvironment.m_iSecondValue, m_kEnvironment.m_iFirstValue));', 2)
    return text
