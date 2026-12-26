"""Keep the C74A70 provider and its verified callers on one Win32 ABI."""

OWNER = 'src/staging/blk_00c60000_o2.cpp'
LOOK = 'src/havok/animation/animation/ik/lookat/hkalookatiksolver_gs_nogs_variant.cpp'
JOINTS = 'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp'
HINGE = 'src/staging/blk_00d20000_o2_rtm_variant.cpp'
CAPSULE = 'src/havok/physics/utilities/dynamics/inertia/hkpinertiatensorcomputer_ehsc_noehsc_variant_rtm_variant.cpp'
MESH = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'


def port_clamped_acos(source, path):
    calls = {OWNER: 1, LOOK: 2, JOINTS: 2, HINGE: 1, CAPSULE: 1, MESH: 2}
    if path not in calls:
        return source
    if path in (LOOK, JOINTS):
        marker = ('inline hkReal __cdecl ClampedAcos(hkReal r)' if path == LOOK else
                  '__declspec(noinline) float __cdecl ClampedAcos(float x)')
        start = source.index(marker)
        source = source[:start] + source[source.index('\n}', start) + 2:]
    if path == JOINTS:
        source = source.replace('extern "C" const float DAT_0102b3c8;', '')
    if path == OWNER:
        # C74AAB calls the double CRT entry and rounds back to float.
        source = source.replace('return (float)acos(fValue);', 'return (float)acos((double)fValue);')
    for declaration in {
        JOINTS: ('float __cdecl ClampedAcos(float x);',),
        HINGE: ('extern "C" float __cdecl ClampedAcos(float x);',),
        CAPSULE: ('extern float __cdecl ClampedAcos(float);',),
        MESH: ('float __cdecl ClampedAcos(float);', 'float __cdecl ClampedAcos(float x);'),
    }.get(path, ()):
        if source.count(declaration) != 1:
            raise ValueError(f'Review C74A70 declaration in {path}')
        source = source.replace(declaration, '')
    if source.count('ClampedAcos(') != calls[path]:
        raise ValueError(f'Review C74A70 uses in {path}')
    return '#include "fnv_win32_clamped_acos.h"\n' + source
