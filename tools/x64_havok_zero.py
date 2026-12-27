"""Use the existing Win32 SIMD storage only for verified 01267E30 reads."""

import re

# Number of single-float declarations in each reviewed compiler input.
_READERS = {
    'src/bshavok/bhkrigidbody_worker_decls.h': 1,
    'src/fallout/ai/actor_o2_variant.cpp': 1,
    'src/havok/animation/ragdoll/instance/hkaragdollinstance.cpp': 1,
    'src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils.cpp': 1,
    'src/havok/physics/collide/shape/deprecated/storagemesh/hkpstoragemeshshape.cpp': 1,
    'src/havok/physics/dynamics/constraint/bilateral/wheel/hkpwheelconstraintdata.cpp': 1,
    'src/havok/physics/dynamics/phantom/hkpphantom.cpp': 1,
    'src/havok/physics/internal/collide/gjk/penetration/hkpconvexpenetrationutil_rtm_variant.cpp': 1,
    'src/staging/blk_00c60000_o2.cpp': 5,
    'src/staging/blk_00c60000_od_o2_nood_variant.cpp': 1,
    'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp': 1,
    'src/staging/blk_00cc0000_o2.cpp': 2,
    'src/staging/blk_00cc0000_o2_rtm_variant.cpp': 2,
    'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp': 1,
    'src/staging/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp': 1,
    'src/havok/physics/dynamics/entity/util/hkpentityaabbutil_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': 0,
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/constraint/drawer/hkphingelimitsdrawer_ehsc_noehsc_variant_rtm_variant.cpp': 0,
    'src/staging/blk_00da0000_o2_gs_nogs_variant.cpp': 0,
    'src/staging/blk_00d80000_o2.cpp': 0,
    'src/staging/blk_00d80000_o2_gs_nogs_rtm_variant.cpp': 0,
    'src/staging/blk_00dc0000_o2.cpp': 0,
}


# Only the reviewed reads at 01267E30. Several units define their own
# 16-byte packet class; keep its methods and the lifetime of the global.
_VIEWS = {
    'src/fallout/ai/combat/explosion_o2_nood_variant.cpp': 'LiquidFour',
    'src/havok/common/internal/collide/tree/aabbtree/hkaabbtree.cpp': 'hkVector4',
    'src/havok/common/internal/collide/tree/aabbtree/hkaabbtree_gs_nogs_variant.cpp': 'hkVector4',
    'src/havok/common/internal/geometryprocessing/hkgeometryprocessing.cpp': 'GeometryQuad',
    'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpuworldraycastjob_gs_ehsc_nogs_noehsc_variant.cpp': '__m128',
    'src/havok/physics/collide/shape/compound/collection/list/hkplistshape.cpp': 'hkVector4q',
    'src/havok/physics/constraintsolver/solve/hkpsolver_gs_nogs_ctx_variant.cpp': 'HkVec4',
    'src/havok/physics/constraintsolver/solve/hkpsolver_rtm_variant.cpp': 'Step_Vector4',
    'src/havok/physics/dynamics/world/hkpworld_rtm_variant.cpp': 'Vec_c99210',
    'src/havok/physics/internal/collide/gjk/penetration/hkpconvexpenetrationutil_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': 'int',
    'src/havok/physics/utilities/visualdebugger/viewer/hkpshapedisplaybuilder_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': 'DisplayVectorCallLocal_00ddfd10',
    'src/havok/physics/utilities/weapons/hkpfirstpersongun.cpp': 'hkVector4q',
    'src/staging/blk_00c80000_o2_rtm_variant.cpp': 'VecLocal',
    'src/unmapped/bhkrigidbody.cpp': 'hkVector4',
    'src/havok/animation/animation/animation/util/hkatrackanalysis_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': '__m128',
    'src/havok/physics/collide/util/hkpcollidecapsuleutil.cpp': '__m128',
    'src/havok/physics/collide/util/hkpcollidetriangleutil_rtm_variant.cpp': '__m128',
    'src/havok/physics/collide/util/kdtree/mediator/hkpcollidablemediator_gs_ehsc_nogs_noehsc_variant.cpp': '__m128',
    'src/havok/physics/vehicle/hkpvehicleinstance.cpp': '__m128',
    'src/havok/physics/vehicle/hkpvehicleinstance_rtmfull_variant.cpp': '__m128',
    'src/staging/blk_00c80000_od_o2_nood_variant.cpp': '__m128',
    'src/staging/blk_00ca0000_o2.cpp': '__m128',
    'src/staging/blk_00ca0000_o2_rtm_variant.cpp': '__m128',
    'src/staging/blk_00e60000_od_o2_nood_variant.cpp': '__m128',
}


