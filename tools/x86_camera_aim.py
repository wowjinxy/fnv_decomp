"""Win32 00A701B0: use the native camera, unit cross and parent transpose."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
CAMERA = MAIN + 'nicamera.cpp'
# 01017CF8 holds double(float(1e-6)), not the nearest double to 1e-6.
# 00457910, 004A0C10, 0053D1A0, 004E7560, 004B46A0 and 00E22050.
# Keep each consumer's comparison direction and strictness.
LIMIT = 'static_cast<double>(1.0e-6f)'
COMPARISONS = {
    MAIN + 'console/nipoint3.inl': ('fScaleMultiplier > ', 2),
    MAIN + 'console/nimatrix3.inl': ('NiAbs_00408820(v.det)<=', 1),
    'src/gamebryo2.2/corelibs/nicollision/nicollisiontraversals_od_variant_ob1_variant.cpp': ('len > ', 1),
    'src/gamebryo2.2/corelibs/nianimation/nipathinterpolator.cpp': ('length > ', 1),
    'src/fallout_shared/teswater.cpp': ('len > ', 1),
    'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp': ('f < ', 1),
    'src/staging/blk_00b80000_o2.cpp': ('n > ', 1),
    'src/staging/blk_00c40000_od_ob1_variant.cpp': ('length > ', 1),
    'src/staging/blk_00c60000_od_ob1_variant.cpp': ('length > fnv_00c63c30::', 1),
}


def camera_aim(text, path):
    # Same PC target as the shadow camera's SetLookAt at 00B9E5B1.
    if path in ('src/fallout_shared/screencustomsplatter.cpp', 'src/fallout_shared/screensplatter.cpp'):
        return edit(text, '->AimAt(NiPoint3::ZERO, FnvBasis::UnitY())',
                    '->SetLookAt(NiPoint3::ZERO, FnvBasis::UnitY())')
    if path == 'src/fallout_shared/teswater.cpp':
        text = edit(text, 'c.AimAt(', 'c.SetLookAt(')
    if path in COMPARISONS:
        prefix, count = COMPARISONS[path]
        text = edit(text, prefix + 'DAT_01017cf8', prefix.split('fnv_')[0] + LIMIT, count)
        if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
            text = edit(text, 'magnitude > fnv_00c5a0f0::DAT_01017cf8', 'magnitude > ' + LIMIT)
        return text
    if path != CAMERA:
        return text

    text = block(text, 'struct CamPoint\n', '// @fnv 0x00a701b0', '''
static inline float CameraLengthSquared(const NiPoint3& p)
{
    return p.x * p.x + p.y * p.y + p.z * p.z;
}

''')
    return block(text, 'bool CamLook::SetLookAt(', 'struct ScreenCamera : public NiCamera', '''
bool NiCamera::SetLookAt(const NiPoint3& target, const NiPoint3& worldUp)
{
    const NiPoint3& p = m_kWorld.m_Translate;
    NiPoint3 dir(p.x - target.x, p.y - target.y, p.z - target.z);
    if (CameraLengthSquared(dir) < static_cast<double>(1.0e-10f))
        return false;
    dir.Unitize();
    // 0053D1A0 normalizes the cross product before either .5 test.
    const NiPoint3 right = worldUp.CrossProduct(dir);
    if (CameraLengthSquared(right) < .5f)
        return false;
    const NiPoint3 up = dir.CrossProduct(right);
    if (CameraLengthSquared(up) < .5f)
        return false;

    NiMatrix3 rot;
    for (unsigned row = 0; row < 3; ++row) {
        rot.m_pEntry[row][0] = -dir.components[row];
        rot.m_pEntry[row][1] = up.components[row];
        rot.m_pEntry[row][2] = right.components[row];
    }
    if (m_pkParent)
        rot = m_pkParent->m_kWorld.m_Rotate.TransposeTimes(rot);
    m_kLocal.m_Rotate = rot;
    NiUpdateData data;
    data.fTime = 0.0f;
    data.pad1 = data.pad2 = data.pad3 = data.pad4 = data.pad5 = false;
    UpdateWorldData(data);
    UpdateWorldBound();
    return true;
}

''')
