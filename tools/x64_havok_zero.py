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


def port_havok_zero(source, path):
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
    if '} __m128, LocalM128;\n' in source:
        return source.replace('} __m128, LocalM128;\n', '} __m128, LocalM128;\n' + header, 1)
    return header + source
