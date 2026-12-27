"""Verified Win32 users of NiPoint3::ZERO. Keep other shadow declarations local."""

import re

COLLISION = 'src/gamebryo2.2/corelibs/nicollision/'
STAGE = 'src/staging/'
Y_Z = 'extern int _DAT_011f4270;\nextern int _DAT_011f4274;'

EDITS = {
    'src/fallout/misc/main.cpp': (  # 0086D381: pass the original address
        ('extern ::NiPoint3 zeroPoint;', ''),
        ('playerInstance->Position(zeroPoint);', 'playerInstance->Position(::NiPoint3::ZERO);'),
    ),
    'src/fallout/interface/menus/inventorymenu.cpp': (
        ('extern int _NiPoint3_ZERO;\n' + Y_Z, ''),
        ('InventoryDropPoint dropPoint;\n\n    dropPoint.x = _NiPoint3_ZERO;\n'
         '    dropPoint.y = _DAT_011f4270;\n    dropPoint.z = _DAT_011f4274;',
         'InventoryDropPoint dropPoint = FnvPoint::ZeroValue<InventoryDropPoint>();'),
    ),
    'src/fallout_shared/tesobjectcell.cpp': (
        ('extern int _NiPoint3_ZERO;\nextern int DAT_011f4270;\nextern int DAT_011f4274;', '', 2),
        ('*(CellPoint3*)&_NiPoint3_ZERO', 'FnvPoint::ZeroValue<CellPoint3>()'),
        ('*(RenderPoint*)&_NiPoint3_ZERO', 'FnvPoint::ZeroValue<RenderPoint>()'),
    ),
    STAGE + 'blk_00bc0000_o2.cpp': (
        ('extern float _NiPoint3_ZERO;\n' + Y_Z, ''),
        ('*(int*)((char*)this + 0xac) = *(int*)&_NiPoint3_ZERO;\n'
         '    *(int*)((char*)this + 0xb0) = _DAT_011f4270;\n'
         '    *(int*)((char*)this + 0xb4) = _DAT_011f4274;',
         'FnvPoint::CopyZero((char*)this + 0xac);'),
    ),
    STAGE + 'blk_00c20000_o2.cpp': (
        ('extern int _NiPoint3_ZERO;\n' + Y_Z, ''),
        ('p->m_34 = _NiPoint3_ZERO;\n        p->m_38 = _DAT_011f4270;\n        p->m_3c = _DAT_011f4274;',
         'FnvPoint::CopyZero((char*)p + 0x34);'),
        ('*(int*)((char*)p + 0x30) = _NiPoint3_ZERO;\n'
         '        *(int*)((char*)p + 0x34) = _DAT_011f4270;\n'
         '        *(int*)((char*)p + 0x38) = _DAT_011f4274;',
         'FnvPoint::CopyZero((char*)p + 0x30);'),
    ),
    STAGE + 'blk_00ea0000_o2.cpp': (
        ('extern int _DAT_011f426c;\n' + Y_Z, ''),
        ('unk10 = _DAT_011f426c;\n    unk14 = _DAT_011f4270;\n    unk18 = _DAT_011f4274;',
         'static_assert(offsetof(FUN_00eb5f10_Class, unk10) == 0x10);\n'
         '    FnvPoint::CopyZero((char*)this + 0x10);'),
    ),
    COLLISION + 'nicollisiontraversals.cpp': (
        ('extern int _NiPoint3_ZERO;', ''),
        ('    Obj* InitFromParams(float, int*);\n};',
         '};\nstatic_assert(sizeof(Obj) == 20 && offsetof(Obj, f4) == 4 && offsetof(Obj, f10) == 16);'),
        ('pObj = ((Obj*)pMemory)->InitFromParams(1.0f, &_NiPoint3_ZERO);',
         '{\n        FnvPoint::InitUnitSphere(pMemory);\n        pObj = static_cast<Obj*>(pMemory);\n    }'),
        ('*reinterpret_cast<const RaycastPoint*>(&_NiPoint3_ZERO)', 'FnvPoint::ZeroValue<RaycastPoint>()'),
    ),
    COLLISION + 'niboxbv.cpp': (
        ('struct ProjectionQuery\n{\n    float radius;', 'struct ProjectionQuery\n{\n    void* table;'),
        ('    void InitFromParams(float radius, const NiPoint3* anchor);\n};\nextern const NiPoint3 DAT_011f426c;',
         '};\nstatic_assert(sizeof(ProjectionQuery) == 20 && offsetof(ProjectionQuery, base) == 4 && '
         'offsetof(ProjectionQuery, allowance) == 16);'),
        ('query.InitFromParams(1.0f, &DAT_011f426c);', 'FnvPoint::InitUnitSphere(&query);'),
        ('&query, &DAT_011f426c)', '&query, &::NiPoint3::ZERO)', 2),
    ),
    COLLISION + 'nihalfspacebv.cpp': (
        ('    Sphere72(float, const Vec72&);\n};',
         '};\nstatic_assert(sizeof(Sphere72) == 20 && offsetof(Sphere72, center) == 4 && '
         'offsetof(Sphere72, radius) == 16);'),
        ('Sphere72 sphere(1.0f, *(Vec72*)&DAT_011f426c);',
         'Sphere72 sphere;\n        FnvPoint::InitUnitSphere(&sphere);', 2),
        ('extern NiPoint3 DAT_011f426c;', ''),
        ('extern NiPoint3 _NiPoint3_ZERO;', '', 2),
        ('NiHalfSpaceBV_00e9e680(DAT_011f426c,', 'NiHalfSpaceBV_00e9e680(::NiPoint3::ZERO,'),
        ('NiHalfSpaceBV_00e9e680(_NiPoint3_ZERO,', 'NiHalfSpaceBV_00e9e680(::NiPoint3::ZERO,'),
    ),
    COLLISION + 'nispherebv.cpp': (
        ('    *(int*)self = (int)&DAT_010f1854;\n'
         '    ((int*)self)[1] = paiParams[0];\n    ((int*)self)[2] = paiParams[1];\n'
         '    ((int*)self)[3] = paiParams[2];\n    ((float*)self)[4] = afValue;',
         '    static_assert(sizeof(NiSphereBV) == 20 && offsetof(NiSphereBV, m_kSphere) == 4);\n'
         '    static_assert(offsetof(NiSphere, m_fRadius) == 12);\n'
         '    auto* record = reinterpret_cast<unsigned char*>(self);\n'
         '    const void* table = &DAT_010f1854;\n'
         '    memcpy(record, &table, sizeof(table));\n'
         '    memcpy(record + 4, paiParams, sizeof(NiPoint3));\n'
         '    memcpy(record + 16, &afValue, sizeof(afValue));'),
        ('extern NiPoint3 _NiPoint3_ZERO;', ''),
        ('reinterpret_cast<NiPoint3&>(((NiSphereBV*)mem)->m_kSphere) = _NiPoint3_ZERO;',
         'FnvPoint::CopyZero((char*)mem + 4);'),
        ('SpherePointsDiffer(kDelta, _NiPoint3_ZERO)', 'SpherePointsDiffer(kDelta, ::NiPoint3::ZERO)'),
        ('namespace fnv_00eac200 {\nextern int DAT_010f1854;\nextern int _NiPoint3_ZERO;\n'
         'extern int DAT_011f4270;\nextern int DAT_011f4274;', 'namespace fnv_00eac200 {'),
        ('*(int*)((char*)p + 4) = _NiPoint3_ZERO;\n        *(int*)((char*)p + 8) = DAT_011f4270;\n'
         '        int k = DAT_011f4274;\n        *(float*)((char*)p + 16) = 1.0;\n'
         '        *(int*)((char*)p + 12) = k;',
         'FnvPoint::CopyZero((char*)p + 4);\n        *(float*)((char*)p + 16) = 1.0f;'),
        ('namespace fnv_00eacac0 {\nextern int DAT_010f1854;\n}  // namespace fnv_00eacac0', ''),
        ('&fnv_00eacac0::DAT_010f1854', '&::DAT_010f1854'),
    ),
}


