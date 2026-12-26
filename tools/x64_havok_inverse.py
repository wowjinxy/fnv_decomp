"""Win32: use the shared vector methods for the two inverse operations."""

VECTOR = 'src/havok/common/base/math/vector/hkvector4.cpp'
INNER = 'src/staging/blk_004a0000_o2_od_oy_noo2_variant.cpp'
OUTER = 'src/staging/blk_004a0000_od.cpp'
HINGE = 'src/havok/physics/dynamics/constraint/bilateral/hinge/hkphingeconstraintdata.cpp'
CHAIN = 'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil.cpp'
SOLVER = 'src/staging/blk_00d60000_o2_gs_nogs_variant_rtm_variant.cpp'
ARROW = 'src/fallout/ai/arrowprojectile_o2_variant_od_oy_noo2_variant.cpp'
SPHERE = 'src/havok/physics/collide/agent/convexagent/spherebox/hkpsphereboxagent_gs_nogs_variant.cpp'
TRIANGLE = 'src/havok/physics/collide/shape/convex/triangle/hkptriangleshape.cpp'
RAY = 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp'
GSK = 'src/havok/common/internal/collide/gsk/hkgsk_rtm_variant.cpp'
CONTINUOUS = 'src/havok/physics/internal/collide/gjk/continuous/hkpcontinuousgsk.cpp'
MOVEMENT = 'src/staging/blk_00d60000_od_o2_nood_variant.cpp'
COLLIDE = 'src/havok/physics/collide/'
BILATERAL = 'src/havok/physics/dynamics/constraint/bilateral/'
MULTIRAY = COLLIDE + 'agent/miscagent/multirayconvex/hkpmultirayconvexagent_rtm_variant.cpp'
WORLD = COLLIDE + 'query/castutil/hkpworldraycaster.cpp'
PLANE = BILATERAL + 'pointtoplane/hkppointtoplaneconstraintdata.cpp'
PROJECTILE = 'src/fallout/ai/combat/projectile_o2_variant_od_oy_noo2_variant.cpp'
GRAVITY = 'src/havok/physics/utilities/weapons/hkpgravitygun.cpp'
INVERSE_CALLS = {
    WORLD: 2,
    COLLIDE + 'agent/convexagent/spherebox/hkpsphereboxagent_rtm_variant.cpp': 3,
    BILATERAL + 'limitedhinge/hkplimitedhingeconstraintdata.cpp': 2,
    BILATERAL + 'prismatic/hkpprismaticconstraintdata.cpp': 2,
    BILATERAL + 'ragdoll/hkpragdollconstraintdata.cpp': 2,
}


