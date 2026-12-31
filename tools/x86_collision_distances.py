"""Win32 E9F620/E9F760: native segment inputs and closest-point outputs."""
from x86_doors import block, edit
from x86_collision_tables import COLLISION, OWNER
from x86_collision_boxes import box_contact, box_projection, box_queries, box_solvers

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
    text = block(text, 'struct Triangle\n', '#include <math.h>', '')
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
    i = text.index('extern float DAT_010141cc;')
    j = text.index('inline NiPoint3::NiPoint3(float X, float Y, float Z)', i)
    assert text[i:j].count('// @fnv ') == 2 and all(
        '// @fnv 0x' + addr in text[i:j] for addr in ('00e9f400', '00e9f510'))
    text = text[:i] + HEADER + text[j:]
    # The distance helpers use the full 24-byte segment at +20, not
    # just the origin. Keep the contact query's extra fields separate.
    i = text.index('struct CenterPoint\n')
    j = text.index('inline float magnitude(', i)
    assert text[i:j].count('// @fnv ') == 1 and '// @fnv 0x00e9f8c0' in text[i:j]
    text = text[:i] + text[j:]
    text = edit(text, '#include "fnv_win32_capsule_pairs.inl"',
                '#include "fnv_win32_capsule_pairs.inl"\n#include "fnv_win32_capsule_triangle.inl"')
    return cut_tail(text, 'namespace fnv_00e9fdc0 {', ['00e9fdc0'], '')


def cut_tail(text, start, addresses, replacement):
    """Replace only the named matching routines, never a new adjacent function."""
    import re
    head, tail = text.split(start)
    if sorted(re.findall(r'// @fnv 0x([0-9a-f]{8})', tail)) != addresses:
        raise ValueError(f'Unexpected intersector range: {start}')
    return head + replacement


def intersector_constructors(text):
    text = block(text, 'struct Isect\n{\n    void SetVtbl();', 'struct S_00eae9e0_P1\n', '')
    text = block(text, 'struct S_00eae9e0_P1\n', 'struct FNVVectorParameter\n',
                 '#include "fnv_win32_capsule_queries.inl"\n')
    text = block(text, 'struct FNVVectorParameter\n', 'struct BoxVec3\n',
                 '#include "fnv_win32_box_queries.inl"\n')
    text = block(text, 'extern int DAT_010f1abc;', '// @fnv 0x00eaff20', '')
    text = block(text, 'struct S_00eb5e30_Obj\n', 'struct FUN_00aa4060_Class\n',
                 '#include "fnv_win32_triangle_intersectors.inl"\n')
    text = block(text, 'namespace fnv_00eae6d0 {', '}  // namespace fnv_00eae6d0', '')
    text = edit(text, '}  // namespace fnv_00eae6d0', '')
    return cut_tail(text, 'namespace fltmax_eb3750 {', ['00eb3750'], '')


def collision_distances(text, path):
    if path == COLLISION + 'niboxbv.cpp':
        return box_queries(box_contact(box_projection(text)))
    if path == COLLISION + 'niboxcapsuleintersector.cpp':
        return cut_tail(text, 'struct Struct60\n', ['00eb38f0', '00eb3a00'],
                        '#include "fnv_win32_box_capsule.inl"\n')
    if path == COLLISION + 'niboxsphereintersector.cpp':
        return cut_tail(text, 'struct Blk15\n', ['00eb3ca0', '00eb3d90'],
                        '#include "fnv_win32_box_sphere.inl"\n')
    if path == COLLISION + 'niintersector.cpp':
        # Keep the old SpawnedBase provider separate: unrelated modules
        # still import its default constructor. No native query uses it.
        text = block(text, 'struct VTableObject\n', 'static const float g_fltDefault', '')
        return cut_tail(text, 'struct FnvCpu_FUN_00eae6f0_CpuObject\n',
                        ['00eae6f0', '00eae700', '00eae710', '00eae770', '00eae7a0'],
                        '#include "fnv_win32_intersector.inl"\n')
    if path == COLLISION + 'nitrigon.cpp':
        return cut_tail(text, 'struct EB3830Point3\n', ['00eb3830'], '''
#include "fnv_win32_triangle_contact.h"

// EB3830
NiPoint3 FnvCollision::Triangle::Normal() const
{
    NiPoint3 normal = TriangleCross(*this);
    normal.Unitize();
    return normal;
}
''')
    if path == COLLISION + 'nispheretriintersector.cpp':
        return cut_tail(text, 'struct FloatMatrix3\n', ['00eb5bf0'], '''
#include "fnv_win32_intersector.h"

// EB5BF0
float FnvCollision::SphereTriangle::Evaluate(const NiPoint3& a, const NiPoint3& b, float t)
{
    const auto& s = static_cast<const NiSphereBV*>(volume)->m_kSphere;
    NiPoint3 center(s.m_kCenter, s.y, s.z);
    center += a * t;
    Triangle face = triangle;
    face.origin += b * t;
    return float(double(PointTriangle(center, face, u, v)) * invRadiusSquared - 1.0);
}
''')
    if path == COLLISION + 'nicapsuletriintersector.cpp':
        return cut_tail(text, 'inline void AccumulateContactPoint(', ['00eb3640', '00eb5ce0'],
                        '#include "fnv_win32_triangle_finish.inl"\n')
    if path == COLLISION + 'nispherebv.cpp':
        return triangle_sphere(text)
    if path == COLLISION + 'nicapsulebv.cpp':
        return triangle_capsule(text)
    if path == 'src/staging/blk_00ea0000_o2.cpp':
        return intersector_constructors(box_solvers(triangle_solvers(text)))
    if path == OWNER:
        for slot, old, new in ((12, 'SweepSphereAgainstCapsule', 'CapsuleSphere'),
                               (14, 'IsCapsuleSweptHit', 'CapsuleCapsule')):
            text = edit(text, f'void __cdecl {old}();\n', '')
            text = edit(text, f'a[{slot}] = {old};',
                        f'a[{slot}] = reinterpret_cast<PFN>(FnvCollision::{new});')
    elif path == COLLISION + 'nicapsulecapsuleintersector.cpp':
        return cut_tail(text, 'struct S_00eaee50_Line\n', ['00eaee50', '00eaef80'],
                        '#include "fnv_win32_capsule_capsule.inl"\n')
    elif path == COLLISION + 'nicapsulesphereintersector.cpp':
        return cut_tail(text, 'struct OriginDirectionPair\n', ['00eaea50', '00eaeb50'],
                        '#include "fnv_win32_capsule_sphere.inl"\n')
    elif path == COLLISION + 'nisegment.cpp':
        text = block(text, 'struct OriginDirectionPair\n', '// @fnv 0x00eb6090', HEADER)
        text = edit(text, 'OriginDirectionPair::NiSegment_GetPoint(float fS)', 'NiSegment::GetPoint(float fS) const')
        text = edit(text, 'm_kStartPoint.', 'origin.', 3)
        text = edit(text, 'm_kLightVector.', 'direction.', 3)
    return text
