"""Win32 NiBound: keep the mapped setter and assignment in bgsprimitive."""
from x86_curve_owners import definition
from x86_doors import edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
BOLT = 'src/bsshader/boltshader.cpp'
LIGHTING = 'src/staging/blk_00ba0000_o2.cpp'
SETTERS = {
    BOLT,
    MAIN + 'nibillboardnode_o2_variant.cpp',
    MAIN + 'nigeometry.cpp',
    MAIN + 'ninode.cpp',
    'src/gamebryo2.2/corelibs/niparticle/nipsysboundupdatemodifier.inl',
}
COPIES = {BOLT, MAIN + 'niscreenloddata.cpp', LIGHTING}


def bound_owners(text, path):
    if path in SETTERS:
        text = edit(text, definition(text, 'inline void NiBound::SetCenterAndRadius(const NiPoint3&'), '')
    if path in COPIES:
        text = edit(text, definition(text, 'inline const NiBound& NiBound::operator=(const NiBound&'), '')
    if path == LIGHTING:
        # BB4EEC copies four raw words from the selected bound before sorting.
        # Preserve the radius bits too, without treating a NiBound as uint[].
        text = edit(text, '        bound = *(reinterpret_cast<NiBound*>(apGeom->m_kWorldBound) ? '
                    'reinterpret_cast<NiBound*>(apGeom->m_kWorldBound) : (NiBound*)&DAT_011f4288);',
                    '''        const NiBound* world = reinterpret_cast<const NiBound*>(apGeom->m_kWorldBound);
        const NiBound& selected = world ? *world : DAT_011f4288;
        memcpy(&bound.m_kCenter, &selected.m_kCenter, sizeof(NiPoint3));
        memcpy(&bound.m_fRadius, &selected.m_fRadius, sizeof(float));''')
    if path == BOLT:
        # BC1821: the center words are written back unchanged. The only
        # changed field is the radius, loaded from float 01018BFC.
        text = edit(text, '''    NiBound kBound;
    kBound = pkShape->GetModelBound();
    pkShape->m_spGeometryData->m_kBound.SetCenterAndRadius(kBound.m_kCenter, 2048.0f);''',
                    '''    static_assert(offsetof(FUN_00a74480, m_spGeometryData) == 0xB8);
    static_assert(offsetof(FUN_00a7b630, m_kBound) == 0x10);
    pkShape->m_spGeometryData->m_kBound.m_fRadius = 2048.0f;''')
    return text
