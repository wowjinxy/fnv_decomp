"""Win32: bind verified NiBoundingVolume::TestIntersect targets with their real types."""
from x86_collision_tables import COLLISION, OWNER, STAGING
from x86_doors import edit

HEADER = '#include "fnv_win32_collision_pairs.h"\n'
HALF = COLLISION + 'nihalfspacebv.cpp'
BOX = COLLISION + 'niboxbv.cpp'
SPHERE = COLLISION + 'nispherebv.cpp'
DISPATCH = STAGING + '.cpp'

# PC E98FF0 row-major test matrix. No other table has this signature.
PAIRS = {
    SPHERE: [(0, 'SphereSphere', 'CheckSweptSphereOverlap')],
    BOX: [(6, 'BoxSphere', 'IntersectsSphereAndBox'), (7, 'BoxBox', 'NiBoxBV_BoxBoxTestIntersect'),
          (8, 'BoxCapsule', 'NiBoxBV_BoxCapsuleTestIntersect')],
    HALF: [
        (24, 'UnionOther', 'NiUnionBV_UnionOtherTestIntersect'),
        (30, 'HalfSphere', 'NiHalfSpaceBV_HalfSpaceSphereTestIntersect'),
        (31, 'HalfBox', 'IsIntersectingFogPlane'),
        (32, 'HalfCapsule', 'NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect'),
        (35, 'HalfHalf', 'NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect'),
    ],
    DISPATCH: [(28, 'UnionUnion', 'NiUnionBV_UnionUnionTestIntersect')],
}

BODIES = {
    HALF: '#include "fnv_win32_collision_half.inl"\n',
    SPHERE: '''bool __cdecl FnvCollision::SphereSphere(float t, void* a, void* v, void* b, void* w)
{
    return CheckSweptSphereOverlap(t, *static_cast<NiBoundingVolume*>(a),
        *static_cast<NiPoint3*>(v), *static_cast<NiBoundingVolume*>(b), *static_cast<NiPoint3*>(w));
}
''',
    BOX: '''bool __cdecl FnvCollision::BoxBox(float t, void* a, void* v, void* b, void* w)
{
    return NiBoxBV_BoxBoxTestIntersect(t, *static_cast<OBoxBV*>(a),
        *static_cast<PodPoint3*>(v), *static_cast<OBoxBV*>(b), *static_cast<PodPoint3*>(w));
}
''',
    DISPATCH: '''bool __cdecl FnvCollision::UnionUnion(float t, void* a, void* v, void* b, void* w)
{
    return NiUnionBV_UnionUnionTestIntersect(t, static_cast<ItemArrayOwner*>(a),
        v, static_cast<ItemArrayOwner*>(b), w);
}
''',
}


def collision_pairs(text, path):
    if path == OWNER:
        for entries in PAIRS.values():
            for index, adapter, target in entries:
                if index == 24:
                    text = edit(text, 'struct D_00e9e980;\n'
                                'bool __cdecl NiUnionBV_UnionOtherTestIntersect(float, D_00e9e980*, void*, void*, void*);\n', '')
                    text = edit(text, '(PFN)' + target + ';',
                                'reinterpret_cast<PFN>(FnvCollision::UnionOther);', 4)
                else:
                    text = edit(text, f'void __cdecl {target}();\n', '')
                    text = edit(text, f'a[{index}] = {target};',
                                f'a[{index}] = reinterpret_cast<PFN>(FnvCollision::{adapter});')
        return HEADER + text

    if path == HALF:
        text = edit(text, 'bool __cdecl NiBoundingVolume_TestIntersect(float, void*, void*, void*, void*);\n', '')
    if path in (STAGING + suffix + '.cpp' for suffix in (
            '', '_rtm_variant', '_noehsc_variant', '_ehsc_noehsc_variant')):
        if path != DISPATCH:
            text = HEADER + text
        text = edit(text, '(float, void*, unsigned int, void*, unsigned int);',
                    '(float, void*, void*, void*, void*);')
        text = edit(text, 'bool __cdecl NiBoundingVolume_TestIntersect(float fTime, void* kBV0, '
                    'unsigned int kVel0, void* kBV1, unsigned int kVel1);\n', '')
        text = edit(text, 'NiBoundingVolume_TestIntersect(float fTime, FUN_00e9c8c0_obj* kBV0, '
                    'unsigned int kVel0, FUN_00e9c8c0_obj* kBV1, unsigned int kVel1)',
                    'NiBoundingVolume_TestIntersect(float fTime, void* first, void* kVel0, '
                    'void* second, void* kVel1)')
        text = edit(text, 'ItemArrayOwner* kABV0, unsigned int kV0, ItemArrayOwner* kABV1, unsigned int kV1)',
                    'ItemArrayOwner* kABV0, void* kV0, ItemArrayOwner* kABV1, void* kV1)')
        if path == DISPATCH:
            text = edit(text, '    unsigned int uiFirstIndex = kBV0->GetIndex() * 6;',
                        '    auto* kBV0 = static_cast<FUN_00e9c8c0_obj*>(first);\n'
                        '    auto* kBV1 = static_cast<FUN_00e9c8c0_obj*>(second);\n'
                        '    unsigned int uiFirstIndex = kBV0->GetIndex() * 6;')
    if path in BODIES:
        return HEADER + text + '\n' + BODIES[path]
    return text
