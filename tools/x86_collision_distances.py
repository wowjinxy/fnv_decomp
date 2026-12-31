"""Win32 E9F620/E9F760: native segment inputs and closest-point outputs."""
from x86_doors import block, edit
from x86_collision_tables import COLLISION, OWNER
from x86_collision_boxes import box_contact, box_projection, box_query, box_solvers

HEADER = '#include "fnv_win32_collision_distances.h"\n'


def segments(text):
    # EAF310. Preserve the original parallel/endpoint branches.
    i = text.index('inline float magnitude(')
    j = text.index('\n#include <string.h>', i)
    body = text[i:j]
    body = edit(body, 'float __cdecl NiSqrDistance_Compute(const S_Seg& a, const S_Seg& b,',
                'float __cdecl FnvCollision::SegmentSegment(const NiSegment& a, const NiSegment& b,')
    body = body.replace('S_Vec3', 'NiPoint3')
    for seg in ('a', 'b'):
        body = edit(body, seg + '.p', seg + '.origin')
        body = edit(body, seg + '.d', seg + '.direction', 5)
    return text[:i] + body + '\n#include "fnv_win32_capsule_pairs.inl"\n' + text[j:]


def triangle_solvers(text):
    # EB3230 receives two different 36-byte objects. The first has
    # three edges; the second is the sweep with four.
    text = block(text, 'namespace fnv_00eb3230 {', '}  // namespace fnv_00eb3230',
                 '#include "fnv_win32_triangle_sweep.inl"\n')
    text = edit(text, '}  // namespace fnv_00eb3230', '')
    i = text.index('namespace fnv_00eb1d20 {')
    j = text.index('}  // namespace fnv_00eb1d20', i)
    body = text[text.index('float NiSqrDistance_Compute_00eb1d20(', i):j]
    body = edit(body, 'float NiSqrDistance_Compute_00eb1d20(', 'float __cdecl FnvCollision::SegmentTriangle(')
    body = edit(body, 'NiSqrDistance_Compute(', 'SegmentSegment(', 30)
    body = edit(body, 'GetSquaredDistanceToTriangle(', 'PointTriangle(', 16)
    body = edit(body, 'DAT_0101dae8', 'static_cast<double>(1.0e-5f)')
    for before, after in (('OriginDirectionPair', 'NiSegment'), ('Triangle3D', 'Triangle'),
                          ('.m_kStartPoint', '.origin'), ('.m_kLightVector', '.direction'),
                          ('.m_kPoint1', '.edge0'), ('.m_kPoint2', '.edge1')):
        body = body.replace(before, after)
    return text[:i] + '// EB1D20\n' + body + text[j + len('}  // namespace fnv_00eb1d20'):]


def distances(text):
    # Two unrelated Segment3 declarations coexist in this unit. Only
    # the one used by EAF1F0 describes the point projection below.
    i = text.index('struct Segment3\n{\n    LocalVector3 Origin;')
    j = text.index('namespace fnv_00eb3230 {', i)
    assert text[i:j].count('// @fnv ') == 1 and '// @fnv 0x00eaf1f0' in text[i:j]
    text = text[:i] + HEADER + '''
// EAF1F0. Check the lower endpoint before dividing, including zero length.
float __cdecl FnvCollision::PointSegment(const NiPoint3& point, const NiSegment& seg, float& t)
{
    NiPoint3 delta = point - seg.origin;
    t = seg.direction.Dot(delta);
    if (t <= 0.0f)
        t = 0.0f;
    else
    {
        const float len2 = seg.direction.Dot(seg.direction);
        if (t >= len2)
        {
            t = 1.0f;
            delta = delta - seg.direction;
        }
        else
        {
            t /= len2;
            delta = delta - seg.direction * t;
        }
    }
    return delta.Dot(delta);
}

''' + text[j:]
    text = block(text, 'class OriginDirectionPair\n', '// @fnv 0x00eaff20', '')
    text = edit(text, 'float __cdecl DistanceSquaredToSegment(const NiPoint3&, const OriginDirectionPair&, float&);', '')
    # Preserve both distance solvers; EB1D20 below uses triangle, not
    # parallelogram coordinates. Do not change its private type here.
    for old, new in (('00eaff20', 'SegmentParallelogram'), ('00eb6150', 'PointParallelogram')):
        begin = 'float __cdecl NiSqrDistance_Compute_' + old + '('
        i = text.index(begin + 'const ', text.index('// @fnv 0x' + old))
        j = text.index('\n}', i) + 2
        body = edit(text[i:j], begin, 'float __cdecl FnvCollision::' + new + '(')
        for before, after in (
                ('OriginDirectionPair', 'NiSegment'), ('TrianglePointSet', 'Parallelogram'),
                ('.m_kStartPoint', '.origin'), ('.m_kLightVector', '.direction'),
                ('.m_kPoint1', '.edge0'), ('.m_kPoint2', '.edge1'), ('.Origin()', '.origin'),
                ('NiSqrDistance_Compute(', 'SegmentSegment('),
                ('NiSqrDistance_Compute_00eb6150(', 'PointParallelogram('),
                ('DistanceSquaredToSegment(', 'PointSegment(')):
            body = body.replace(before, after)
        text = text[:i] + body + text[j:]
    return text


