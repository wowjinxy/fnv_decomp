"""Win32 three-vector overload only: preserve the existing out-of-line owner."""
import re


OWNER = 'teswaterlistener_o2_variant_od_oy_noo2_variant.cpp'
COPIES = {
    'hkadefaultanimatedreferenceframe_gs_ehsc_nogs_noehsc_variant.cpp',
    'hkaragdollutils.cpp',
    'hkgeometryutils_gs_nogs_variant_rtm_variant.cpp',
    'hkpsymmetricagentlinearcast.cpp',
    'hkpagent1nmachineprocess_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
    'hkpcontinuousgsk_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp',
    'hkpcontinuousgsk_gs_nogs_variant_rtm_variant.cpp',
    'hkpvehicleviewer_ehsc_noehsc_variant_rtm_variant.cpp',
    'blk_00ce0000_o2_gs_nogs_variant_rtm_variant.cpp',
    'blk_00d60000_o2_rtm_variant.cpp',
}

# Capture both multiplier names and require the same operand order.
VECTOR = re.compile(
    r'^(?:inline |__forceinline )?void hkVector4::setAddMul4\('
    r'const hkVector4&\s*a,\s*const hkVector4&\s*(\w+),\s*const hkVector4&\s*(\w+)\)\s*'
    r'\{\s*m_vComponents\s*=\s*_mm_add_ps\(a\.m_vComponents,\s*'
    r'_mm_mul_ps\(\1\.m_vComponents,\s*\2\.m_vComponents\)\);\s*\}', re.M)


def vector_owner(text, path):
    name = path.rsplit('/', 1)[-1]
    if name != OWNER and name not in COPIES:
        return text
    body, = VECTOR.finditer(text)
    if name == OWNER:
        return text
    return text[:body.start()] + '\n' * body.group().count('\n') + text[body.end():]
