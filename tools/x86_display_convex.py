"""Win32 display convexes: DA2560 storage, DE1D20 construction, DE1D70 lines."""
from x86_curve_owners import definition
from x86_doors import block, edit
from x86_shape_builder import SHAPES, VARIANT

BASE = 'src/havok/common/visualize/shape/hkdisplaygeometry.cpp'
CONVEX = BASE.replace('geometry', 'convex')
RAW = SHAPES.split('_gs_')[0] + '.cpp'
CONTACT = RAW.replace('hkpshapedisplaybuilder.cpp', 'collide/hkpcontactpointviewer.cpp')
RADIUS = SHAPES.replace('hkpshapedisplaybuilder', 'collide/hkpconvexradiusbuilder')
DELETE = 'src/staging/blk_00d40000_o2.cpp'
HEADER = '#include "fnv_win32_display_convex.h"\n'

RELEASE = '''
#include "fnv_win32_display_base.h"
#include <cstring>
// @fnv 0x00da2560
FUN_00da2560::~FUN_00da2560() throw() {
    if (geometry) {
        auto* owned = geometry;
        owned->~hkGeometry();
        hkMemoryRouter::getInstance().heap().blockFree(owned, 24);
        geometry = nullptr;
    }
}

void FnvPhysics::releaseDisplayGeometry(void* object) {
    static_cast<FUN_00da2560*>(object)->FUN_00da2560::~FUN_00da2560();
}

void FnvPhysics::freeDisplay(void* object) {
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(object) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(object, bytes);
}
'''


def display_convex(text, path):
    if path == BASE:
        if text.count('// @fnv ') != 1 or '// @fnv 0x00da2560' not in text:
            raise ValueError('Check display geometry ownership')
        return text[:text.index('struct S_00da2560_Alloc')] + RELEASE
    if path == DELETE:
        text = edit(text, 'extern "C" void __cdecl FUN_00da2560();', '')
        return HEADER + block(text, '    FUN_00da2560();', '    return (int)this;', '''
    FnvPhysics::releaseDisplayGeometry(this);
    if (flag & 1)
        FnvPhysics::freeDisplay(this);
''')
    if path == CONVEX:
        text = block(text, '// local form of hkMatrix3:', 'template <typename T> __forceinline void hkConstructWithCopy',
                     '#include "fnv_win32_convex.inl"\n')
        text = edit(text, 'ResizeAudioStream(&alloc, this, sizeof(T));',
                    'hkArrayUtil::_reserveMore(alloc, this, sizeof(T));')
        return text + '''
void FUN_00de1d20::lines(hkArray<hkVector4>& out, hkMemoryAllocator& alloc) {
    fnv_00de1d70::EdgeBuilder view{0, 0, geometry};
    view.hkDisplayConvex_getWireframeGeometry(out, alloc);
}
'''
    if path == CONTACT:
        text = block(text, 'struct HkArrayRaw\n', 'struct FUN_00de4340_cls\n', '''
struct HkAllocHolder;
HkAllocHolder* __cdecl hkMemoryRouter_getInstance() throw();
''')
        sig = 'HkDisplayConvexObj* FUN_00de4340_cls::GetOrCreateConvex('
        return HEADER + edit(text, definition(text, sig), sig + '''HkArrayRaw* a1)
{
    static_assert(offsetof(FUN_00de4340_cls, m_pConvex) == 0x0c);
    return FnvPhysics::cacheConvex(m_pConvex, a1);
}
''')
    if path == RAW:
        text = block(text, 'struct HkArrayRaw\n', '// If m_pConvex is null', '')
        sig = 'HkDisplayConvexObj* FUN_00ddfc30_cls::hkpShapeDisplayBuilder_getCurrentRawGeometry('
        return HEADER + edit(text, definition(text, sig), sig + '''HkArrayRaw* displayGeometries)
{
    static_assert(offsetof(FUN_00ddfc30_cls, m_pConvex) == 0x10);
    return FnvPhysics::cacheConvex(m_pConvex, displayGeometries);
}
''')
    if path == SHAPES:
        text = block(text, 'struct FUN_00de1d20 : Display\n', 'struct BaseShape;', '')
        return HEADER + edit(text, 'FUN_00de1d20* g = new FUN_00de1d20(mesh);',
                             'auto* g = static_cast<Display*>(FnvPhysics::createConvex(mesh));', 2) + '''
static_assert(sizeof(Mesh) == 24 && offsetof(Mesh, m_uiTriangleCount) == 12);
static_assert(sizeof(Display) == 0x60 && offsetof(Display, geometry) == 8);
static_assert(offsetof(Display, transform) == 0x10 && offsetof(Display, displayType) == 0x50);
Display* Node::hkpShapeDisplayBuilder_getCurrentRawGeometry(Array<Display*>& a) {
    auto* owner = reinterpret_cast<FUN_00ddfc30_cls*>(this);
    return reinterpret_cast<Display*>(owner->hkpShapeDisplayBuilder_getCurrentRawGeometry(
        reinterpret_cast<HkArrayRaw*>(&a)));
}
'''
    if path == RADIUS:
        text = block(text, 'struct ConvexOutput\n', '// src: HAVOK_LIB 0x00de3360', '')
        return HEADER + block(text, '    ConvexOutput* allocation =', '    PlaneArray_release(transformed);', '''
    static_assert(sizeof(Geometry) == 24 && offsetof(Geometry, triangles) == 12);
    static_assert(offsetof(OutputShape, transform) == 0x10);
    auto* result = static_cast<OutputShape*>(FnvPhysics::createConvex(geometry));
''')
    if path == VARIANT:
        text = edit(text, '    S65_NewObj* FUN_00de1d20(void* v);\n', '')
        return HEADER + block(text, '            S65_NewObj* mem =', '            obj->c0.q =', '''
            static_assert(offsetof(S65_NewObj, c0) == 0x10 && offsetof(S65_Elem, f08) == 8);
            static_assert(offsetof(S65_Elem, f50) == 0x50);
            auto* obj = static_cast<S65_NewObj*>(FnvPhysics::createConvex(a ? a : alt));
''')
    return text
