"""Win32 E9EA70 and E9EC10 check AL after their recursive triangle calls."""
from x86_collision_tables import COLLISION
from x86_collision_contacts import replace_once
from x86_collision_pairs import OWNER, BOX, HALF, DISPATCH, STAGING
from x86_doors import edit

CAPSULE = COLLISION + 'nicapsulebv.cpp'
HEADER = '#include "fnv_win32_collision_triangles.h"\n'
TEST = ('float fTime, void* volume, void* kVel0, void* kVert0, '
        'void* kVert1, void* kVert2, void* kVel1')
FIND = TEST + ', float* fIntrTime, void* kIntrPt, bool bCalcNormals, void* kNormal0, void* kNormal1'
ENTRIES = (
    ('C', 0, 'SphereTriangleSweepTest', 'TestSphereTriangle'),
    ('C', 1, 'NiBoxBV_BoxTriTestIntersect', 'TestBoxTriangle'),
    ('C', 2, 'CapsuleTriangleIntersect', 'TestCapsuleTriangle'),
    ('C', 4, 'NiUnionBV_UnionTriTestIntersect', 'TestUnionTriangle'),
    ('C', 5, 'NiHalfSpaceBV_HalfSpaceTriTestIntersect', 'TestHalfTriangle'),
    ('D', 0, 'SphereTriangleCollision', 'FindSphereTriangle'),
    ('D', 1, 'NiBoxBV_BoxTriFindIntersect', 'FindBoxTriangle'),
    ('D', 2, 'NiCapsuleBV_CapsuleTriFindIntersect', 'FindCapsuleTriangle'),
    ('D', 4, 'NiUnionBV_UnionTriFindIntersect', 'FindUnionTriangle'),
    ('D', 5, 'NiHalfSpaceBV_HalfSpaceTriFindIntersect', 'FindHalfTriangle'),
)


def collision_triangles(text, path):
    if path == OWNER:
        for table, index, name, entry in ENTRIES:
            text = edit(text, f'void __cdecl {name}();\n', '')
            text = edit(text, f'pTable{table}[{index}] = {name};',
                        f'pTable{table}[{index}] = reinterpret_cast<PFN>(FnvCollision::{entry});')
        return HEADER + text
    if path == BOX:
        return HEADER + text + '\n#include "fnv_win32_collision_box_triangles.inl"\n'
    if path == HALF:
        return HEADER + text + '''
bool __cdecl FnvCollision::TestHalfTriangle(float t, void* h, void* v,
    void* a, void* b, void* c, void* w)
{
    return NiHalfSpaceBV_HalfSpaceTriTestIntersect(t, static_cast<NiHalfSpaceBV*>(h),
        static_cast<LocalVec3*>(v), static_cast<LocalVec3*>(a), static_cast<LocalVec3*>(b),
        static_cast<LocalVec3*>(c), static_cast<LocalVec3*>(w));
}
'''
    if path == CAPSULE:
        text = replace_once(text, r'^bool __cdecl NiBoundingVolume_FindTriIntersect\([^()]+\);\n', '')
        return HEADER + replace_once(text, r'^bool __cdecl NiUnionBV_UnionTriFindIntersect\([^()]+\)\n\{',
                                     'bool __cdecl FnvCollision::FindUnionTriangle(' +
                                     FIND.replace('kVel', 'kV') + ')\n{\n'
                                     '    auto* kABV0 = static_cast<MatchList*>(volume);')
    if path not in (STAGING + suffix + '.cpp' for suffix in (
            '', '_rtm_variant', '_noehsc_variant', '_ehsc_noehsc_variant')):
        return text

    if path != DISPATCH:
        for prefix in ('void __cdecl NiBoundingVolume_TestTriIntersect', 'bool NiBoundingVolume_TestTriIntersect',
                       'bool NiUnionBV_UnionTriTestIntersect', 'void __cdecl NiBoundingVolume_FindTriIntersect'):
            if prefix in text:
                text = replace_once(text, '^' + prefix + r'\([^()]+\);\n', '')
        return HEADER + text
    text = replace_once(text, r'^bool NiBoundingVolume_TestTriIntersect\([^()]+\);\n', '')
    for local, kind, args, view in (
            ('DispatchFn_b4010', 'Test', TEST, 'DispatchObj_b4010'),
            ('FUN_00e9ca50_Entry', 'Find', FIND, 'FUN_00e9ca50_Object')):
        text = replace_once(text, rf'^typedef void \(__cdecl \*{local}\)\([^()]+\);',
                            f'using {local} = FnvCollision::Tri{kind}*;')
        name = f'NiBoundingVolume_{kind}TriIntersect'
        text = replace_once(text, rf'^void __cdecl {name}\([^()]+\)\n\{{',
                            f'bool __cdecl {name}({args})\n{{\n    auto* kBV0 = static_cast<{view}*>(volume);')
    text = replace_once(text, r'^bool NiUnionBV_UnionTriTestIntersect\([^()]+\)\n\{',
                        'bool __cdecl FnvCollision::TestUnionTriangle(' + TEST.replace('kVel', 'kV') +
                        ')\n{\n    auto* kABV0 = static_cast<Seq9ea*>(volume);')
    text = edit(text, '    fn(fTime, kBV0, kVel0, kVert0,', '    return fn(fTime, kBV0, kVel0, kVert0,')
    return HEADER + edit(text, '    entry(\n        forwardedValue,', '    return entry(\n        forwardedValue,')