# PC 011F426C, checked per caller. Each record counts reads and local
# declarations separately (pathingrequest.cpp declares it in a header).
CONST_READS = {
    'src/fallout/ai/actor.cpp': (('pathingrequestZero', 2, 2),),
    'src/fallout/ai/combat/combatprocedureattackgrenade.cpp': (('NiPoint3_ZERO', 1, 1),),
    'src/fallout/ai/middlehighprocess.cpp': (('pathingrequestZero', 1, 1),),
    'src/fallout/ai/movement/detailedactorpathhandler.cpp': (('pathZero', 3, 1),),
    'src/fallout/ai/movement/virtualactorpathhandler.cpp': (('NiPoint3_ZERO', 1, 1),),
    'src/fallout/ai/playercharacter.cpp': (('xDAT_011f426c', 1, 1),),
    'src/fallout/magic/magiccaster.cpp': (('MagicPointZero', 2, 1),),
    'src/fallout_shared/facegen/bsfacegenanimationdata.cpp': (('NiPoint3_ZERO', 2, 1),),
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': (('DAT_011f426c', 1, 1), ('pathingrequestZero', 1, 1)),
    'src/fallout_shared/facegen/bsfacegenninode.cpp': (('_NiPoint3_ZERO', 1, 1),),
    'src/fallout_shared/globalfunc.cpp': (('NiPoint3_ZERO', 2, 1),),
    'src/fallout_shared/package.cpp': (('NiPoint3_ZERO', 1, 1),),
    'src/fallout_shared/pathfinding/navmeshsearchflee.cpp': (('NiPoint3_ZERO', 1, 1), ('pathingrequestZero', 1, 1)),
    'src/fallout_shared/pathfinding/pathbuilder.cpp': (('_NiPoint3_ZERO', 1, 1),),
    'src/fallout_shared/pathfinding/pathfind.cpp': (('DAT_011f426c', 4, 2),),
    'src/fallout_shared/pathfinding/pathfind_ctx_variant.cpp': (('DAT_011f426c', 5, 1),),
    'src/fallout_shared/pathfinding/pathingrequest.cpp': (('pathingrequestZero', 1, 0),),
    'src/fallout_shared/pathfinding/pathsmootherpov.cpp': (('DAT_011f426c', 4, 1),),
    'src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp': (('xg_Zero', 1, 1),),
    'src/fallout_shared/tes.cpp': (('NiPoint3_ZERO', 3, 1),),
    'src/fallout_shared/tesscriptfunctions.cpp': (('NiPoint3_ZERO', 1, 1),),
    'src/gamebryo2.2/corelibs/nianimation/niblendpoint3interpolator.cpp': (('DAT_011f426c', 1, 1),),
    'src/gamebryo2.2/corelibs/nianimation/nigeommorphercontroller.cpp': (('DAT_011f426c', 1, 1),),
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderconstantmap.cpp': (('DAT_011f426c', 2, 1),),
    'src/gamebryo2.2/corelibs/niparticle/nipsyssphericalcollider.cpp': (('NiPoint3_ZERO', 3, 1),),
    'src/staging/blk_004a0000_od.cpp': (('NiPoint3_ZERO_v', 3, 1),),
    'src/staging/blk_00680000_od.cpp': (('pathingrequestZero', 2, 1),),
    'src/staging/blk_00a80000_o2.cpp': (('NiPoint3_ZERO', 7, 1),),
    'src/staging/blk_00ae0000_od_ob1_variant.cpp': (('NiPoint3_ZERO', 3, 1),),
    'src/staging/blk_00bc0000_o2.cpp': (('NiPoint3_ZERO', 2, 1),),
    'src/staging/blk_00c20000_od_ob1_variant.cpp': (('NiPoint3_ZERO', 3, 2),),
}

