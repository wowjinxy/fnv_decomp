"""Wire all three Win32 D22DC0 paths to the type-8 display and its real mesh."""
from x86_doors import block, edit
from x86_tree_entries import DISPLAY
from x86_shape_builder import SHAPES
from x86_hk_mesh_growth import CAPSULE as MESH

CTOR = 'src/staging/blk_00d20000_o2.cpp'
SLOTS = 'src/havok/common/visualize/shape/hkdisplaycapsule.cpp'
STREAM = 'src/havok/common/visualize/serialize/hkdisplayserializeistream_ehsc_noehsc_variant.cpp'
HEADER = '#include "fnv_win32_display_capsule.h"\n'
LAYOUT = '#include "fnv_win32_capsule_layout.h"\n'
FACTORY = '''
#include <cstring>
void* FUN_00d22dc0::operator new(size_t n)
{
    void* p = hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n));
    *reinterpret_cast<unsigned short*>(static_cast<char*>(p) + 4) = static_cast<unsigned short>(n);
    return p;
}
void* FnvPhysics::createCapsule(const void* top, const void* bottom, float radius, int sides, int heights) {
    hkVector4 a,b;
    std::memcpy(&a, top, sizeof(a));
    std::memcpy(&b, bottom, sizeof(b));
    return new FUN_00d22dc0(a, b, radius, sides, heights);
}
void* FnvPhysics::capsuleMesh(void* capsule) {
    auto* display = static_cast<FUN_00da2560*>(capsule);
    display->buildGeometry();
    return display->geometry;
}
'''

DISPATCH = '''
class hkTransform;
void __cdecl hkGeometryUtils_createCapsuleGeometry(const hkVector4&, const hkVector4&, float, int, int,
                                                   const hkTransform&, hkGeometry*&) throw();
// @fnv 0x00d22d70
void hkDisplayCapsule::buildGeometry() {
    // PC pushes +84 before +88: the mesh takes height first, unlike the constructor.
    hkGeometryUtils_createCapsuleGeometry(m_kA, m_kB, m_fBoundRadius, m_iB, m_iA,
                                         *reinterpret_cast<const hkTransform*>(transform), geometry);
}

'''


def display_capsule(text, path):
    if path == CTOR:
        text = block(text, 'struct ShapeD22DC0 : public hkReferencedObject {',
                     '// Constructs a shape of type 8', LAYOUT + FACTORY)
        return edit(text, '    : ShapeD22DC0(8), m_iA(iA), m_iB(iB)\n{', '''{
    geometry = nullptr;
    type = 8;
    std::memset(transform, 0, sizeof(transform));
    transform[0] = transform[5] = transform[10] = 1.f;
    m_iA = iA;
    m_iB = iB;''')
    if path == SLOTS:
        return block(text, '#include "../../../../../include/hkDisplayCapsule.h"',
                     '// @fnv 0x00d22db0', LAYOUT + DISPATCH)
    if path == MESH:
        text = edit(text, 'extern const __m128 DAT_010c71a0;\n', '')
        return edit(text, 'zAxis.m_vComponents = DAT_010c71a0;', 'zAxis.m_vComponents = _mm_setr_ps(0,0,1,0);')
    if path == SHAPES:
        text = block(text, 'struct FUN_00d22dc0 : Display\n', 'struct FUN_00de4f20 : Display\n', '')
        return HEADER + edit(text, 'FUN_00d22dc0* g = new FUN_00d22dc0(s->getVertex(1), s->getVertex(0), s->getRadius(), 6, 1);',
                             'auto* g = static_cast<Display*>(FnvPhysics::createCapsule(&s->getVertex(1), &s->getVertex(0), s->getRadius(), 6, 1));')
    if path == DISPLAY:
        text = block(text, 'struct FUN_00d22dc0\n', 'struct Obj\n', '')
        text = block(text, 'static_assert(sizeof(FUN_00d22dc0) == 0x90);', 'extern __declspec(thread) AudioTlsState tls;', '')
        return HEADER + block(text, '    FUN_00d22dc0* sub =', '    if (inner)\n        Call(apNode, inner, arDefColor, "bhkCapsuleShape");', '''
    const __m128 a = _mm_setr_ps(out.unk10.x, out.unk10.y, out.unk10.z, out.unk1c);
    const __m128 b = _mm_setr_ps(out.unk20.x, out.unk20.y, out.unk20.z, out.unk2c);
    auto* sub = FnvPhysics::createCapsule(&a, &b, out.unk04, 6, 1);
    void* inner = FnvPhysics::capsuleMesh(sub);
''')
    if path == STREAM:
        # DE1D20, E0AF50, D22DC0, D58510, DE1F50 all join DDAE2C: publish, copy +10h.
        text = edit(text, '#include "../../../../../include/hkDisplayCapsule.h"', HEADER + '''
#include "fnv_win32_display_sphere.h"
#include "fnv_win32_display_convex.h"
#include "fnv_win32_display_cylinder.h"
#include "fnv_win32_display_box.h"
#include <cstring>''')
        text = block(text, '// Shared hkDisplaySphere.h', '// Shared hkDisplayAABB.h', '')
        text = block(text, '// Shared hkDisplayCylinder.h', '__forceinline hkInt8 hkDisplaySerializeIStream::readInt8()', '')
        for name, args in (('Sphere', 'sphere, xRes, yRes'), ('Convex', 'geom'),
                           ('Capsule', 'top, bottom, radius, numSides, numHeightSegments'),
                           ('Cylinder', 'top, bottom, radius, numSides, numHeightSegments'),
                           ('Box', 'halfExtents')):
            params = args.replace('top, bottom', '&top, &bottom').replace('halfExtents', '&halfExtents')
            params = params.replace('sphere,', '&sphere.m_pos,')
            text = edit(text, f'''        geometry = new hkDisplay{name}({args});
        geometry->m_kMotionTransform = transform;''', f'''        geometry = static_cast<hkDisplayGeometry*>(FnvPhysics::create{name}({params}));
        static_assert(sizeof(transform) == 64);
        std::memcpy(reinterpret_cast<char*>(geometry) + 0x10, &transform, sizeof(transform));''')
        return text
    return text
