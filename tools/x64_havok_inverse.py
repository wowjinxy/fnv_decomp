"""Win32: use the shared vector methods for the two inverse operations."""

VECTOR = 'src/havok/common/base/math/vector/hkvector4.cpp'
INNER = 'src/staging/blk_004a0000_o2_od_oy_noo2_variant.cpp'
OUTER = 'src/staging/blk_004a0000_od.cpp'
HINGE = 'src/havok/physics/dynamics/constraint/bilateral/hinge/hkphingeconstraintdata.cpp'
CHAIN = 'src/havok/physics/utilities/constraint/chain/hkpconstraintchainutil.cpp'


def port_havok_inverse(source, path):
    def replace(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'Review inverse transform in {path}: {old}')
        source = source.replace(old, new)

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
