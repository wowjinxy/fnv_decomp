"""Use NiBound throughout the native Win32 multibound dispatch chain."""
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'


def bound_queries(text, path):
    if path == 'include/BSMultiBoundShape.h':
        text = edit(text, 'class SphereBound;', 'class NiBound;')
        text = edit(text, 'virtual int v98(SphereBound* b);', 'virtual int CheckBound(const NiBound&) = 0;')
        return edit(text, 'virtual void va4(SphereBound* b);', 'virtual void GetNiBound(NiBound&) = 0;')
    if path in (f'include/BSMultiBound{s}.h' for s in ('Sphere', 'AABB', 'OBB', 'Capsule')):
        if path.endswith('AABB.h'):
            text = edit(text, '    void GetNiBound(Vec4* aBound);\n', '')
        return edit(text, 'public:\n', 'public:\n    int CheckBound(const NiBound&) override;\n'
                    '    void GetNiBound(NiBound&) override;\n')
    if path == SHARED + 'bgsprimitive.cpp':
        text = block(text, 'namespace fnv_00c37110 {', '// @fnv 0x00c37fc0', '')
        text = block(text, '// @fnv 0x00c389e0', 'namespace fnv_00c4f9b0 {', '')
        text = block(text, 'struct MultiBoundSphereVector :', '// Allocates and constructs a sphere bound.', '')
        return block(text, 'struct MultiBoundAABBSphereTest :', 'struct Plane\n', '')
    if path == SHARED + 'bgsprimitive_ob1_rtm_variant.cpp':
        # This unit only supplies C365F0 and its local math helpers.
        head, old = text.split('double __cdecl fabs(double);')
        if old.count('// @fnv ') != 1 or '// @fnv 0x00c365f0' not in old:
            raise ValueError('Unexpected OBB query unit')
        return head + '''#include "BSMultiBoundOBB.h"
#include "BSMultiBoundSphere.h"
#include "BSMultiBoundCapsule.h"
#include "fnv_win32_bound_queries.inl"
'''
    if path == SHARED + 'bgsprimitive_ob1_variant.cpp':
        text = edit(text, 'struct SphereBound { float x, y, z, r; };', '#include "NiBound.h"')
        return edit(text, 'SphereBound j;\n        c->va4(&j);\n        return this->v98(&j);',
                    'NiBound j;\n        c->GetNiBound(j);\n        return this->CheckBound(j);')
    if path == SHARED + 'tesleveledlist.cpp':
        text = block(text, 'struct FUN_00c611e0_shell', 'struct FUN_00c61230_shell', '')
        return block(text, 'struct FUN_00c61250_shell', 'struct FUN_00c61260_shell', '')
    return text