def triangle_sphere(text):
    text = block(text, 'struct Triangle3\n', 'inline NiPoint3 NiPoint3::operator*(float s)', '')
    text = block(text, 'float NiSqrDistance_Compute_00eb1d20(const Segment3&',
                 '#include "fnv_win32_sphere_volume.inl"', '#include "fnv_win32_sphere_triangle.inl"\n')
    text = edit(text, 'float __cdecl GetSquaredDistanceToTriangle(LocalPt3 const&, Triangle const&, float&, float&);',
                '''static NiPoint3 SphereContactPoint(const LocalPt3& p)
{
    NiPoint3 point;
    point.x = p.x; point.y = p.y; point.z = p.z;
    return point;
}''')
    text = edit(text, 'GetSquaredDistanceToTriangle(query.c, query.k, query.k.b, query.k.q)',
                '''FnvCollision::PointTriangle(SphereContactPoint(query.c),
        {SphereContactPoint(query.k.origin), SphereContactPoint(query.k.edge0), SphereContactPoint(query.k.edge1)},
        query.k.b, query.k.q)''')
    i = text.index('float __cdecl GetSquaredDistanceToTriangle(const NiPoint3& first')
    j = text.index('\n}', i) + 2
    body = '''float __cdecl FnvCollision::PointTriangle(const NiPoint3& first, const Triangle& second,
                                           float& s, float& t)
''' + text[text.index('{\n', i):j]
    body = body.replace('*s', 's').replace('*t', 't')
    body = body.replace('second.m_kStartPoint', 'second.origin')
    body = body.replace('second.m_kPoint1', 'second.edge0').replace('second.m_kPoint2', 'second.edge1')
    return text[:i] + body + text[j:]


def triangle_capsule(text):
    # The distance helpers use the full 24-byte segment at +20, not
    # just the origin. Keep the contact query's extra fields separate.
    i = text.index('struct CenterPoint\n')
    j = text.index('inline float magnitude(', i)
    assert text[i:j].count('// @fnv ') == 1 and '// @fnv 0x00e9f8c0' in text[i:j]
    text = text[:i] + text[j:]
    text = edit(text, '#include "fnv_win32_capsule_pairs.inl"',
                '#include "fnv_win32_capsule_pairs.inl"\n#include "fnv_win32_capsule_triangle.inl"')
    text = block(text, '__declspec(noalias) float __cdecl NiSqrDistance_Compute_00eb1d20(',
                 '__declspec(noinline) NiPoint3 __cdecl FUN_004a3760(', '')
    text = block(text, 'float separation = NiSqrDistance_Compute_00eb1d20(', 'collisionData.radiusSquared;\n    if (separation',
                 '''float separation = FnvCollision::SegmentTriangle(
        {collisionData.segment.p, collisionData.segment.d},
        {collisionData.triangle.p, collisionData.triangle.u, collisionData.triangle.v},
        collisionData.segmentParameter, collisionData.triangleU, collisionData.triangleV) -
                       ''')
    text = edit(text, '__declspec(noalias) void __fastcall NormalizeCapsuleVector(NiPoint3* vector);\n', '')
    return edit(text, 'NormalizeCapsuleVector(&normal);', 'normal.Unitize();')


