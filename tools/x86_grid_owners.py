"""Win32: route staging and teleport calls to the real gameplay owners."""
from x86_doors import block, edit

GRID = 'src/fallout_shared/pathfinding/pathinglosgridmap.cpp'
OUTER = 'src/staging/blk_006e0000_od.cpp'
VARIANT = 'src/staging/blk_006e0000_od_iso_variant.cpp'
LOCATION = 'src/fallout_shared/bgsworldlocation.cpp'
TELEPORT = 'src/fallout_shared/teleportdata.cpp'
PACKAGE = 'src/fallout/ai/actorpackage.cpp'
STAGING = 'src/staging/blk_008c0000_od_rtti_variant.cpp'
CTOR = 'BSSimpleArray_PathingLOSGridCell_1024_BSSimpleArray_PathingLOSGridCell_1024'
ARRAY = '#include "fnv_win32_grid_array.h"\n'
QUERY = '#include "fnv_win32_location_query.h"\n'


def grid_owners(text, path):
    if path == GRID:
        text = block(text, 'struct AX\n', '// Sets the object\'s vtable pointer to DAT_0106cef8', ARRAY)
        return edit(text, '''    *reinterpret_cast<unsigned int**>(this) = reinterpret_cast<unsigned int*>(&DAT_0106cef8);
    BSSimpleArray_float_1024_InitialSetup(0, 0);''', '''    table = &DAT_0106cef8;
    // 6B3EB0(0,0) takes neither the allocation nor construction branch.
    cells = nullptr;
    size = 0;
    capacity = 0;''')
    if path in (OUTER, VARIANT):
        text = block(text, 'struct FUN_006e1020_shell\n', '// src: COMMUNITY 0x006e1020', ARRAY)
        return edit(text, '// src: COMMUNITY 0x006e1020\n'
                    'FUN_006e1020_shell* __thiscall FUN_006e1020_shell::' + CTOR +
                    '()\n{\n    return this;\n}', '')
    if path == LOCATION:
        text = block(text, 'struct CoordinateTriple\n{\n    bool BGSWorldLocation_IsLocationLoaded();',
                     'extern TES* g_TES;', QUERY + '#include "TESWorldSpace.h"\n')
        text = block(text, 'struct FUN_00527900_Cell\n', '// Returns pForm for type 0x39', '')
        text = edit(text, 'TESObjectCELL* FUN_00527900_shell::BGSWorldLocation_GetCell()',
                    'TESObjectCELL* CoordinateTriple::BGSWorldLocation_GetCell()')
        text = edit(text, '        TESObjectCELL* pCell = (TESObjectCELL*)pForm;\n', '')
        return edit(text, '((FUN_00527900_Cell*)pCell)->FUN_005875a0(cellX, y)',
                    'static_cast<TESWorldSpace*>(pForm)->GetCellAtGridPosition(cellX, y)')
    if path == TELEPORT:
        text = block(text, 'struct CoordinateTriple\n', '// Returns true when either called predicate is true;', QUERY)
        return edit(text, '((TESObjectREFR_ext*)apActor)->GetReferencePersistence()',
                    'apActor->GetReferencePersistence()')
    if path == STAGING:
        return edit(text, 'void ActorPackageContext::Clear()\n{}', '')
    return text
