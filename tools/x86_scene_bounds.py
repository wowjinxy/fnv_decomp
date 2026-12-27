"""Win32 overlays for verified scene-bound reads. Keep VC9 recipes intact."""

CORE = 'src/gamebryo2.2/corelibs/'
STAGE = 'src/staging/'

# Each replacement is limited to the unit and the expected number of uses.
# Do not apply an address-wide alias: some clients take a pointer, others
# read only a center component, and the saved renderer records are values.
EDITS = {
    'src/fallout/ai/combat/combatthreatmap.cpp': (  # 0043D450
        ('struct NiBound;\nextern NiBound DAT_011f4288;', ''),
        ('struct FUN_0043d450_Owner\n{',
         'struct FUN_0043d450_Owner\n{\n    unsigned char prefix[0x20];\n    NiBound* worldBound;'),
        ('((NiBound**)this)[8] ? ((NiBound**)this)[8] : &DAT_011f4288',
         'FnvScene::BoundOrDefault(worldBound)'),
    ),
    'src/fallout_shared/globalfunc_o2_variant.cpp': (  # 00BA61A5: slot +78, after transform
        ('extern int DAT_011f4288;', ''),
    ),
    CORE + 'nicollision/nicollisiontraversals.cpp': (  # 00E9C332
        ('extern Bound DAT_011f4288;', ''),
        ('    Bound* bound;', '    NiBound* bound;'),
        ('Bound sphere = pkTBG->bound ? *pkTBG->bound : DAT_011f4288;',
         'const NiBound& sphere = *FnvScene::BoundOrDefault(pkTBG->bound);'),
        ('*reinterpret_cast<const NiPoint3*>(&sphere.x)', 'sphere.m_kCenter'),
    ),
    CORE + 'nimain/niscreenloddata.cpp': (  # 00A95FE9
        ('extern int DAT_011f4288;', ''),
        ('b = (NiBound*)&DAT_011f4288;', 'b = &::DAT_011f4288;'),
    ),
    CORE + 'nimain/nialphaaccumulator.cpp': (  # 00A9B66F, 67B, 6DF
        ('extern S00a9b570_Bound DAT_011f4288;', ''),
        ('const S00a9b570_Bound& GetBoundingVolume()', 'S00a9b570_Bound GetBoundingVolume()'),
        ('return p ? *p : DAT_011f4288;',
         'S00a9b570_Bound value;\n        FnvScene::CopySceneBound(value, p);\n        return value;'),
    ),
    CORE + 'niparticle/nimeshparticlesystem.cpp': (  # 00C21C79
        ('extern FUN_00c21c60_src DAT_011f4288;', ''),
        ('FUN_00c21c60_src* pSource = y->m_kWorldBound != 0 ? reinterpret_cast<FUN_00c21c60_src*>(y->m_kWorldBound) : &DAT_011f4288;',
         'FUN_00c21c60_src value;\n    FnvScene::CopySceneBound(value, y->m_kWorldBound);\n'
         '    const auto* pSource = &value;'),
    ),
    CORE + 'niconsolerenderer/niconsolerenderer.cpp': (
        ('extern char DAT_011f4288[16];', ''),
        ('extern NiBound DAT_011f4288;', ''),
        ('extern const LineColorA g_kLineDefaultColor_e70be0;', ''),
        # 00E71220/2EB/347 forward the address through virtual calls.
        ('(void*)DAT_011f4288', '&::DAT_011f4288', 3),
        ('unsigned int* src = (p20 != 0) ? p20 : (unsigned int*)DAT_011f4288;\n'
         '            FUN_00e744b0_Blk16 A;\n'
         '            A.d[0] = src[0]; A.d[1] = src[1]; A.d[2] = src[2]; A.d[3] = src[3];',
         'FUN_00e744b0_Blk16 A;\n            FnvScene::CopySceneBound(A, p20);'),
        ('if (!colorPtr) colorPtr = (StripColor*)DAT_011f4288;\n    StripColor savedColor = *colorPtr;',
         'StripColor savedColor;\n    FnvScene::CopySceneBound(savedColor, colorPtr);'),
        ('if (!pkColor)\n        pkColor = &g_kLineDefaultColor_e70be0;\n    LineColorA kColor = *pkColor;',
         'LineColorA kColor;\n    FnvScene::CopySceneBound(kColor, pkColor);'),
        ('if (!passes) passes = (Material*)DAT_011f4288;\n    Material p28 = *passes;',
         'Material p28;\n    FnvScene::CopySceneBound(p28, passes);'),
    ),
    STAGE + 'blk_00b60000_o2.cpp': (
        ('extern RSCmdOwnerParam DAT_011f4288;', ''),
        # 00B641EA reads only Z; the local receiver has no radius field.
        ('RSCmdOwnerParam* pParam = pOwner->m_pParam ? pOwner->m_pParam : &DAT_011f4288;',
         'const float z = pOwner->m_pParam ? pOwner->m_pParam->m_fValue : DAT_011f4288.m_kCenter.z;'),
        ('if (pParam->m_fValue < pSettings->m_iLodLevel)', 'if (z < pSettings->m_iLodLevel)'),
        ('ShaderVector* position = source;\n            if (position == 0)\n'
         '                position = reinterpret_cast<ShaderVector*>(&DAT_011f4288);',
         'ShaderVector origin;\n            if (!source) {\n'
         '                const auto& c = DAT_011f4288.m_kCenter;\n'
         '                origin = {c.x, c.y, c.z};\n            }\n'
         '            ShaderVector* position = source ? source : &origin;'),
    ),
    STAGE + 'blk_00bc0000_o2.cpp': (
        ('extern Bound DAT_011f4288;', ''),
        ('extern const S3e40_Xform DAT_011f4288;', ''),
        ('Bound* bound', 'NiBound* bound', 3),
        ('if (!wp)\n                    wp = &DAT_011f4288;\n                SharedWork world(*wp);',
         'S3e40_Xform value;\n                FnvScene::CopySceneBound(value, wp);\n'
         '                SharedWork world(value);'),
    ),
    STAGE + 'blk_00c00000_o2.cpp': (
        ('extern char DAT_011f4288;', ''),
        ('const char* m_20;', 'NiBound* m_20;'),
        ('void* a7, const char* a8, int a9,', 'void* a7, const NiBound* a8, int a9,'),
        ('const char* name = x->m_20 != 0 ? x->m_20 : reinterpret_cast<const char*>(&DAT_011f4288);',
         'const NiBound* worldBound = FnvScene::BoundOrDefault(x->m_20);'),
        ('pos, name, 0, 1);', 'pos, worldBound, 0, 1);', 2),
        ('P440Position bound = geometry->position ? *geometry->position : *(P440Position*)&DAT_011f4288;',
         'P440Position bound;\n        FnvScene::CopySceneBound(bound, geometry->position);', 2),
    ),
    STAGE + 'blk_00c40000_od_ob1_variant.cpp': (  # 00C49206
        ('extern TreeVector DAT_011f4288;', ''),
        ('const TreeVector& GetAudioPosition() const', 'TreeVector GetSceneBound() const'),
        ('return m_pkVector ? *m_pkVector : DAT_011f4288;',
         'TreeVector result;\n        FnvScene::CopySceneBound(result, m_pkVector);\n        return result;'),
        ('apObject->GetAudioPosition()', 'apObject->GetSceneBound()'),
    ),
    STAGE + 'blk_00c60000_o2.cpp': (  # 00C6D6B0
        ('extern BC6D6B0Bound g_kC6D6B0DefaultBound;', ''),
        ('const BC6D6B0Bound* pkBound = pkObject->m_pkWorldBound ? pkObject->m_pkWorldBound : &g_kC6D6B0DefaultBound;',
         'BC6D6B0Bound value;\n    FnvScene::CopySceneBound(value, pkObject->m_pkWorldBound);\n'
         '    const auto* pkBound = &value;'),
    ),
    STAGE + 'blk_00c60000_od_o2_nood_variant.cpp': (
        ('extern Bound DAT_011f4288;', ''),
        ('    Bound* bound;\n    Bound* GetBound() const', '    NiBound* bound;\n    NiBound* GetBound() const'),
        ('Bound* local = fallbackNode->GetBound();', 'NiBound* local = fallbackNode->GetBound();'),
        ('local->radius;', 'local->m_fRadius;', 2),
        ('Bound* local = auxNode->bound;\n            Bound existing = local ? *local : DAT_011f4288;\n'
         '            auxRadius = existing.radius;', 'auxRadius = FnvScene::BoundOrDefault(auxNode->bound)->m_fRadius;'),
    ),
    STAGE + 'blk_00ca0000_o2_rtm_variant.cpp': (
        ('extern BoundView_00cbe8d0 DAT_011f4288;', ''),
        ('BoundView_00cbe8d0* __restrict source = pkItem->m_pkBound ? pkItem->m_pkBound : &DAT_011f4288;\n'
         '        BoundView_00cbe8d0 kBound = *source;',
         'BoundView_00cbe8d0 kBound;\n        FnvScene::CopySceneBound(kBound, pkItem->m_pkBound);'),
    ),
    STAGE + 'blk_00ea0000_o2.cpp': (
        ('extern SphereBound DAT_011f4288;', ''),
        ('SphereBound bound = object->bound ? *object->bound : DAT_011f4288;',
         'SphereBound bound;\n    FnvScene::CopySceneBound(bound, object->bound);'),
    ),
}


def port_scene_bounds(source, path):
    if path not in EDITS:
        return source
    if path == CORE + 'niconsolerenderer/niconsolerenderer.cpp':
        start = source.rindex('#ifdef __clang__', 0, source.index('extern "C++" char DAT_011f4288[16];'))
        end = source.index('#endif', start)
        assert source[start:end].count('DAT_011f4288[16]') == 2
        source = source[:start] + source[end + len('#endif'):]
    for before, after, *expected in EDITS[path]:
        if source.count(before) != (expected[0] if expected else 1):
            raise ValueError(f'Unexpected scene bound call sites in {path}: {before}')
        source = source.replace(before, after)
    return '#include "fnv_scene_bounds.h"\n' + source