# Mixed local types or mutability: replace only the expressions traced to
# the const point. In particular leave the two spectator record types alone.
SCOPED_READS = {
    'src/fallout/ai/combat/combatprocedureattackmelee.cpp': (
        ('extern NiPoint3 kPt3Zero;', ''),
        (' = kPt3Zero;', ' = ::NiPoint3::ZERO;', 2),
        ('extern NiPoint3 _NiPoint3_ZERO;', ''),
        ('*(const NiPoint3*)&_NiPoint3_ZERO;', '::NiPoint3::ZERO;'),
    ),
    'src/fallout/ai/combat/combatstate.cpp': (
        ('extern NiPoint3 _NiPoint3_ZERO;', ''),
        ('point8(_NiPoint3_ZERO)', 'point8(::NiPoint3::ZERO)'),
        ('extern NiPoint3 g_zeroPt3;', ''),
        ('p84(g_zeroPt3)', 'p84(::NiPoint3::ZERO)'),
    ),
    'src/fallout/ai/combat/explosion_o2_variant_od_oy_noo2_variant.cpp': (
        ('extern NiPoint3 g_zeroVec;', ''),
        ('HasEqualComponents(&g_zeroVec)', 'HasEqualComponents(&::NiPoint3::ZERO)'),
    ),
    'src/fallout/ai/movement/actormover.cpp': (
        ('extern NiPoint3 _NiPoint3_ZERO;', ''),
        (', &_NiPoint3_ZERO, sizeof(NiPoint3)', ', &::NiPoint3::ZERO, sizeof(NiPoint3)', 2),
    ),
    'src/fallout/misc/main.cpp': (
        ('extern NiPoint3 DAT_011f426c;', ''),
        ('ShadowSceneNode_SetLightingOffset(DAT_011f426c)', 'ShadowSceneNode_SetLightingOffset(::NiPoint3::ZERO)'),
    ),
    'src/fallout_shared/sky/sun.cpp': (
        ('extern NiPoint3 _NiPoint3_ZERO;', '', 2),
        (' = _NiPoint3_ZERO;', ' = ::NiPoint3::ZERO;', 9),
    ),
    'src/fallout_shared/tessaveloadgame.cpp': (
        ('extern NiPoint3 DAT_011f426c;', '', 2),
        ('GetEditorPosition() : DAT_011f426c;', 'GetEditorPosition() : ::NiPoint3::ZERO;', 2),
    ),
    'src/fallout_shared/tesscriptfunctions.cpp': (
        ('extern NiPoint3 DAT_011f426c;', ''),
        ('NiPoint3 origin=DAT_011f426c;', 'NiPoint3 origin=::NiPoint3::ZERO;'),
    ),
    COLLISION + 'nicollisiontraversals.cpp': (
        ('extern NiPoint3 DAT_011f426c;', ''),
        ('result->normal = DAT_011f426c;', 'result->normal = ::NiPoint3::ZERO;'),
    ),
    'src/fallout/ai/actor.cpp': (
        ('extern const NiPoint3 NiPoint3_ZERO;', '', 2),
        ('FUN_00439090(NiPoint3_ZERO)', 'FUN_00439090(::NiPoint3::ZERO)'),
        ('*arVel = NiPoint3_ZERO;', '*arVel = ::NiPoint3::ZERO;'),
    ),
    'src/fallout/ai/spectatorpackage_od_variant.cpp': (
        ('extern const NiPoint3 DAT_011f426c;', ''),
        ('minimumSlot0 = DAT_011f426c;', 'minimumSlot0 = ::NiPoint3::ZERO;'),
        ('maximumSlot27 = DAT_011f426c;', 'maximumSlot27 = ::NiPoint3::ZERO;'),
    ),
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer.cpp': (
        ('extern const NiPoint3 NiPoint3_ZERO;', ''),
        ('CopyPoint3Storage(translation, NiPoint3_ZERO);scale=1.0f;',
         'CopyPoint3Storage(translation, ::NiPoint3::ZERO);scale=1.0f;'),
    ),
    STAGE + 'blk_006e0000_od.cpp': (
        ('extern const NiPoint3 DAT_011f426c;', ''),
        ('HasEqualComponents(DAT_011f426c)', 'HasEqualComponents(::NiPoint3::ZERO)', 2),
    ),
}


