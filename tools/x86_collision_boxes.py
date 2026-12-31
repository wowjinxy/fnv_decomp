"""Win32 EA7530 and the box query paths shared with EB38F0 / EB3CA0."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_collision_distances.h"\n'


def box_solvers(text):
    # Keep unrelated ExtentBox's BoxVec3. Only EB42E0 and the EB50F0
    # helpers share the oriented box and its three floating parameters.
    text = block(text, 'struct OrientedBox\n', '// @fnv 0x00eb42e0', HEADER)
    text = block(text, 'extern double DAT_01012060;', 'static inline float& S00eb50f0_At', '')
    for start, stop in (('// @fnv 0x00eb42e0', 'struct S_00eb5e30_Obj\n'),
                        ('static inline float& S00eb50f0_At', 'class PortPoint\n')):
        i = text.index(start)
        j = text.index(stop, i)
        body = text[i:j].replace('BoxVec3', 'NiPoint3')
        body = body.replace('GetSqrDistanceToOrientedBox(', 'FnvCollision::PointBox(')
        body = body.replace('OrientedBox', 'NiBox')
        body = body.replace('NiSqrDistance_Compute_00eb50f0(', 'FnvCollision::SegmentBox(')
        for n in range(3):
            body = body.replace(f'axis{n}', f'axes[{n}]').replace(f'extent{n}', f'extents[{n}]')
        if start.startswith('static'):
            body = edit(body, 'S00eb50f0_Seg', 'NiSegment')
            body = edit(body, 'apSegment->dir', 'apSegment->direction', 6)
            body = edit(body, 'return (&v.x)[i];', 'return v.components[i];', 2)
            body = edit(body, 'return (&b.extents[0])[i];', 'return b.extents[i];')
            body = edit(body, 'DAT_01012060', '0.0')
        text = text[:i] + body + text[j:]
    return text


def box_projection(text):
    # The two EA7730 calls test the same original query, even if clamping
    # against the first box has changed *position in the meantime.
    text = block(text, 'namespace fnv_00ea7530 {', '}  // namespace fnv_00ea7530', '')
    text = edit(text, '}  // namespace fnv_00ea7530', '')
    text = block(text, 'struct CollisionBox\n', 'static __forceinline float Round(float v)',
                 '#include "fnv_win32_box_sweep.inl"\n\n')
    i = text.index('static __forceinline float Round(float v)')
    j = text.index('\n#include <math.h>', i)
    body = text[i:j]
    body = edit(body, 'const CollisionBox& box', 'const NiBox& box', 2)
    body = edit(body, 'const CollisionBox*', 'const NiBox*', 2)
    for n, axis in enumerate('XYZ'):
        body = body.replace(f'box.axis{axis}', f'box.axes[{n}]')
        body = body.replace(f'box.halfExtents.{axis.lower()}', f'box.extents[{n}]')
    body = edit(body, 'DAT_0106d508', 'static_cast<double>(0.99f)', 7)
    body = block(body, '    ProjectionQuery query;', '    bool firstIntersects',
                 '    const NiPoint3 center = *position;\n')
    for which in ('first', 'second'):
        body = edit(body, f'IntersectsSphereAndBox(threshold, {which}Box, {which}Direction, '
                    '&query, &::NiPoint3::ZERO)',
                    f'FnvCollision::SweepBoxSphere(threshold, *{which}Box, *{which}Direction, '
                    'center, 0.01f, NiPoint3::ZERO)')
    return text[:i] + body + text[j:]


def box_queries(text):
    text = edit(text, 'extern const float g_011c5aa8_arg1;\n\ninline NiPoint3::NiPoint3', 'inline NiPoint3::NiPoint3')
    for start, stop, expected in (
            ('struct Isect\n', 'struct V3\n', ['00ea3950', '00ea3c50']),
            ('struct NormalVec\n', 'class ReworkPoint\n', ['00ea3a60', '00ea2030'])):
        i = text.index(start)
        j = text.index(stop, i)
        section = text[i:j]
        if section.count('// @fnv ') != 2 or any('// @fnv 0x' + a not in section for a in expected):
            raise ValueError(f'Unexpected box contact range: {start}')
        text = text[:i] + text[j:]
    return text + '\n#include "fnv_win32_box_contacts.inl"\n'


def box_contact(text):
    """EA7D40: retain the fifteen separation axes and the original tie rules."""
    i = text.index('class SweepPoint\n')
    j = text.index('// @fnv 0x00ea7d40', i)
    k = text.index('\n}', text.index('bool __cdecl NiBoxBV_BoxBoxFindIntersect(', j)) + 2
    assert text[i:k].count('// @fnv ') == 1
    body = text[j:k].replace('SweepPoint', 'NiPoint3').replace('SweepBox', 'NiBox')
    body = body.replace('.GetNavMeshData()', '.center').replace('.GetExtents()', '.extents')
    body = body.replace('.GetAxes()', '.axes').replace('.DotProduct(', '.Dot(')
    for n in range(3):
        body = body.replace(f'.GetAxis({n})', f'.axes[{n}]')
    body = edit(body, '[k]', '.components[k]', 66)
    body = edit(body, 'kV1.SubtractIntoVector(kV0)', 'BoxDelta(kV1, kV0)')
    body = edit(body, 'b1.center.SubtractIntoVector(b0.center)', 'BoxDelta(b1.center, b0.center)')
    body = edit(body, 'kIntrPt.SubtractIntoVector(b0.center)', 'BoxDelta(kIntrPt, b0.center)')
    body = edit(body, 'FUN_004a3760(0.5f, b0.center.FUN_00439e90(b1.center))',
                'Add(b0.center, b1.center) * 0.5f')
    for t, count in (('fTime', 1), ('fIntrTime', 9)):
        body = edit(body, f'vRelPos0.FUN_00439e90(FUN_004a3760({t}, W))',
                    f'Add(vRelPos0, W * {t})', count)
    body = edit(body, '.FUN_004b3800(', '.Cross(', 18)
    body = edit(body, 'kNormal0.FUN_004a7290()', 'kNormal0.Dot(kNormal0)')
    body = edit(body, 'kNormal0.Unitize_004a0c10();', 'kNormal0.Unitize();')
    body = edit(body, 'DAT_0104da4c', 'FLT_EPSILON', 2)
    body = edit(body, 'fIntrTime, kIntrPt);', '&fIntrTime, &kIntrPt);', 11)
    # EA7730 always receives the hit time by address. Preserve reversed
    # order in the A-axis case and normal order in the other ten calls.
    helper = '''static NiPoint3 BoxDelta(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
'''
    adapter = '''
bool __cdecl FnvCollision::FindBoxBox(float duration, void* a, void* v, void* b, void* w,
    float* time, void* point, bool normals, void* n0, void* n1)
{
    return NiBoxBV_BoxBoxFindIntersect(duration,
        static_cast<NiBoxBV*>(a)->m_kBox, *static_cast<NiPoint3*>(v),
        static_cast<NiBoxBV*>(b)->m_kBox, *static_cast<NiPoint3*>(w),
        *time, *static_cast<NiPoint3*>(point), normals,
        *static_cast<NiPoint3*>(n0), *static_cast<NiPoint3*>(n1));
}'''
    return text[:i] + helper + text[text.index('inline float NiAbs(', i):text.index(
        'void __cdecl ClampPositionToBoxes(', i)] + body + adapter + text[k:]
