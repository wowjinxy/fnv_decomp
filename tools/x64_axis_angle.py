"""Win32 axis-angle callers verified against PC CB2450 (quaternion) and CB2E30 (matrix)."""
from x64_quaternion_matrix import ROTATION

OWNER = 'src/havok/common/base/math/quaternion/hkquaternion_rtm_variant.cpp'

# Keep the types and axis selection of each caller. Each entry describes
# a complete expression and its expected multiplicity in the named unit.
LIMIT = [('delta.hkQuaternion_setAxisAngle(&axis, angle)', 'delta', '&axis', 'angle')]
QUATERNIONS = {
    'mobileobject.cpp': [
        ('kQuat.hkQuaternion_setAxisAngle((char*)pcon + 0x4c0, -fzAngle)', 'kQuat', '(char*)pcon + 0x4c0', '-fzAngle')],
    'mobileobject_o2_variant_rtm_variant.cpp': [
        ('rot.hkQuaternion_setAxisAngle(&self->axis,-speed)', 'rot', '&self->axis', '-speed'),
        ('q.hkQuaternion_setAxisAngle(&axisAngle,in->angle)', 'q', '&axisAngle', 'in->angle')],
    'hkalookatiksolver_gs_nogs_variant.cpp': [
        ('q.hkQuaternion_setAxisAngle(cross, limitAngle)', 'q', '&cross', 'limitAngle'),
        ('q.hkQuaternion_setAxisAngle(cross, angle)', 'q', '&cross', 'angle'),
        ('qCorrection.hkQuaternion_setAxisAngle(crossCorrection, -correctionAngle)', 'qCorrection', '&crossCorrection', '-correctionAngle')],
    'hkgeometryutils_gs_nogs_variant_rtm_variant.cpp': [
        ('qY.hkQuaternion_setAxisAngle(negUnitY, angle)', 'qY', '&negUnitY', 'angle', 2),
        ('sideRotation.hkQuaternion_setAxisAngle(unitZ, sideAngle)', 'sideRotation', '&unitZ', 'sideAngle', 3)],
    'hkdisplaycone_rtm_variant.cpp': [
        ('q1.hkQuaternion_setAxisAngle(&ls, m_fConeAngle)', 'q1', '&ls', 'm_fConeAngle'),
        ('q2.hkQuaternion_setAxisAngle(axis, scratch.v1)', 'q2', 'axis', 'scratch.v1')],
    'hkpragdollconstraintdata.cpp': [
        ('q.hkQuaternion_setAxisAngle(&m_kAxisEndPoints.getQuad(), -center)', 'q', '&m_kAxisEndPoints.getQuad()', '-center')],
    'hkpsimulation.cpp': [
        ('turn.hkQuaternion_setAxisAngle(&axis,savedRotation)', 'turn', '&axis', 'savedRotation'),
        ('sideways.hkQuaternion_setAxisAngle(&perpendicular,savedRotation)', 'sideways', '&perpendicular', 'savedRotation')],
    'hkpinertiatensorcomputer_ehsc_noehsc_variant_rtm_variant.cpp': [
        ('q.hkQuaternion_setAxisAngle(&axis, ClampedAcos(float(up.dot3ScalarCall(between))))',
         'q', '&axis', 'ClampedAcos(float(up.dot3ScalarCall(between)))')],
    'hkpprimitivedrawer_rtm_variant.cpp': [
        ('q1.hkQuaternion_setAxisAngle((int)a2, DAT_01064f60)', 'q1', 'a2', 'DAT_01064f60'),
        ('q2.hkQuaternion_setAxisAngle((int)a2, DAT_01016b78)', 'q2', 'a2', 'DAT_01016b78')],
    'blk_00c60000_od_o2_gf_nood_variant.cpp': [
        ('delta.hkQuaternion_setAxisAngle(&axis, distance)', 'delta', '&axis', 'distance')],
    'blk_00c60000_od_o2_nood_variant.cpp': LIMIT,
    'blk_00c60000_od_o2_nood_variant_iso_variant.cpp': LIMIT,
    'blk_00c60000_od_o2_nood_variant_rtm_variant.cpp': LIMIT + [
        ('solved.rotation.hkQuaternion_setAxisAngle(axis, end)', 'solved.rotation', '&axis', 'end')],
}
ROTATIONS = {
    'hkdisplaysemicircle_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': [
        ('local.hkRotation_setAxisAngle(&m_v60, m_f90)', 'local', '&m_v60', 'm_f90'),
        ('local.hkRotation_setAxisAngle(&m_v60, step)', 'local', '&m_v60', 'step')],
    'hkpprojectilegun.cpp': [
        ('rot.hkRotation_setAxisAngle(axis, angle)', 'rot', '&axis', 'angle')],
    'blk_00c60000_od_o2_nood_variant.cpp': [
        ('m.hkRotation_setAxisAngle(&v0, b)', 'm', '&v0', 'b')],
}

CYLINDER = 'hkdisplaycylinder_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
WHEEL = 'hkpvehicleinstance_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'


def port_axis_angle(source, path):
    name = path.rsplit('/', 1)[-1]
    if (path not in (OWNER, ROTATION) and name not in QUATERNIONS
            and name not in ROTATIONS and name not in (CYLINDER, WHEEL)):
        return source

    def sub(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review axis angle in {path}: {old}')
        source = source.replace(old, new)

    source = '#include "fnv_win32_axis_angle.h"\n' + source
    if path == OWNER:
        return source + '\n#include "fnv_win32_axis_quaternion.inl"\n'
    if path == ROTATION:
        a = source.index('struct __declspec(align(16)) SpawnedSnap\n')
        b = source.index('extern int DAT_012683c0;', a)
        sub(source[a:b], '''// @fnv 0x00cb2e30
void FnvHavok::axisRotation(void* columns, const void* axis, float angle) {
    alignas(16) float quaternion[4];
    axisQuaternion(quaternion, axis, angle);
    writeRotation(columns, quaternion);
}

''')
        return source + '''
void hkRotation::setAxisAngle(const hkVector4* axis, float angle) {
    FnvHavok::setAxisRotation(*this, axis, angle);
}
'''
    if name == CYLINDER:
        a = source.index('void Quaternion::hkQuaternion_setAxisAngle(const MathVector& axis, float angle)\n{')
        sub(source[a:source.index('\n}', a)], '''void Quaternion::hkQuaternion_setAxisAngle(const MathVector& axis, float angle)
{
    FnvHavok::setAxisQuaternion(*this, &axis, angle);''')
    if name == WHEEL:
        a = source.index('        float fHalf = (float)(angle * 0.5);')
        sub(source[a:source.index('\n    }', a)], '        FnvHavok::setAxisQuaternion(*this, &axis, angle);')
        sub('class S00e384e0_WheelCollectorE38', '''static_assert(sizeof(S00e384e0_WheelInfoE38) == 0xe0);
static_assert(offsetof(S00e384e0_WheelInfoE38, m_spinAxis) == 0x90);
static_assert(offsetof(S00e384e0_WheelInfoE38, m_fSpinAngle) == 0xc4);
class S00e384e0_WheelCollectorE38''')

    for table, kind in ((QUATERNIONS, 'Quaternion'), (ROTATIONS, 'Rotation')):
        for old, output, axis, angle, *count in table.get(name, ()):
            sub(old + ';', f'FnvHavok::setAxis{kind}({output}, {axis}, {angle});', *count)
    return source
