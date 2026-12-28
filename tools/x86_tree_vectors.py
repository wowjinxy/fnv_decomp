"""Win32 owners of the SpeedTree vectors shared with the B2 staging units."""
from x86_curve_owners import definition
from x86_doors import block, edit

FROND = 'src/speedtree/frondengine_ob1_variant.cpp'
LEAF = 'src/speedtree/leafgeometry_ob1_variant.cpp'
SPLINE = 'src/speedtree/libspline_source/idvspline'
B2 = 'src/staging/blk_00b20000_od'
STAGING = tuple(B2 + suffix + '.cpp' for suffix in (
    '', '_ob1_rtm_variant', '_ob1_variant', '_ob1_variant_rtm_variant',
))
OWNER = B2 + '_ob1_variant_std_variant.cpp'
HEADER = '#include "fnv_win32_tree_vectors.h"\n'


def spline_layout(text, name, members):
    body = definition(text, 'struct ' + name + '\n') + ';'
    typed = edit(body, '    FUN_00b31270 ', '    vec_ctor::FUN_00b31270 ', 4)
    checks = [f'static_assert(sizeof({name}) == 0x84);']
    checks.extend(f'static_assert(offsetof({name}, {member}) == {12 + 24*i});'
                  for i, member in enumerate(members))
    return edit(text, body, typed + '\n' + '\n'.join(checks))


DISTANCE_HEADER = '#include "fnv_win32_tree_distance.h"\n'
TREE_RT = 'src/speedtree/speedtreert.cpp'
SHADOW = 'src/speedtree/projectedshadow_ob1_variant.cpp'
MATCHER = 'src/staging/blk_00b40000_od_ob1_variant.cpp'
BRANCH = 'src/speedtree/branch.cpp'
TREE_VARIANT = 'src/speedtree/speedtreert_ob1_variant.cpp'


def distance(text, path):
    if path == TREE_RT:
        text = edit(text, definition(text, 'struct V3cdd0\n') + ';', '')
        old = definition(text, 'float V3cdd0::CVec3_Distance(')
        # The PC stores the squared sum to a float before SAR and ADD.
        # In particular coincident points do NOT return exactly zero.
        text = edit(text, old, '''float V3cdd0::CVec3_Distance(const V3cdd0* cVec)
{
    const float dx = cVec->x - x, dy = cVec->y - y, dz = cVec->z - z;
    const float squared = dz * dz + (dy * dy + dx * dx);
    const int bits = __builtin_bit_cast(int, squared);
    return __builtin_bit_cast(float, (bits >> 1) + 0x1fc00000);
}''')
    elif path in (LEAF, SHADOW):
        prefix = 'inline ' if path == LEAF else ''
        text = edit(text, definition(text, prefix + 'float LocalVec3::CVec3_Distance('), '')
        if path == LEAF:
            text = edit(text, 'center.CVec3_Distance(', 'TreePointDistance(center, ', 8)
        else:
            for name in ('lowerAA', 'lowerB6'):
                text = edit(text, name + '.CVec3_Distance(', 'TreePointDistance(' + name + ', ')
    elif path == BRANCH:
        text = edit(text, 'pCurrent->sub.CVec3_Distance(&m_pActionSuccessor->sub)',
                    'TreePointDistance(pCurrent->sub, m_pActionSuccessor->sub)')
    elif path == FROND:
        text = edit(text, 'aA1.CVec3_Distance(b111)', 'TreePointDistance(aA1, b111)', 2)
        text = edit(text, 'point21.CVec3_Distance(priorVal)', 'TreePointDistance(point21, priorVal)')
        # B18C98 reads only the FrondPoint base, not the guide rotation.
        text = edit(text, definition(text, '    inline float CVec3_Distance(const FrondPoint& cVec) const'), '')
        text = edit(text, 'guide->m_kPoints[i].CVec3_Distance(guide->m_kPoints[i + 1])',
                    'TreePointDistance<FrondPoint, FrondPoint>(guide->m_kPoints[i], guide->m_kPoints[i + 1])')
    elif path == MATCHER:
        text = edit(text, '(*i)->GetPosition().CVec3_Distance((*j2)->GetPosition())',
                    'TreePointDistance((*i)->GetPosition(), (*j2)->GetPosition())')
    elif path == TREE_VARIANT:
        text = edit(text, 'return CVec3_Distance(v);', 'return TreePointDistance(*this, v);')
    else:
        return text
    return DISTANCE_HEADER + text


def tree_vectors(text, path):
    text = distance(text, path)
    if path == OWNER:
        # The modern STL layout is not the VC9 proxy plus two allocator slots.
        if text.count('FUN_00b31270::FUN_00b31270() = default;') != 1 or text.count('@fnv') != 1:
            raise ValueError('Recheck B31270 constructor unit')
        return '#include "fnv_win32_tree_vectors.inl"\n'
    if path == FROND:
        return HEADER + block(text, 'struct FUN_00449fd0 : FrondFloatStorage\n', 'struct Color4\n', '')
    if path == LEAF:
        return HEADER + block(text, 'struct Allocator\n', 'struct LeafRecord\n', '')
    if path not in STAGING and path not in (SPLINE + '.cpp', SPLINE + '_ob1_variant.cpp'):
        return text
    for name in ('FUN_00449fd0', 'FUN_00b31270'):
        text = edit(text, definition(text, 'struct ' + name + '\n') + ';', '')
    if path in STAGING:
        for name in ('FUN_00449fd0', 'FUN_00b31270'):
            if name == 'FUN_00b31270' and path in STAGING[:2]:
                continue
            for prefix in ('', '~'):
                text = edit(text, name + '::' + prefix + name + '()\n{}', '')
        text = spline_layout(text, 'FUN_00b37590', ('m_0c', 'm_24', 'm_3c', 'm_54', 'm_6c'))
        copies = []
        if path != STAGING[0]:
            copies.append('extern "C" void __cdecl Object_UpdateFields_00b35f00(unsigned int n)')
        if path == STAGING[3]:
            copies.extend(('FUN_00b357d0::FUN_00b357d0(const FUN_00b357d0& other)',
                           'int& LookupMap::UpdateState_00b39210(const MapKey& sought)'))
        for signature in copies:
            text = edit(text, definition(text, signature), '')
    elif path == SPLINE + '.cpp':
        text = spline_layout(text, 'FUN_00b377c0', ('m0', 'm1', 'm2', 'm3', 'm4'))
    else:
        for name in ('FUN_00b377c0', 'FUN_00b37660'):
            text = spline_layout(text, name, ('unk0c', 'unk24', 'unk3c', 'unk54', 'unk6c'))
    return HEADER + text