def reference_reads(source):
    # 00569000 returns void*, unlike the const reference from 00568FA0.
    # Keep that and the velocity/knockdown inputs out of this group.
    for address, name, reads in (
        ('00568fa0', '_NiPoint3_ZERO', 1),
        ('0056fb10', '_NiPoint3_ZERO', 1),
        ('0056fba0', '_NiPoint3_ZERO', 1),
        ('00569670', 'NiPoint3_ZERO', 1),
        ('00572b60', 'NiPoint3_ZERO', 1),
        ('00577450', 'DAT_011f426c', 2),
    ):
        start = f'namespace fnv_{address} {{'
        end = f'}}  // namespace fnv_{address}'
        prefix, opening, rest = source.partition(start)
        body, closing, suffix = rest.partition(end)
        decl = f'extern {"::" if address == "00577450" else ""}NiPoint3 {name};'
        if not opening or not closing or start in suffix or body.count(decl) != 1:
            raise ValueError(f'Unexpected reference scope at {address}')
        body, count = re.subn(rf'\b{name}\b', '::NiPoint3::ZERO', body.replace(decl, ''))
        if count != reads:
            raise ValueError(f'Unexpected reference reads at {address}')
        source = prefix + opening + body + closing + suffix
    return source


def port_point_zero(source, path):
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        return reference_reads(source)
    if path not in EDITS and path not in CONST_READS and path not in SCOPED_READS:
        return source
    for before, after, *count in EDITS.get(path, ()) + SCOPED_READS.get(path, ()):
        if source.count(before) != (count[0] if count else 1):
            raise ValueError(f'Unexpected zero-vector use in {path}: {before}')
        source = source.replace(before, after)
    for name, reads, declarations in CONST_READS.get(path, ()):
        decl = f'extern const NiPoint3 {name};'
        if source.count(decl) != declarations:
            raise ValueError(f'Unexpected declaration of {name} in {path}')
        source = source.replace(decl, '')
        # Match whole identifiers only. Keep comments in the matching source intact.
        pattern = rf'//[^\n]*|\b(?:bounds_detail::)?{name}\b'
        seen = 0

        def point(match):
            nonlocal seen
            if match[0].startswith('//'):
                return match[0]
            seen += 1
            return '::NiPoint3::ZERO'

        source = re.sub(pattern, point, source)
        if seen != reads:
            raise ValueError(f'Unexpected read count for {name} in {path}: {seen}')
    if path not in EDITS:
        return source
    header = 'fnv_sphere_init.h' if path.startswith(COLLISION) else 'fnv_point_zero.h'
    return f'#include "{header}"\n' + source