def collision_distances(text, path):
    if path == COLLISION + 'niboxbv.cpp':
        return box_contact(box_projection(text))
    if path == COLLISION + 'niboxcapsuleintersector.cpp':
        return box_query(text, True)
    if path == COLLISION + 'niboxsphereintersector.cpp':
        return box_query(text, False)
    if path == COLLISION + 'nispheretriintersector.cpp':
        text = block(text, 'struct FloatMatrix3\n', 'struct StoredPosition\n', HEADER)
        text = block(text, 'extern "C" double DAT_01012070;', 'struct CollisionGeometry\n', '')
        text = edit(text, 'FloatMatrix3 ', 'FnvCollision::Triangle ', 2)
        text = edit(text, 'int param64, param68;', 'float param64, param68;')
        for n, axis in enumerate('xyz'):
            text = edit(text, f'adjustedBasis.m0{n}', f'adjustedBasis.origin.{axis}', 2)
        text = edit(text, 'GetSquaredDistanceToTriangle(&offsetPoint, &adjustedBasis, &param64, &param68)',
                    'FnvCollision::PointTriangle(offsetPoint, adjustedBasis, param64, param68)')
        text = edit(text, 'DAT_01012070);', '1.0);')
        return text + '\nstatic_assert(offsetof(CollisionGeometry, param64) == 0x64);\n'
    if path == COLLISION + 'nicapsuletriintersector.cpp':
        text = block(text, 'extern double DAT_01012070;', 'struct Source856\n', HEADER)
        text = block(text, 'struct Frame856\n', 'class Native856\n', '')
        text = edit(text, 'CapsuleAxis pair', 'NiSegment pair', 2)
        text = edit(text, 'Triple856 ', 'FnvCollision::Triangle ', 2)
        text = edit(text, '.points[0] +=', '.origin +=', 2)
        text = edit(text, 'NiSqrDistance_Compute_00eb1d20(pair.points, localTriple.points, &time, &p, &q)',
                    'FnvCollision::SegmentTriangle(pair, localTriple, time, p, q)')
        text = edit(text, 'DAT_01012070);', '1.0);')
        return text + '\nstatic_assert(offsetof(Source856, pair) == 0x20 && offsetof(Native856, p) == 0x64);\n'
    if path == COLLISION + 'nispherebv.cpp':
        return triangle_sphere(text)
    if path == COLLISION + 'nicapsulebv.cpp':
        return triangle_capsule(text)
    if path == 'src/staging/blk_00ea0000_o2.cpp':
        return box_solvers(triangle_solvers(text))
    if path == OWNER:
        for slot, old, new in ((12, 'SweepSphereAgainstCapsule', 'CapsuleSphere'),
                               (14, 'IsCapsuleSweptHit', 'CapsuleCapsule')):
            text = edit(text, f'void __cdecl {old}();\n', '')
            text = edit(text, f'a[{slot}] = {old};',
                        f'a[{slot}] = reinterpret_cast<PFN>(FnvCollision::{new});')
    elif path == COLLISION + 'nicapsulecapsuleintersector.cpp':
        text = block(text, 'struct S_00eaee50_Line\n', 'struct S_00eaee50_Shape\n', HEADER)
        text = block(text, 'float NiSqrDistance_Compute(const S_00eaee50_Line&', 'struct S_00eaee50\n', '')
        text = edit(text, 'S_00eaee50_Line', 'NiSegment', 4)
        text = edit(text, '.m_kStartPoint', '.origin', 2)
        text = edit(text, 'NiSqrDistance_Compute(kA, kB, &m_fParamA, &m_fParamB)',
                    'FnvCollision::SegmentSegment(kA, kB, m_fParamA, m_fParamB)')
    elif path == COLLISION + 'nicapsulesphereintersector.cpp':
        text = block(text, 'struct OriginDirectionPair\n', 'struct S_00eaea50_Capsule\n', HEADER)
        text = block(text, 'float __cdecl DistanceSquaredToSegment(', 'struct S_00eaea50\n', '')
        text = edit(text, 'OriginDirectionPair ', 'NiSegment ', 2)
        text = edit(text, 'SegmentMethods : OriginDirectionPair', 'SegmentMethods : NiSegment')
        text = edit(text, 'kSeg.m_kStartPoint', 'kSeg.origin')
        text = edit(text, 'DistanceSquaredToSegment(kSphereCenter, kSeg, m_fParam)',
                    'FnvCollision::PointSegment(kSphereCenter, kSeg, m_fParam)')
    return text
