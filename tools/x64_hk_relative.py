"""Native x86 CB22F0 and CF1510 use the four-column transform ABI."""
from x64_vector_checks import BASE, TRANSFORM

SWEEP = BASE + 'swepttransform/hkswepttransformutil_gs_nogs_variant_rtm_variant.cpp'


def port_relative_transform(s, path):
    if path not in (TRANSFORM, SWEEP):
        return s
    if path == TRANSFORM:
        decl = '    void hkTransform_setMulInverseMul(const hkTransformCB22& kA, const hkTransformCB22& kB);'
        if s.count(decl) != 1:
            raise ValueError(path)
        s = s.replace(decl, '')
        start = s.index('void hkTransformCB22::hkTransform_setMulInverseMul(')
        end = s.index('\n}', start)
        s = s[:start] + '''void hkTransform::hkTransform_setMulInverseMul(const hkTransform& kA, const hkTransform& kB)
{
    static_assert(sizeof(hkTransform) == 0x40 && offsetof(hkTransform, m_vTranslation) == 0x30);
    static_assert(sizeof(hkMatrix3) == 0x30 && alignof(hkTransform) == 16);
    const auto& a = reinterpret_cast<const hkMatrix3&>(kA.m_kColumn0);
    const auto& b = reinterpret_cast<const hkMatrix3&>(kB.m_kColumn0);
    MatrixMulInverse(reinterpret_cast<hkMatrix3&>(m_kColumn0), a, b);
    __m128 diff = _mm_sub_ps(kB.m_vTranslation, kA.m_vTranslation);
    SetRotatedInverseDir(position, a, *reinterpret_cast<const hkVector4*>(&diff));''' + s[end:]
    else:
        # Leave the separate high-accuracy CF1710 routine alone.
        start = s.index('static inline __m128 SumSquares(')
        end = s.index('\n}', s.index('void __cdecl hkSweptTransformUtil_lerp2('))
        body = s[start:end]
        body = body.replace('float t, hkTransformL& transformOut)\n{', '''float t, hkTransform& out)
{
    static_assert(sizeof(hkSweptTransform) == 0x50 && sizeof(hkTransform) == 0x40);
    static_assert(sizeof(hkTransformL) == 0x40 && offsetof(hkTransformL, m_vTranslation) == 0x30 &&
                  offsetof(hkTransform, m_vTranslation) == 0x30);
    auto& transformOut = reinterpret_cast<hkTransformL&>(out);''')
        # Verified PC read-only polynomial, normalization and blend constants.
        for old, value in [
            ('DAT_0101de30', '0.75'), ('DAT_010924a8', '0.125'),
            ('DAT_01016ff0', '1.5'), ('DAT_01011588', '0.5'),
            ('DAT_01011d78', '0.0f'), ('DAT_01017718', '3.0f'),
            ('DAT_01016248', '0.5f'), ('_mm_load_ps(DAT_010ec7f0)', '_mm_set1_ps(1.0f)'),
        ]:
            if old not in body:
                raise ValueError(old)
            body = body.replace(old, value)
        if 'hkTransform& out)' not in body or 'DAT_' in body:
            raise ValueError(path)
        s = s[:start] + body + s[end:]
    # The matrix unit supplies its own SIMD packet before hkRotation.h.
    pos = s.index('\n', s.index('include/hkRotation.h"' if path == SWEEP else '#include "hkRotation.h"'))
    return s[:pos] + '\n#include "hkTransform.h"' + s[pos:]