def _port_view(source, path, view):
    source = source.replace('extern const LocalM128 DAT_010ec7f0, DAT_01267e30;',
                            'extern const LocalM128 DAT_010ec7f0;')
    source = source.replace('extern __m128 DAT_01267e30, DAT_010c7170,', 'extern __m128 DAT_010c7170,')
    source = source.replace('extern DisplayVectorCallLocal_00ddfd10 DAT_01267e30, DAT_01017d10;',
                            'extern DisplayVectorCallLocal_00ddfd10 DAT_01017d10;')
    source = re.sub(r'extern (?:const )?(?:' + view + r'|LocalM128|hkQuadReal|float) DAT_01267e30;', '', source)
    if re.search(r'extern [^;\n]*\bDAT_01267e30\b', source):
        raise ValueError('Review Havok zero-vector declaration in ' + path)
    if path.endswith('/bhkrigidbody.cpp'):
        source = source.replace('extern hkVector4 g_zero;', '').replace('&g_zero;', '&DAT_01267e30;')
    if view == 'Vec_c99210':
        source = source.replace('DAT_01267e30.m_vComponents', 'DAT_01267e30')
    elif view not in ('__m128', 'int'):
        # Preserve borrowed references as well as aligned copies. In the
        # solver the declaration is local to getZero, not a global class.
        source = source.replace('DAT_01267e30', f'FnvHavok::zeroView<{view}>()')
    header = '#include "fnv_win32_havok_zero.h"\n'
    local = '} __m128, LocalM128;\n'
    if local in source and not path.endswith(('/hkgeometryprocessing.cpp', '/blk_00ca0000_o2_rtm_variant.cpp')):
        return source.replace(local, local + header, 1)
    return header + source


def port_havok_zero(source, path):
    if path in _VIEWS:
        return _port_view(source, path, _VIEWS[path])
    if path not in _READERS:
        return source
    scalar = r'extern (?:__declspec\(align\(16\)\) )?float DAT_01267e30;'
    source, count = re.subn(scalar, '', source)
    if count != _READERS[path]:
        raise ValueError(f'Unexpected zero-vector declarations in {path}')
    # These staging files have a second declaration with local linkage
    # or an alternate C spelling for the very same PC address.
    source = re.sub(r'extern "C" (?:__m128|LocalM128|unsigned int|float|GridVector|hkVector4) DAT_01267e30(?:\[4\])?;', '', source)
    source = source.replace('extern "C++" LocalM128 DAT_01267e30 __asm__("_DAT_01267e30");', '')
    source = source.replace('extern int DAT_01267e30;', '')
    if path.startswith(('src/staging/blk_00d80000_', 'src/staging/blk_00dc0000_')):
        # D84CA0 returns a byte view; D84D30 and DCD270 pass addresses
        # as void*. D97440/F0 and the KD-tree packet use the SIMD value.
        source = source.replace('extern char DAT_01267e30;', '')
        if path.endswith('/blk_00d80000_o2.cpp'):
            source = source.replace('return &DAT_01267e30;', 'return reinterpret_cast<char*>(&DAT_01267e30);')
    if re.search(r'extern [^;\n]*\bDAT_01267e30\b', source):
        raise ValueError(f'Unhandled linkage for the zero vector in {path}')
    if path.endswith('/hkpphantom.cpp'):
        # Retain the four named lanes, but use the same union tag as the
        # Win32 SIMD provider. A struct mangles differently under MSVC.
        local = 'typedef struct __declspec(intrin_type) __declspec(align(16)) {\n    float x, y, z, w;\n} __m128, LocalM128;'
        if source.count(local) != 1:
            raise ValueError('Unexpected phantom vector layout')
        source = source.replace(local, '''typedef union __declspec(intrin_type) __declspec(align(16)) {
    struct { float x, y, z, w; };
    float m128_f32[4];
} __m128, LocalM128;''')
    if path.endswith('hkpentityaabbutil_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'):
        source = source.replace('reinterpret_cast<const Vec4*>(DAT_01267e30)', 'reinterpret_cast<const Vec4*>(&DAT_01267e30)')
    if not count and 'return DAT_01267e30;' in source:
        view = 'GridVector' if 'GridVector::zero()' in source else 'hkVector4'
        source = source.replace('return DAT_01267e30;', f'return *reinterpret_cast<const {view}*>(&DAT_01267e30);')
    # The hinge, velocity, jump and scale interfaces take float pointers.
    for prefix in ('m_afPivot : ', '0x20) : ', '0x30) : ', 'const float* reference = ',
                   'bhkRigidBody_SetAngularVelocity_005617c0(', 'SimdC::_mm_load_ps('):
        source = source.replace(prefix + '&DAT_01267e30', prefix + 'DAT_01267e30.m128_f32')
    # Several variants define a private __m128 before the first use.
    header = '#include "fnv_win32_havok_zero.h"\n'
    if path.endswith('/blk_00dc0000_o2.cpp'):
        # DCD270 precedes the private SSE block for DD0FF0.
        return header + 'typedef __m128 LocalM128;\n' + source
    if path.endswith('/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp'):
        # The first private typedef belongs to SimdC. D6B510 reads
        # global storage via the CRT intrinsic view outside that namespace.
        return header + source
    if path.endswith('/blk_00cc0000_o2_rtm_variant.cpp'):
        # The pivot reads the global vector before the first private
        # SIMD typedef, which is inside namespace N (CD73E0).
        return header + source
    if '} __m128, LocalM128;\n' in source:
        return source.replace('} __m128, LocalM128;\n', '} __m128, LocalM128;\n' + header, 1)
    return header + source
