"""Win32: connect verified CB2FC0 matrix repair and 5611C0 quaternion callers."""
from x64_quaternion_matrix import ROTATION

QUAT = 'src/havok/common/base/math/quaternion/hkquaternion.cpp'
VECTOR = 'src/fallout_shared/tesobjectrefr_o2_variant_od_oy_noo2_variant.cpp'
BASE = 'src/fallout_shared/tesobjectrefr.cpp'
HINGE = 'blk_00c80000_od_o2_nood_variant.cpp'
MISSILE = 'missileprojectile_o2_variant_od_oy_noo2_variant.cpp'
VIEWER = 'tesobjectrefr_o2_nood_variant.cpp'
UNPACK = 'blk_00e40000_o2.cpp'
COPY = 'blk_00c60000_od_o2_gf_nood_variant.cpp'
LOCAL_VIEW = 'actor_o2_nood_variant_rtm_variant.cpp'
ACTOR = 'actor_o2_nood_variant.cpp'
DOT_COPIES = {
    'blk_00ce0000_o2_gs_nogs_variant_rtm_variant.cpp',
    'hkainterleaveduncompressedanimation_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
    'hkasplinecompressedanimationctor_gs_ehsc_nogs_noehsc_variant.cpp',
    'hkaragdollinstance_gs_ehsc_nogs_noehsc_variant.cpp',
    'hkprigidmotionutil_rtm_variant.cpp',
}
VARIANTS = {
    'blk_00c60000_od_o2_nood_variant.cpp',
    'blk_00c60000_od_o2_nood_variant_iso_variant.cpp',
    'blk_00c60000_od_o2_nood_variant_rtm_variant.cpp',
}
PACKETS = {
    'bhkcollisionobject_h_unit_o2_nood_variant_rtm_variant.cpp': ('forcedQ', 'nearQ', 'flaggedQ'),
    VECTOR.rsplit('/', 1)[1]: ('kValue',),
    'hkainterleaveduncompressedanimation_rtm_variant.cpp': ('quat',),
    'hkasplinecompressedanimationctor.cpp': ('t', 't'),
    'hkprigidmotionutil_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': ('previous',),
    'blk_00c60000_od_o2_nood_variant_rtm_variant.cpp': ('vector', 'mixed'),
    'blk_00c80000_o2_rtm_variant.cpp': ('blendedRotation',),
    'blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp': ('interpolated',),
    'blk_00d60000_o2_rtm_variant.cpp': ('result->rotation',),
    'bhkrigidbody_rtm_variant.cpp': ('quatDif', 'separate_v50'),
}


