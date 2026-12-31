"""Win32 native collision loaders, shape transforms and child ownership."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from x86_curve_owners import definition
from test_x86_pair_map import check
from x86_collision_pairs import DISPATCH
from x86_collision_stream import BOX, CAPSULE, COLLISION, SHAPES, SPHERE, UNION_UNITS
from x86_collision_tables import OWNER, READER
from x64_startup_crt import numeric_storage

HEADERS = ['include/NiBoundingVolume.h', 'include/NiSphereBV.h', 'include/NiUnionBV.h',
           'include/NiHalfSpaceBV.h', 'include/NiCapsuleBV.h', 'include/NiBoxBV.h']


def volumes():
    sphere = source(SPHERE)
    point = source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    plane = source('src/gamebryo2.2/corelibs/nimain/niplane.cpp')
    assert '#include "fnv_win32_sphere_volume.inl"' in sphere
    assert '#include "fnv_win32_volume_stream.inl"' in source(READER)
    return '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_sphere_init.h"',
        '#include "NiSphereBV.h"\n#include "NiTPrimitiveArray.h"',
        '#include "fnv_win32_collision_tables.inl"\n#include "fnv_win32_volume_stream.inl"',
        '#include "fnv_native_stream_bytes.h"\n#include "fnv_native_viewer_strings.inl"',
        '#include "NiViewerStrings.h"',
        method(source('tools/x64/fnv_native_niobject.inl'), 'void AppendViewerString('),
        next(line for line in point.splitlines() if line.startswith('const NiPoint3 NiPoint3::ZERO')),
        method(point, 'char* NiPoint3::GetViewerString_00a59af0('),
        method(source('tools/x64/fnv_win32_skin_points.inl'), 'void NiPoint3::LoadBinary('),
        method(plane, 'void NiSphere::LoadBinary('), method(plane, 'void NiSphere::SaveBinary('),
        sphere[sphere.index('class LocalPt3\n'):sphere.index('inline NiPoint3 NiPoint3::operator-')].replace(
            '#include "../../../../include/NiPoint3.h"', ''),
        '#include "fnv_win32_sphere_volume.inl"',
    ])


def halfspace():
    point = source('src/gamebryo2.2/corelibs/nimain/console/nipoint3.inl')
    plane = source('src/gamebryo2.2/corelibs/nimain/niplane.cpp')
    collider = source('src/gamebryo2.2/corelibs/niparticle/nipsyssphericalcollider.cpp')
    half = source(COLLISION + 'nihalfspacebv.cpp')
    crt = numeric_storage()
    assert '#include "fnv_win32_halfspace_volume.inl"' in half
    return '\n'.join([
        '#include <cmath>\n#include "NiHalfSpaceBV.h"',
        crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))],
        method(source('src/staging/blk_00440000_od.cpp'), 'float __cdecl NiSqrt_004579e0('),
        method(point, 'float NiPoint3::ComputeMagnitude() const'),
        method(point, 'float NiPoint3::GetLengthSquared()'),
        method(source('tools/x64/fnv_win32_skin_points.inl'), 'void NiPoint3::SaveBinary('),
        method(plane, 'NiPlane::NiPlane()'),
        method(collider, 'inline bool NiPlane::operator==('),
        half[half.index('void NiHalfSpaceBV::SetFromPlane('):half.index('struct V3\n')],
        '#include "fnv_win32_halfspace_volume.inl"',
    ])


def box_conversion():
    traversal = source(COLLISION + 'nicollisiontraversals.cpp')
    matrix = source('src/gamebryo2.2/corelibs/nimain/console/nimatrix3.cpp')
    return '\n'.join([
        traversal[traversal.index('__forceinline NiPoint3::NiPoint3('):
                  traversal.index('#include "NiBoxBV.h"')],
        method(matrix, 'bool NiMatrix3::Tridiagonal('),
        method(matrix, 'bool NiMatrix3::QLAlgorithm('),
        method(matrix, 'void NiMatrix3::EigenSolveSymmetric('),
        method(traversal, 'void NiBox::ComputeFromPoints('),
        method(traversal, 'NiBoundingVolume* __cdecl FnvCollision::ConvertToBox('),
    ])


def sphere_contact():
    dispatch = source(DISPATCH)
    sphere = source(SPHERE)
    unit = source('src/gamebryo2.2/corelibs/niparticle/nipsysgravityfieldmodifier_od_variant.cpp')
    slot, = (line for line in source(OWNER).splitlines() if 'b[0] =' in line and 'FindSphereSphere' in line)
    assert '#include "fnv_win32_sphere_contact.inl"' in sphere
    return '\n'.join([
        '#include "fnv_win32_collision_pairs.h"',
        method(unit, 'void NiPoint3::Unitize()'),
        '#include "fnv_win32_sphere_contact.inl"',
        dispatch[dispatch.index('using FUN_00e9c950_handler'):
                 dispatch.index('// Looks up a handler in DAT_0126fa98')],
        method(dispatch, 'bool __cdecl DispatchPairHandler('),
        'void installContact(FnvCollision::Callback* b) { using PFN = FnvCollision::Callback;',
        slot, 'FnvCollision::tables.find = b; }',
    ])


def half_contacts():
    from textwrap import dedent
    half, dispatch = source(COLLISION + 'nihalfspacebv.cpp'), source(DISPATCH)
    adapter = source('tools/x64/fnv_win32_collision_contacts.inl')
    adapter = dedent(adapter.split('{', 1)[1].rsplit('}', 1)[0])
    slots = [line for line in source(OWNER).splitlines()
             if any('PFN>(FnvCollision::FindHalf' + name in line
                    for name in ('Sphere', 'Capsule', 'Triangle'))]
    assert len(slots) == 3 and '#include "fnv_win32_half_contacts.inl"' in half
    return '\n'.join([
        method(dispatch, 'struct FUN_00e9ca50_Object {') + ';',
        'using FUN_00e9ca50_Entry = FnvCollision::TriFind*;',
        method(dispatch, 'bool __cdecl NiBoundingVolume_FindTriIntersect('),
        method(half, 'template <class Point>\ninline const Point& PlaneNormal('),
        half[half.index('struct BvPt\n'):half.index('struct Pt\n')],
        'namespace FnvCollision {', method(adapter, 'bool __cdecl FindHalfSphere('), '}',
        '#include "fnv_win32_half_contacts.inl"',
        'void installHalf(FnvCollision::Callback* b, FnvCollision::Callback* pTableD) {',
        'using PFN = FnvCollision::Callback;', *slots,
        'FnvCollision::tables.find = b; FnvCollision::tables.triangleFind = pTableD; }',
    ])


def capsule_pairs():
    dispatch = source(DISPATCH)
    cap, solver = source(CAPSULE), source(SHAPES)
    slots = [line for line in source(OWNER).splitlines() if 'PFN>(FnvCollision::Capsule' in line
             or 'PFN>(FnvCollision::FindCapsule' in line and 'b[' in line]
    assert len(slots) == 4 and '#include "fnv_win32_capsule_pairs.inl"' in cap
    for unit, name in [(solver, 'queries'), (source(COLLISION + 'nicapsulecapsuleintersector.cpp'), 'capsule'),
                       (source(COLLISION + 'nicapsulesphereintersector.cpp'), 'sphere')]:
        assert f'#include "fnv_win32_capsule_{name}.inl"' in unit
    return '\n'.join([
        '#include "fnv_win32_collision_distances.h"',
        dispatch[dispatch.index('typedef bool (__cdecl *FNV_CondFn_e9c8c0)'):
                 dispatch.index('// Looks up a function pointer in DAT_0126fa94')],
        method(dispatch, 'bool __cdecl NiBoundingVolume_TestIntersect('),
        'class FloatMatrix3;',
        method(solver, 'class LocalVector3\n') + ';',
        method(solver, 'static inline NiPoint3 AddPointCoordinates('),
        method(solver, 'inline NiPoint3 NiPoint3::operator+(const NiPoint3& pt) const'),
        method(solver, 'inline float NiPoint3::DotProduct(const NiPoint3& pt)\n'),
        method(solver, 'inline float NiPoint3::DotProduct(const NiPoint3& pt) const'),
        method(source('src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp'), 'NiPoint3 NiPoint3::Cross('),
        cap[cap.index('inline float magnitude('):cap.index('#include "fnv_win32_capsule_pairs.inl"')],
        method(solver, 'float __cdecl FnvCollision::PointSegment('),
        method(solver, 'float __cdecl FnvCollision::PointParallelogram('),
        method(solver, 'float __cdecl FnvCollision::SegmentParallelogram('),
        '#include "fnv_win32_capsule_pairs.inl"',
        method(source(COLLISION + 'nisegment.cpp'), 'NiPoint3 NiSegment::GetPoint('),
        '#include "fnv_win32_capsule_queries.inl"',
        '#include "fnv_win32_capsule_capsule.inl"',
        '#include "fnv_win32_capsule_sphere.inl"',
        'void installCapsulePairs(FnvCollision::Callback* a, FnvCollision::Callback* b) {',
        'using PFN = FnvCollision::Callback;', *slots,
        'FnvCollision::tables.test = a; FnvCollision::tables.find = b; }',
    ])


def box_sweeps():
    box, solver = source(BOX), source(SHAPES)
    cap = source(COLLISION + 'niboxcapsuleintersector.cpp')
    ball = source(COLLISION + 'niboxsphereintersector.cpp')
    slots = [l for l in source(OWNER).splitlines() if ('a[6] =' in l or 'a[8] =' in l) and '::Box' in l]
    finds = [l for l in source(OWNER).splitlines() if 'b[' in l and '::FindBox' in l]
    assert len(slots) == 2 and len(finds) == 3
    for unit, name in [(solver, 'queries'), (cap, 'capsule'), (ball, 'sphere'), (box, 'contacts')]:
        assert f'#include "fnv_win32_box_{name}.inl"' in unit
    return '\n'.join([
        method(solver, 'float __cdecl FnvCollision::PointBox('),
        solver[solver.index('static inline float& S00eb50f0_At'):solver.index('class PortPoint\n')],
        box[box.index('#include "fnv_win32_box_sweep.inl"'):box.index('\n#include <math.h>',
            box.index('#include "fnv_win32_box_sweep.inl"'))],
        '#include "fnv_win32_box_queries.inl"',
        '#include "fnv_win32_box_capsule.inl"',
        '#include "fnv_win32_box_sphere.inl"',
        '#include "fnv_win32_box_contacts.inl"',
        'void installBox(FnvCollision::Callback* a) { using PFN = FnvCollision::Callback;',
        *slots, 'FnvCollision::tables.test = a; }',
        '#include <float.h>',
        box[box.index('static NiPoint3 BoxDelta('):box.index('bool __cdecl FnvCollision::BoxBox(')],
        'void installBoxFind(FnvCollision::Callback* b) { using PFN = FnvCollision::Callback;',
        *finds, 'FnvCollision::tables.find = b; }',
    ])


def triangle_sweeps():
    dispatch, sphere, cap, solver = map(source, (DISPATCH, SPHERE, CAPSULE, SHAPES))
    slots = [line for line in source(OWNER).splitlines()
             if any(f'pTable{table}[{index}] =' in line for table in 'CD' for index in (0, 2))]
    assert len(slots) == 4
    for unit, name in [(sphere, 'sphere_triangle'), (cap, 'capsule_triangle'), (solver, 'triangle_sweep'),
                       (solver, 'triangle_intersectors'), (source(COLLISION + 'niintersector.cpp'), 'intersector'),
                       (source(COLLISION + 'nicapsuletriintersector.cpp'), 'triangle_finish')]:
        assert f'#include "fnv_win32_{name}.inl"' in unit
    ball_query = source(COLLISION + 'nispheretriintersector.cpp')
    triangle = source(COLLISION + 'nitrigon.cpp')
    return '\n'.join([
        '#include "fnv_win32_collision_triangles.h"',
        method(dispatch, 'struct DispatchObj_b4010 {') + ';',
        'using DispatchFn_b4010 = FnvCollision::TriTest*;',
        method(dispatch, 'bool __cdecl NiBoundingVolume_TestTriIntersect('),
        method(sphere, 'inline float NiPoint3::operator*(const NiPoint3& p) const'),
        method(sphere, 'inline float SquaredLength('),
        method(sphere, 'inline bool SpherePointsEqual('),
        method(sphere, 'inline bool SpherePointsDiffer('),
        method(solver, 'inline NiPoint3 NiPoint3::Sub('),
        method(solver, 'inline float NiPoint3::Length() const'),
        method(cap, 'inline NiPoint3 NiPoint3::operator-() const'),
        method(sphere, 'float __cdecl FnvCollision::PointTriangle('),
        method(solver, 'float __cdecl FnvCollision::SegmentTriangle('),
        '#include "fnv_win32_triangle_sweep.inl"',
        '#include "fnv_win32_capsule_triangle.inl"',
        '#include "fnv_win32_sphere_triangle.inl"',
        '#include "fnv_win32_intersector.inl"',
        '#include "fnv_win32_triangle_intersectors.inl"',
        method(triangle, 'NiPoint3 FnvCollision::Triangle::Normal() const'),
        method(ball_query, 'float FnvCollision::SphereTriangle::Evaluate('),
        '#include "fnv_win32_triangle_finish.inl"',
        'void installSweeps(FnvCollision::Callback* pTableC, FnvCollision::Callback* pTableD) {',
        'using PFN = FnvCollision::Callback;', *slots,
        'FnvCollision::tables.triangleTest = pTableC; FnvCollision::tables.triangleFind = pTableD; }',
    ])


def run():
    units = [source(COLLISION + name) for name in UNION_UNITS]
    units[0] = units[0][units[0].index('#include "NiUnionBV.h"'):]
    setup = [s for s in source(OWNER).splitlines() if 'tables.loaders[' in s
             and '= FnvCollision::Load' in s]
    assert len(setup) == 6
    setup.append(next(s for s in source(OWNER).splitlines() if 'tables.toBox = FnvCollision::ConvertToBox;' in s))
    shapes = []
    for path, unit in [(SHAPES, 'collision_shapes'), (CAPSULE, 'capsule_volume'),
                       (COLLISION + 'nibox.cpp', 'box_stream'), (BOX, 'box_volume')]:
        include = f'#include "fnv_win32_{unit}.inl"'
        assert include in source(path)
        shapes.append(include)
    check('collision_stream', '\n'.join([
        volumes(), halfspace(), *shapes, box_conversion(), sphere_contact(), capsule_pairs(), triangle_sweeps(),
        half_contacts(), box_sweeps(),
        '#include "NiUnionBV.h"',
        definition((ROOT / 'tools/x64/fnv_native_scene_stream.cpp').read_text(), 'NiTransform::NiTransform()'),
        'void install() {',
        *setup, '}', '#include "collision_stream_smoke.inl"',
    ]), HEADERS, native_allocator=True, companions=units)


if __name__ == '__main__':
    run()
