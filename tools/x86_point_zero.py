"""Verified Win32 users of NiPoint3::ZERO. Keep other shadow declarations local."""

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


def port_point_zero(source, path):
    if path not in EDITS:
        return source
    for before, after, *count in EDITS[path]:
        if source.count(before) != (count[0] if count else 1):
            raise ValueError(f'Unexpected zero-vector use in {path}: {before}')
        source = source.replace(before, after)
    header = 'fnv_sphere_init.h' if path.startswith(COLLISION) else 'fnv_point_zero.h'
    return f'#include "{header}"\n' + source
