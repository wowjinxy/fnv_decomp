"""Use NiBound throughout the native Win32 multibound dispatch chain."""
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'


def bound_queries(text, path):
    if path == 'include/BSMultiBoundShape.h':
        text = edit(text, 'class SphereBound;', 'class NiBound;\nclass NiFrustumPlanes;\n'
                    'class NiLines;\nclass NiTriShape;\nclass NiColorA;')
        text = edit(text, 'virtual void vf42();',
                    'virtual void MakeDebugGeom(NiLines*, NiTriShape*, NiColorA) = 0;')
        text = edit(text, 'virtual int v98(SphereBound* b);', 'virtual int CheckBound(const NiBound&) = 0;')
        text = edit(text, 'virtual void vf39();', 'virtual bool WithinFrustum(const NiFrustumPlanes&) = 0;')
        text = edit(text, 'virtual void vf40();', 'virtual bool CompletelyWithinFrustum(const NiFrustumPlanes&) = 0;')
        return edit(text, 'virtual void va4(SphereBound* b);', 'virtual void GetNiBound(NiBound&) = 0;')
    if path in (f'include/BSMultiBound{s}.h' for s in ('Sphere', 'AABB', 'OBB', 'Capsule')):
        if path.endswith('AABB.h'):
            text = edit(text, '    void GetNiBound(Vec4* aBound);\n', '')
        if path.endswith('OBB.h'):
            text = edit(text, '    bool BSMultiBoundOBB_CompletelyWithinFrustum(const NiFrustumPlanes& frustum);\n', '')
        return edit(text, 'public:\n', 'public:\n    int CheckBound(const NiBound&) override;\n'
                    '    bool WithinFrustum(const NiFrustumPlanes&) override;\n'
                    '    bool CompletelyWithinFrustum(const NiFrustumPlanes&) override;\n'
                    '    void GetNiBound(NiBound&) override;\n'
                    '    void MakeDebugGeom(NiLines*, NiTriShape*, NiColorA) override;\n')
    if path == SHARED + 'bgsprimitive.cpp':
        text = block(text, 'namespace fnv_00c37110 {', '// @fnv 0x00c37fc0', '')
        text = block(text, '// @fnv 0x00c389e0', 'namespace fnv_00c4f9b0 {', '')
        text = block(text, 'struct MultiBoundSphereVector :', '// Allocates and constructs a sphere bound.', '')
        text = block(text, 'struct Vec12\n', 'struct FUN_00c49850_cls', '')
        text = block(text, 'struct KVec\n', 'struct PointB\n', '')
        text = block(text, 'struct PointB\n', "// Initializes the primitive's color, extents", '')
        text = block(text, 'struct FUN_00c50370_shell', 'extern float _DAT_010162c0;', '')
        return block(text, 'struct MultiBoundAABBSphereTest :', "// Initializes the sphere's geometry", '')
    if path == SHARED + 'bgsprimitive_ob1_rtm_variant.cpp':
        # This unit only supplies C365F0 and its local math helpers.
        head, old = text.split('double __cdecl fabs(double);')
        if old.count('// @fnv ') != 1 or '// @fnv 0x00c365f0' not in old:
            raise ValueError('Unexpected OBB query unit')
        return head + '''#include "BSMultiBoundOBB.h"
#include "BSMultiBoundSphere.h"
#include "BSMultiBoundCapsule.h"
#include "fnv_win32_bound_queries.inl"
#include "fnv_win32_bound_frustum.inl"
#include "NiLinesData.h"
#include "NiTriShape.h"
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiAVObject, m_kLocal) + offsetof(NiTransform, m_Translate) == 0x58);
static_assert(offsetof(NiGeometryData, m_pkVertex) == 0x20);
static_assert(offsetof(NiGeometryData, m_pkColor) == 0x28);
static_assert(offsetof(NiLinesData, m_pkFlags) == 0x40);
static_assert(offsetof(NiTriShapeData, m_pusTriList) == 0x48);
#include "fnv_win32_bound_debug.inl"
'''
    if path == SHARED + 'bgsprimitive_ob1_variant.cpp':
        text = block(text, 'namespace BoxGeometry {', 'namespace bs {', '')
        text = block(text, '// LocalPt3:', '#include "../../include/NiMatrix3.h"', '')
        text = block(text, 'struct C37050_Plane', 'static __forceinline void DeadQ1()', '')
        text = block(text, 'inline LocalPt3::LocalPt3() {}', 'class CloningProcess;', '')
        text, tail = text.split('namespace FrustumBoxTest {')
        if tail.count('// @fnv ') != 1 or '// @fnv 0x00c36f20' not in tail:
            raise ValueError('Unexpected OBB frustum unit')
        text = edit(text, 'struct SphereBound { float x, y, z, r; };', '#include "NiBound.h"')
        return edit(text, 'SphereBound j;\n        c->va4(&j);\n        return this->v98(&j);',
                    'NiBound j;\n        c->GetNiBound(j);\n        return this->CheckBound(j);')
    if path == SHARED + 'tesleveledlist.cpp':
        return block(text, 'struct FUN_00c611e0_shell', "// Keep the scalar-deletion entry's", '')
    return text
