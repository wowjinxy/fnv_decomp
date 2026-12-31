"""Win32 E9F620/E9F760: native segment inputs and closest-point outputs."""
from x86_doors import block, edit
from x86_collision_tables import COLLISION, OWNER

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


def collision_distances(text, path):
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