def port_havok_inverse(source, path):
    def replace(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review inverse transform in {path}: {old}')
        source = source.replace(old, new)

    # D37010 and CBF710 emitted incompatible COMDATs with the same name.
    # Keep D37010's forward math private; all other callers use the inverse.
    if path == MULTIRAY:
        start = source.index('inline void hkVector4::SetTransformedPosition(')
        body = source.index('_mm_add_ps(', start)
        end = source.index('\n}', body)
        point = source.index('static LocalM128 point(', end)
        return (source[:start] + 'static LocalM128 point(const hkTransform& transform, LocalM128 v)\n'
                '{\n    return ' + source[body:end] + source[source.index('\n}', point):])
    if path in INVERSE_CALLS:
        if path == WORLD:
            start = source.index('__forceinline void hkVector4::SetTransformedPosition(')
            source = source[:start] + source[source.index('\n}', start) + 2:]
        if source.count('.SetTransformedPosition(') != INVERSE_CALLS[path]:
            raise ValueError('Review inverse position calls in ' + path)
        return source.replace('.SetTransformedPosition(', '.hkVector4_setTransformedInversePos(')
    if path == PLANE:
        replace('// @fnv 0x00d847c0', '''static_assert(sizeof(Trans_d847c0) == 64);
static_assert(offsetof(PointToPlane_d847c0, m_50) == 0x50);
static_assert(offsetof(PointToPlane_d847c0, m_60) == 0x60);
static_assert(offsetof(PointToPlane_d847c0, m_90) == 0x90);
static_assert(offsetof(PointToPlane_d847c0, m_a2) == 0xa2);
// @fnv 0x00d847c0''')
        for slot, body in (('m_50', 'bodyA'), ('m_90', 'bodyB')):
            replace(f'{slot}.SetTransformedPosition({body}, pivot);',
                    f'FnvHavok::inversePosition(&{slot}, &{body}, &pivot);')
        replace('static_cast<Out_d847c0&>(rot.getColumn(n)).setRotatedInverseDir(bodyB.m_rotation, normal);',
                'FnvHavok::inverseDirection(&rot.getColumn(n), &bodyB.m_rotation, &normal);')
    if path == PROJECTILE:
        for end in ('Min', 'Max'):
            replace(f'kAabb.m_k{end}.SetTransformedPosition((const hkTransform&)kXform, *(const hkVector4*)apPickData->Get{end}());',
                    f'static_assert(sizeof(kXform) == 64 && sizeof(kAabb.m_k{end}) == 16);\n'
                    f'                FnvHavok::inversePosition(&kAabb.m_k{end}, &kXform, apPickData->Get{end}());')
    if path == GRAVITY:
        replace('posInView.SetTransformedPosition(reinterpret_cast<const hkTransform&>(viewTransform), vCenterOfMass);',
                '''static_assert(sizeof(GGTransform) == 64 && offsetof(GGTransform, m_vTranslation) == 48);
                FnvHavok::inversePosition(&posInView, &viewTransform, &vCenterOfMass);''')
    if path in (PLANE, PROJECTILE, GRAVITY):
        return '#include "fnv_win32_inverse.h"\n#include <cstddef>\n' + source
    if path == SOLVER:
        # D6C080 reads the complete core matrix, not a single column.
        ns = source.index('namespace fnv_00d6c080 {')
        start = source.index('struct FUN_004b4ab0_Class\n', ns)
        end = source.index('static LocalM128 cross4(', start)
        source = source[:ns] + '#include "hkpVelocityAccumulator.h"\n' + source[ns:start] + '''
using Obj4 = hkpVelocityAccumulator;
static_assert(sizeof(Obj4) == 0x80 && sizeof(F4) == 16);
static_assert(offsetof(Obj4, m_vAngularVelocity) == 0x20);
static_assert(offsetof(Obj4, m_vCenterOfMass) == 0x40);
static_assert(offsetof(Obj4, m_scratch1) == 0x50 && offsetof(Obj4, m_scratch3) == 0x70);

''' + source[end:]
        replace('struct F4\n{', 'struct alignas(16) F4\n{')
        for number, obj in enumerate(('firstObject', 'secondObject'), 1):
            replace(f'_mm_load_ps(&{obj}->u40.x)', f'{obj}->m_vCenterOfMass.m_vComponents')
            replace(f'FUN_004b4ab0_Class r{number};', f'LocalM128 r{number};')
            replace(f'r{number}.hkVector4_setRotatedInverseDir((int)&{obj}->u50, (int)&{obj}->u20);',
                    f'FnvHavok::inverseDirection(&r{number}, &{obj}->m_scratch1, &{obj}->m_vAngularVelocity);')
            replace(f'cross4(d{number}, r{number}.m)', f'cross4(d{number}, r{number})')
    elif path == GSK:
        replace('dirNeg.hkVector4_setRotatedInverseDir(input.m_kTransform.getRotation(), dirNeg);',
                '''static_assert(sizeof(dirNeg) == 16 && sizeof(Rot) == 48);
    FnvHavok::inverseDirection(&dirNeg, &input.m_kTransform.getRotation(), &dirNeg);''')
    elif path == CONTINUOUS:
        replace('((Vec4*)&out->unke0)->hkVector4_setRotatedInverseDir(*(const Rot*)out, *(const Vec4*)&a->unk50);',
                '''static_assert(offsetof(S_00db4b50_Out, unke0) == 0xe0 && sizeof(*out) >= 0xf0);
    static_assert(offsetof(S_00db4b50_A, unk50) == 0x50 && sizeof(*a) >= 0x60);
    FnvHavok::inverseDirection(&out->unke0, out, &a->unk50);''')
    elif path == MOVEMENT:
        replace('workspace.position.hkVector4_setRotatedInverseDir(reinterpret_cast<const Rot&>(workspace.basis), workspace.position);',
                '''static_assert(sizeof(workspace.position) == 16 && sizeof(workspace.basis) == 48);
        FnvHavok::inverseDirection(&workspace.position, &workspace.basis, &workspace.position);''')
    elif path == ARROW:
        for i, v in enumerate(('va', 'vb')):
            replace(f'oc.m{i}.hkVector4_setTransformedInversePos(&oe, &{v});',
                    f'FnvHavok::inversePosition(&oc.m{i}, &oe, &{v});')
        replace('    CSub m0;', '    static_assert(sizeof(CSub) == 16 && sizeof(EObj) == 64);\n    CSub m0;')
    elif path == SPHERE:
        replace('centerInB.hkVector4_setTransformedInversePos(b->m_pMotionState, posA);',
                '''static_assert(offsetof(S_00d3c440_Body, m_pMotionState) == 8);
    static_assert(offsetof(S_00d3c440_Transform, m_vTranslation) == 48 && sizeof(centerInB) == 16);
    FnvHavok::inversePosition(&centerInB, b->m_pMotionState, posA);''')
    elif path == TRIANGLE:
        replace('localPosition.hkVector4_setTransformedInversePos(thisObjTransform, contactPointWs);',
                '''static_assert(sizeof(localPosition) == 16);
            FnvHavok::inversePosition(&localPosition, thisObjTransform, contactPointWs);''')
    elif path == RAY:
        replace('    RayVecC from, to;', '''    static_assert(sizeof(RayVecC) == 16 && sizeof(TransformC) == 64);
    static_assert(offsetof(BodyC, worldTransform) == 0xf0);
    RayVecC from, to;''')
        for side in ('from', 'to'):
            replace(f'input.{side}.hkVector4_setTransformedInversePos(&b->worldTransform, &ray{side.title()}.value);',
                    f'FnvHavok::inversePosition(&input.{side}, &b->worldTransform, &ray{side.title()}.value);')
    if path in (SOLVER, GSK, CONTINUOUS, MOVEMENT, ARROW, SPHERE, TRIANGLE, RAY):
        return '#include "fnv_win32_inverse.h"\n#include <cstddef>\n' + source
    if path == HINGE:
        marker = '// @fnv 0x00cbe240'
        replace(marker, '''static_assert(offsetof(hkpHingeConstraintData, m_atoms) == 0x10);
static_assert(offsetof(fnv_00cbe240::hkpSetLocalTransformsAtom, m_kRotationA) == 0x10);
static_assert(offsetof(fnv_00cbe240::hkpSetLocalTransformsAtom, m_kTranslationA) == 0x40);
static_assert(offsetof(fnv_00cbe240::hkpSetLocalTransformsAtom, m_kRotationB) == 0x50);
static_assert(offsetof(fnv_00cbe240::hkpSetLocalTransformsAtom, m_kTranslationB) == 0x80);
''' + marker)
        for side in ('A', 'B'):
            for i, axis in enumerate(('axle', 'perpToAxle1', 'perpToAxle2')):
                slot = f't.m_kRotation{side}[{i}]'
                replace(f'{slot}.hkVector4_setRotatedInverseDir(body{side}Transform.m_rotation, {axis});',
                        f'FnvHavok::inverseDirection(&{slot}, &body{side}Transform, &{axis});')
            replace(f't.m_kTranslation{side}.hkVector4_setTransformedInversePos(body{side}Transform, pivot);',
                    f'FnvHavok::inversePosition(&t.m_kTranslation{side}, &body{side}Transform, &pivot);')
        return '#include "fnv_win32_inverse.h"\n#include <cstddef>\n' + source
    if path == CHAIN:
        # E5B3A0/E5B440 pass two adjacent output vectors and the transform
        # at +F0. Do not construct the empty global FUN_00c7f690_cls.
        replace('    XfOut_cls outs[2];', '    XfOut_cls outs[2];\n    static_assert(sizeof(outs) == 32);')
        replace('    } points;\n    points.first.hkVector4_setTransformedInversePos',
                '    } points;\n    static_assert(sizeof(points) == 32);\n    points.first.hkVector4_setTransformedInversePos')
        for i, side in enumerate(('first', 'second')):
            suffix = 'hkVector4_setTransformedInversePos((const __m128*)'
            replace(f'((FUN_00c7f690_cls*)&outs[{i}])->{suffix}(p{i+1} + 0xf0), pivotWs);',
                    f'FnvHavok::inversePosition(&outs[{i}], p{i+1} + 0xf0, pivotWs);')
            replace(f'points.{side}.{suffix}(e{i+1} + 0xf0), pivotWs);',
                    f'FnvHavok::inversePosition(&points.{side}, e{i+1} + 0xf0, pivotWs);')
        return '#include "fnv_win32_inverse.h"\n' + source
    if path == VECTOR:
        start = source.index('struct S_00c7f690_V\n')
        end = source.index('#include "fnv_native_havok_rotate.inl"', start)
        assert source[start:end].count('// @fnv ') == 1
        return source[:start] + '#include "fnv_win32_inverse.inl"\n' + source[end:] + '''
static_assert(sizeof(CastVector) == 16 && sizeof(QueryVector) == 16);
static_assert(sizeof(Mat16) == 64 && offsetof(Geometry, transform) == 8);

void CastVector::hkVector4_setTransformedInversePos(void* t, const CastVector* v) {
    FnvHavok::inversePosition(this, t, v);
}
void QueryVector::hkVector4_setTransformedInversePos(const Mat16* t, const QueryVector* v) {
    FnvHavok::inversePosition(this, t, v);
}
'''
    # Both old fragments have incompatible receiver definitions. The real
    # VectorR2 in D60000 keeps its own already-correct inline implementation.
    if path in (INNER, OUTER):
        if path == INNER:
            start = source.index('struct FUN_004b4cf0_shell\n')
            method = 'void FUN_004b4ab0_Class::hkVector4__setRotatedInverseDir('
        else:
            start = source.index('struct FUN_004b4ab0_Class\n')
            method = 'void __thiscall FUN_004b4ab0_Class::hkVector4_setRotatedInverseDir('
        end = source.index('\n}', source.index(method, start)) + 2
        if source[start:end].count('// @fnv ') != 1:
            raise ValueError('Unexpected inverse vector fragment in ' + path)
        source = source[:start] + source[end:]
    return source
