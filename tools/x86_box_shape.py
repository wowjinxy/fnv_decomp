"""Native Win32 hkpBoxShape: the last seven PC vtable slots at 010C70B4."""
from x86_doors import edit

BOX = 'src/havok/physics/collide/shape/convex/box/hkpboxshape'
OWNER = BOX + '.cpp'
VERTICES = BOX + '_gs_ehsc_nogs_noehsc_variant.cpp'


def box_shape(text, path):
    if path not in (OWNER, VERTICES):
        return text
    if path == VERTICES:
        # This variant owns C9DCD0 only; C9DCB0 is the centre, not a
        # second entry in the vertex conversion unit.
        text = edit(text, '''// @fnv 0x00c9dcb0
extern "C" void __stdcall ZeroResult(LocalM128* result)
{
    *result = _mm_setzero_ps();
}''', '')
        start = text.index('struct FUN_00c9dcd0_vertex')
        end = text.index('// @fnv 0x00c9dcd0', start)
        text = text[:start] + '#include "fnv_win32_box_vertex.h"\n' + text[end:]
        text = edit(text, 'void __thiscall FUN_00c9dcd0_object::hkpBoxShape_convertVertexIdsToVerticesImpl('
                    'const unsigned short* ids, int count, FUN_00c9dcd0_vertex* output)',
                    'void hkpBoxShape::GetVerticesFromIds(const hkpVertexId* ids, int count, '
                    'Vector4WithInt24W* output) const')
        text = edit(text, 'DAT_010c7030[id], halfExtents', 'DAT_010c7030[id], m_halfExtents.m_vComponents')
        return edit(text, 'output->id = id | 0x3f000000u;',
                    'const unsigned int tag = id | 0x3f000000u;\n        memcpy(&output->w, &tag, sizeof(tag));')

    # C9DC40 and C9E120 both load 010C44D0, four sign bits.
    text = edit(text, 'extern float DAT_010c44d0[4];',
                '''#include "fnv_win32_box_vertex.h"
#include "hkSphere.h"
static_assert(sizeof(hkpBoxShape) == 0x30 && offsetof(hkpBoxShape, m_radius) == 0x10);
static_assert(offsetof(hkpBoxShape, m_halfExtents) == 0x20 && sizeof(hkSphere) == 16);
static const LocalM128 boxSignMask = {{-0.0f, -0.0f, -0.0f, -0.0f}};''')
    text = edit(text, '_mm_load_ps(DAT_010c44d0)', 'boxSignMask')
    text = edit(text, 'extern const LocalM128 g_brSignMask;', '', 2)
    text = edit(text, 'v.m_vComponents, g_brSignMask', 'v.m_vComponents, boxSignMask')
    text = edit(text, '*(unsigned*)&e.w = (m & 7) | 0x3F000000;',
                'const unsigned tag = (m & 7) | 0x3F000000;\n    memcpy(&e.w, &tag, sizeof(tag));')
    # Bit 0 negates X, bit 1 Y, bit 2 Z. Leave W unchanged for the radius.
    text = edit(text, 'extern "C" const LocalM128 DAT_010c7030[8];',
                '''extern "C" const LocalM128 DAT_010c7030[8] = {
    {{ 1, 1, 1, 1}}, {{-1, 1, 1, 1}}, {{ 1,-1, 1, 1}}, {{-1,-1, 1, 1}},
    {{ 1, 1,-1, 1}}, {{-1, 1,-1, 1}}, {{ 1,-1,-1, 1}}, {{-1,-1,-1, 1}}
};''')
    return text + '''
// 010C70B4 +2C..+44. Use the mapped implementations for the typed slots.
int hkpBoxShape::GetNumCollisionSpheres() const { return hkpBoxShape_ReturnConstant_8(); }

const hkSphere* hkpBoxShape::GetCollisionSpheres(hkSphere* output) const
{
    LocalM128 spheres[8];
    getCollisionSpheresImpl(spheres);
    for (unsigned i = 0; i != 8; ++i)
        output[i].m_pos.m_vComponents = spheres[i];
    return output;
}

void hkpBoxShape::GetFirstVertex(hkVector4& out) const { GetHalfExtents(out); }

void hkpBoxShape::GetSupportVertex(const hkVector4& direction, Vector4WithInt24W& out) const
{
    const_cast<hkpBoxShape*>(this)->getSupportingVertexImpl(direction.elements, out.elements);
}

// 00C9E1E0: MOV EAX,2; RET 1Ch. No features or contact data modified.
int hkpBoxShape::WeldContactPoint(hkpVertexId*, hkUint8&, hkVector4&, const hkTransform*,
                                 const hkpConvexShape*, const hkTransform*, hkVector4&) const
{
    return WELD_RESULT_ACCEPT_CONTACT_POINT_UNMODIFIED;
}

void hkpBoxShape::GetCentre(hkVector4& out) const { ZeroResult(&out.m_vComponents); }
'''
