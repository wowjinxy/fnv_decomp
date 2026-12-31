"""Win32 E9C950 contact dispatch and the corresponding E98FF0 table entries."""
import re
from x86_collision_pairs import DISPATCH, HALF, OWNER, SPHERE, STAGING
from x86_doors import block, edit


SLOTS = (
    ((24, 25, 26, 27, 29), 'NiUnionBV_UnionOtherFindIntersect', 'FindUnionOther'),
    ((28,), 'NiUnionBV_UnionUnionFindIntersect', 'FindUnionUnion'),
    ((30,), 'NiHalfSpaceBV_HalfSpaceSphereFindIntersect', 'FindHalfSphere'),
    ((31,), 'NiHalfSpaceBV_HalfSpaceBoxFindIntersect', 'FindHalfBox'),
    ((32,), 'NiHalfSpaceBV_HalfSpaceCapsuleFindIntersect', 'FindHalfCapsule'),
    ((35,), 'IntersectPlanes', 'FindHalfHalf'),
    ((0,), 'IntersectSpheres', 'FindSphereSphere'),
    ((7,), 'NiBoxBV_BoxBoxFindIntersect', 'FindBoxBox'),
    ((6,), 'NiBoxBV_BoxSphereFindIntersect', 'FindBoxSphere'),
    ((8,), 'NiBoxBV_BoxCapsuleFindIntersect', 'FindBoxCapsule'),
    ((12,), 'NiCapsuleBV_CapsuleSphereFindIntersect', 'FindCapsuleSphere'),
    ((14,), 'NiCapsuleBV_CapsuleCapsuleFindIntersect', 'FindCapsuleCapsule'),
)

ARGUMENTS = ('float fTime, void* {a}, void* {v}, void* {b}, void* {w}, '
             'float* fIntrTime, void* kIntrPt, bool bCalcNormals, void* kNormal0, void* kNormal1')


def replace_once(text, pattern, replacement):
    text, count = re.subn(pattern, replacement, text, flags=re.MULTILINE)
    if count != 1:
        raise ValueError(f'Expected one contact pattern {pattern!r}, got {count}')
    return text


def collision_contacts(text, path):
    if path == OWNER:
        for indices, name, entry in SLOTS:
            text = edit(text, f'void __cdecl {name}();\n', '')
            for index in indices:
                text = edit(text, f'b[{index}] = {name};',
                            f'b[{index}] = reinterpret_cast<PFN>(FnvCollision::{entry});')
        return text
    if path == SPHERE:
        # Only EABB20 uses this V3. Leave the nearby triangle's LocalPt3 alone.
        start = text.index('struct V3\n')
        finish = text.index('struct Triangle\n', start)
        assert text[start:finish].count('// @fnv ') == 1 and '// @fnv 0x00eabb20' in text[start:finish]
        return block(text, 'struct V3\n', 'struct Triangle\n',
                     '#include "fnv_win32_sphere_contact.inl"\n\n')
    if path == HALF:
        # E9DA30 shares the real E9D2C0 sphere path. E9E2C0's SweepPoint
        # is unrelated to the box unit's class of the same name.
        for begin, end, address in (
                ('class SweepPoint\n', '// pdb: structure Sphere,', '00e9e2c0'),
                ('struct Vec72\n', '#include "fnv_win32_collision_half.inl"', '00e9da30')):
            region = text[text.index(begin):text.index(end, text.index(begin))]
            assert re.findall(r'// @fnv 0x(\w+)', region) == [address]
            text = block(text, begin, end, '')
        text = block(text, 'struct SphBV :', '__forceinline bool SweepContact(',
                     '#include "NiSphereBV.h"\n')
        text = edit(text, 'const SphBV& kSphereBV = (const SphBV&)kBV1;',
                    'const auto& kSphereBV = static_cast<const NiSphereBV&>(kBV1);')
        text = edit(text, 'const NiSphere& kSphere = kSphereBV.m_kBoundingSphere;',
                    'const NiSphere& kSphere = kSphereBV.m_kSphere;')
        text += '\n#include "fnv_win32_half_contacts.inl"\n'
        return text + '\n#include "fnv_win32_collision_contacts.inl"\n'
    if path not in (STAGING + suffix + '.cpp' for suffix in (
            '', '_rtm_variant', '_noehsc_variant', '_ehsc_noehsc_variant')):
        return text

    text = replace_once(text, r'^typedef int\s*\(__cdecl\s*\*\s*FUN_00e9c950_handler\)\([^;]+\);',
                        'using FUN_00e9c950_handler = FnvCollision::Contact*;')
    text = replace_once(text, r'^bool __cdecl DispatchPairHandler\([^;()]+\);\n', '')
    text = replace_once(text, r'^extern "C" bool __cdecl E9C950_probe\([^;()]+\);\n', '')
    args = ARGUMENTS.format(a='first', b='second', v='kVel0', w='kVel1')
    text = replace_once(text, r'^int DispatchPairHandler\([^()]+\)',
                        f'bool __cdecl DispatchPairHandler({args})')
    if path == DISPATCH:
        text = edit(text, '    int iFirstKey = kBV0->Slot3() * 3;',
                    '    auto* kBV0 = static_cast<FUN_00e9c950_cls_key*>(first);\n'
                    '    auto* kBV1 = static_cast<FUN_00e9c950_cls_key*>(second);\n'
                    '    int iFirstKey = kBV0->Slot3() * 3;')
        text = edit(text, 'E9C950_probe', 'DispatchPairHandler', 2)

    # Both recursive union entries call E9C950 with actual item pointers.
    # Keep their local array views while accepting the exact callback type.
    for _, name, entry in SLOTS[:2]:
        both = entry == 'FindUnionUnion'
        first = 'E9EB60_Item' if both else 'FNVItemHolder'
        args = ARGUMENTS.format(a='lhs', b='rhs' if both else 'kABV1', v='kV0', w='kV1')
        signature = f'bool __cdecl FnvCollision::{entry}({args})'
        pattern = rf'^bool __cdecl {name}\([^()]+\)'
        if path != DISPATCH:
            text = replace_once(text, pattern + r';\n', '')
            continue
        body = signature + '\n{\n    auto* kABV0 = static_cast<' + first + '*>(lhs);'
        if both:
            body += '\n    auto* kABV1 = static_cast<E9EB60_Item*>(rhs);'
        text = replace_once(text, pattern + r'\n\{', body)
    return text