def port_quat_normalize(source, path):
    name = path.rsplit('/', 1)[-1]
    if (path not in (QUAT, VECTOR, BASE, ROTATION) and name not in DOT_COPIES
            and name not in VARIANTS and name not in PACKETS
            and name not in (COPY, ACTOR, LOCAL_VIEW, HINGE, MISSILE, VIEWER, UNPACK)):
        return source

    def sub(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review quaternion normalization in {path}: {old}')
        source = source.replace(old, new)

    if name in DOT_COPIES or name == COPY:
        # Keep the shared declarations; use the owners in TESObjectREFR.
        signature = ('inline void hkVector4::hkQuaternion_normalize()' if name == COPY
                     else 'hkSimdReal hkVector4::dot4(')
        start = source.rindex('\n', 0, source.index(signature)) + 1
        return source[:start] + source[source.index('\n}', start) + 2:]

    source = '#include "fnv_win32_quat_normalize.h"\n' + source
    if path == BASE:
        sub('extern void FNV2062_FourFloatVector_FUN_005611e0();', '')
        sub('((void (__thiscall *)(hkVector4*))FNV2062_FourFloatVector_FUN_005611e0)(this);',
            'FnvHavok::normalizeQuaternion(this);')
    if path == VECTOR:
        a = source.index('struct S005611e0_Vector\n')
        b = source.index('struct S00561240_Vector\n', a)
        source = '#include <cstring>\n' + source[:a] + source[b:]
        pos = source.index('typedef __m128 hkQuadReal;', a)
        source = source[:pos] + '''// @fnv 0x005611e0
void FnvHavok::normalizeQuaternion(void* packet) {
    hkVector4 v;
    std::memcpy(&v.m_vComponents, packet, 16);
    S00561240_Vector inv{v.lengthInverse4().getQuad()}, scale;
    inv.hkSimdReal_broadcast(&scale);
    const __m128 result = _mm_mul_ps(scale.m_vComponents, v.m_vComponents);
    std::memcpy(packet, &result, 16);
}

''' + source[pos:]
    if path == QUAT:
        # Discard the register-allocation stand-in, not the real CB2550 below it.
        a = source.index('class FUN_005611c0_t\n')
        b = source.index('#include <xmmintrin.h>', a)
        return source[:a] + '#include <cstring>\n' + source[b:] + '''
// @fnv 0x00cb2830
void FnvHavok::matrixQuaternion(void* output, const void* columns) {
    S00cb2550_Rot matrix;
    static_assert(sizeof(matrix) == 48);
    std::memcpy(&matrix, columns, sizeof(matrix));
    S00cb2550_Quat q;
    quaternionFromRotatation(&q, matrix);
    normalizePacket(q);
    std::memcpy(output, &q, sizeof(q));
}
'''
    if path == ROTATION:
        a = source.index('struct CB2FC0Object;\n')
        b = source.index('// @fnv 0x00cb2e30', a)
        return source[:a] + '''// @fnv 0x00cb2fc0
void FnvHavok::renormalizeRotation(void* columns) {
    alignas(16) float q[4];
    matrixQuaternion(q, columns);
    writeRotation(columns, q);
}

''' + source[b:] + '''
void hkRotation::Orthonormalize() throw() {
    FnvHavok::repairRotation(*this);
}
'''
    if name == HINGE:
        # C8BF50 uses consecutive slots at +10, +20, +30; three unrelated
        # stack locals cannot guarantee that layout.
        sub('    Vec4Tmp a;', '    Vec4Tmp columns[3];\n    Vec4Tmp& a = columns[0];')
        sub('    Vec4Tmp b;', '    Vec4Tmp& b = columns[1];')
        sub('    Vec4Tmp c;', '    Vec4Tmp& c = columns[2];')
        sub('a.hkRotation_renormalize();', 'FnvHavok::repairRotation(columns);')
        for side in ('source', 'target'):
            sub(side + 'Transform.hkRotation_renormalize();',
                f'FnvHavok::repairRotation({side}Storage);')
    if name == MISSILE:
        for slot in ('n690', 'n6d0'):
            sub(slot + '.FUN_006815c0()->hkRotation_renormalize();',
                f'FnvHavok::repairRotation({slot});')
    if name == VIEWER:
        sub('mat.hkRotation_renormalize();', 'FnvHavok::repairRotation(mat);')
    if name == ACTOR:
        sub('reinterpret_cast<C74Quaternion&>(out->m_rotation).hkQuaternion_normalize();',
            'FnvHavok::normalizePacket(out->m_rotation);')
    if name == LOCAL_VIEW:
        sub('((NormalizeView*)&q)->normalize_005611c0();', 'FnvHavok::normalizePacket(q);')
    if name == UNPACK:
        sub('((Q*)f)->hkQuaternion_normalize();', 'FnvHavok::normalizeQuaternion(f);')
    if name in VARIANTS:
        sub('rotation.normalize_005611c0();', 'FnvHavok::normalizePacket(rotation);')
    packets = PACKETS.get(name, ())
    for packet in dict.fromkeys(packets):
        sub(packet + '.hkQuaternion_normalize();',
            f'FnvHavok::normalizePacket({packet});', packets.count(packet))
    return source
