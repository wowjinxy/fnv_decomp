"""PC TES eviction, including world changes, reset and memory pressure."""
from x86_doors import block, edit

WORLD = 'src/fallout_shared/tes.cpp'
PLAYER = 'src/fallout/ai/playercharacter.cpp'
RESET = 'src/fallout/misc/main.cpp'
HANDLER = 'src/fallout_shared/tesdatahandler.cpp'
LOADER = 'src/fallout_shared/modelloader.cpp'
SCRIPT = 'src/fallout_shared/tesscriptfunctions.cpp'
SHUTDOWN = 'src/staging/blk_00440000_od.cpp'
WATER = 'src/fallout_shared/teswater.cpp'


def cell_eviction(text, path):
    if path == 'include/TESObjectCELL.h':
        return edit(text, '    void CellRefLockEnter();', '    bool IsRefListLocked();\n    void CellRefLockEnter();')
    if path == 'include/TES.h':
        return edit(text, '    unsigned int GetInteriorBufferCount(bool);', '''    unsigned FreeInteriorBuffer(bool bufferedOnly);
    unsigned FreeExteriorBuffer(bool bufferedOnly, TESWorldSpace* world);
    void DetachGridCells();''')
    if path == WATER:
        return edit(text, 'GetInteriorBufferCount(true)', 'FreeInteriorBuffer(true)', 2)
    if path == WORLD:
        return world(text)
    if path == PLAYER:
        text = edit(text, '    travelWorld->Prepare(true, 0);', '    ::g_TES->TES_ClearAllCells(1, 0);')
        return edit(text, 'DAT_011dea10->TES_ClearAllCells(false, true);', '::g_TES->TES_ClearAllCells(0, 1);')
    if path == RESET:
        # 8775EE and the following two writes reset only the current pair.
        return edit(text, '''    DAT_011dea10->TES_ClearAllCells(0, 0);
    DAT_011dea10->FUN_007037c0(0x7fffffff);
    DAT_011dea10->FUN_0061cc40(0x7fffffff);''', '''    ::g_TES->TES_ClearAllCells(0, 0);
    ::g_TES->iCurrentGridX = 0x7fffffff;
    ::g_TES->iCurrentGridY = 0x7fffffff;''')
    if path == HANDLER:
        return unload(edit(text, 'xDAT_011dea10->TES_ClearAllCells(0, 0);', '::g_TES->TES_ClearAllCells(0, 0);'))
    if path == LOADER:
        # 44ADA0 and C3E759 write the same byte in the zero-filled image tail.
        return edit(text, 'extern unsigned char DAT_01202df0;', 'unsigned char DAT_01202df0;')
    if path == SHUTDOWN:
        # 450824 uses the object being destroyed, not the published global.
        return edit(text, '    TES_ClearAllCells(0, 0);',
                    '    reinterpret_cast<::TES*>(this)->TES_ClearAllCells(0, 0);')
    if path == SCRIPT:
        # Unrelated script casts still rely on the local forward declaration.
        text = block(text, 'struct FNV_5b6cd0_Host {', 'extern FNV_5b6cd0_Host*', 'struct FNV_5b6cd0_Host;\n')
        # Only the four file-scope declarations refer to ::g_TES.
        # Later names in fnv_005cf860 / fnv_005dfba0 are separate imports.
        prefix, tail = text.split('namespace fnv_005cf860 {', 1)
        text = edit(prefix, 'extern int g_TES;', 'extern ::TES* g_TES;', 4) + 'namespace fnv_005cf860 {' + tail
        return edit(text, 'DAT_011dea10->TES_ClearAllCells(1, 0);', '::g_TES->TES_ClearAllCells(1, 0);')
    return text


def unload(text):
    # PC 462290. Leave unrelated teardown calls on their original imports.
    start = text.index('struct DeletionObject\n{')
    end = text.index('\n}', text.index('void TESDataHandler::UnloadCell(', start))
    body = text[start:end]
    body = block(body, 'struct DeletionSaveState\n', 'struct DeletionGameState\n', '')
    body = block(body, 'struct DeletionDataHandler\n', 'struct DeletionQueueMethods\n', '')
    for decl in ('bool FUN_00440d80()', 'void SetState(bool)', 'void SetByteAt54(bool)', 'bool GetLowestProcessMiddleLow()',
                 'bool FUN_00425fd0()', 'ReferenceOwner* TESObjectCELL_GetLand()', 'ReferenceManager* FUN_0054ddd0()'):
        body = edit(body, '    ' + decl + ';\n', '')
    body = edit(body, 'void __cdecl BSTaskThread_SetPauseSleepEnabled(bool);', '''\
void __cdecl BSTaskThread_SetPauseSleepEnabled(unsigned char);
static_assert(offsetof(TESForm, iFormFlags) == 8);
static_assert(offsetof(TESObjectCELL, cCellFlags) == 0x24);
static_assert(offsetof(TESObjectCELL, cCellState) == 0x26);
static_assert(offsetof(TESObjectCELL, cWaterState) == 0x58);
static_assert(offsetof(TESDataHandler, bClearingData) == 0x61d);
static_assert(offsetof(BGSSaveLoadGame, iGlobalFlags) == 0x244);''')
    body = edit(body, '!apCell || apCell->FUN_00440d80()', '!cell || static_cast<const TESForm&>(*cell).IsDeleted()')
    # Both checks are live; loading can change during cleanup.
    body = edit(body, 'DAT_011ddf38->BGSSaveLoadGame_GetSaveGameLoading()',
                'g_BGSSaveLoadGame->GetSaveGameLoading()', 2)
    body = edit(body, 'DAT_011ddf38->FUN_004623f0(', 'g_BGSSaveLoadGame->SetThreadAllowChanges(', 2)
    body = edit(body, 'apCell->SetState(true);', 'cell->cCellState = 1;')
    # 46238C and 528773 write the same byte (PC +54). Native CELL has
    # separate indoor/outdoor data pointers; +54 here is waterHeight.
    body = edit(body, 'apCell->SetByteAt54(false);', 'cell->cWaterState = 0;')
    body = edit(body, 'apCell->GetLowestProcessMiddleLow()', 'cell->GetLowestProcessMiddleLow()')
    body = edit(body, 'reinterpret_cast<DeletionDataHandler*>(g_dataHandler)->', 'g_dataHandler->')
    body = edit(body, 'apCell->FUN_00425fd0()', 'cell->IsInterior()', 2)
    body = edit(body, 'apCell->TESObjectCELL_GetLand()', 'reinterpret_cast<ReferenceOwner*>(cell->GetLandscape())')
    body = edit(body, 'apCell->FUN_0054ddd0()', 'reinterpret_cast<ReferenceManager*>(cell->GetParentWorldSpace())')
    return text[:start] + body + text[end:]


def world(text):
    text = block(text, 'namespace fnv_00453940 {', 'struct GlobalObject_0045cfe0\n', '')
    text = block(text, 'struct FUN_00557090_shell\n', '// @fnv 0x00c44e40', '')
    text = block(text, 'struct ExtCell : TESObjectCELL\n', 'struct LookupEntry\n',
                 '#include "fnv_win32_cell_eviction.inl"\n\n')
    text = block(text, 'namespace fnv_00454d50 {\nstruct FUN_004503f0_obj', 'namespace fnv_00455490 {', '')
    text = block(text, 'struct CellBufferPurge : TES\n', '// @fnv 0x00453a80', '')
    text = edit(text, 'reloadData->RemoveCell((TESObjectCELL*)sceneTmp);',
                '::g_dataHandler->UnloadCell(reinterpret_cast<::TESObjectCELL*>(sceneTmp));')
    text = edit(text, 'batchTES->Refresh(true, false);', '::g_TES->TES_ClearAllCells(1, 0);')

    # Preserve the PC's distinct scan orders and first occupied slot break.
    start = text.index('bool CellBufferManager::TES_ClearOldestBufferedCell()')
    end = text.index('struct ReloadPoint\n', start)
    body = text[start:end]
    for old, new, count in (
        ('CellBufferManager::', 'TES::', 1),
        ('BufferedCell* cell', 'TESObjectCELL* cell', 1),
        ('FUN_005f36f0()', 'GetInteriorCell()', 2),
        ('*DAT_011c3e38.Setting_Int() - 1', 'static_cast<int>(g_011c3e38.GetUInt() - 1)', 2),
        ('*DAT_011c3c90.Int()', 'g_011c3c90.GetUInt()', 2),
        ('CompactQueuedCells()', 'UpdateExteriorCellBuffer()', 1),
        ('grid->GetFormID()', 'pGridCellA->GetGridDimension()', 4),
        ('FUN_004511e0(', 'IsCellBuffered(', 3),
        ('TESObjectCELL_IsRefListLocked()', 'IsRefListLocked()', 3),
        ('TES_DetachGridCells()', 'DetachGridCells()', 1),
        ('g_dataHandler->RemoveCell(cell)', 'g_dataHandler->UnloadCell(cell)', 1),
        ('FUN_004fd3e0()', 'GetParentWorldSpace()', 2),
        ('FUN_00586170()', 'GetWorldTerrainManager()', 1),
        ('interiorBuffer[', 'pInteriorBuffer[', 7),
        ('exteriorBuffer[', 'pExteriorBuffer[', 16),
    ):
        body = edit(body, old, new, count)
    text = text[:start] + body + text[end:]

    text = block(text, 'struct FUN_00452e50_class\n', 'struct CellStand\n', '')
    text = edit(text, 'if (!DAT_011c3f2c || FUN_005f36f0())',
                'if (!::g_dataHandler || reinterpret_cast<::TES*>(this)->GetInteriorCell())')
    text = edit(text, 'DAT_011c3f2c->CloseAllTES();', '::g_dataHandler->CloseAllTES();')
    text = edit(text, 'FUN_00452490(false);', 'reinterpret_cast<::TES*>(this)->SetTESActive(false);', 3)
    # 453980, 455130, 456D00 and 459750 read the same two settings.
    text = edit(text, 'extern GlobalObject_0045cfe0 DAT_011c3c90;', 'extern Setting g_011c3c90;')
    text = edit(text, 'return *DAT_011c3c90.Int();', 'return *g_011c3c90.Int();')
    text = edit(text, 'FUN_004503f0(&DAT_011c3c90)', '*g_011c3c90.Int()')
    for addr, prefix in [('011c3e38', 'fnv_00459750::'), ('011c3c90', '::')]:
        text = edit(text, f'*((FUN_00456d00_cnt*)&DAT_{addr})->Setting_Int()', f'*::g_{addr}.Int()')
        text = edit(text, f'reinterpret_cast<ArrAccessor*>(&{prefix}DAT_{addr})->Setting_Int()->count',
                    f'*::g_{addr}.Int()')
    text = edit(text, 'FUN_00452490(0);', 'reinterpret_cast<::TES*>(this)->SetTESActive(false);', 5)
    text = edit(text, '        TES_FreeExteriorBuffer(false, 0);',
                '        reinterpret_cast<::TES*>(this)->FreeExteriorBuffer(false, nullptr);')
    text = edit(text, 'if (TES_FreeExteriorBuffer(1, 0))',
                'if (reinterpret_cast<::TES*>(this)->FreeExteriorBuffer(true, nullptr))', 2)
    text = edit(text, '                TES_DetachGridCells();\n                if (reinterpret_cast<::TES*>',
                '                reinterpret_cast<::TES*>(this)->DetachGridCells();\n                if (reinterpret_cast<::TES*>')
    text = block(text, 'struct WorldSpaceAssignment : TES\n', '    void TES_SetWorldSpace(WorldTextureSource*',
                 'struct WorldSpaceAssignment : TES\n{\n')
    start = text.index('void WorldSpaceAssignment::TES_SetWorldSpace(')
    end = text.index('\n}', start)
    body = text[start:end]
    body = edit(body, 'FUN_005f36f0()', 'GetInteriorCell()', 2)
    body = edit(body, 'TES_DetachGridCells()', 'DetachGridCells()', 2)
    body = edit(body, 'TES_FreeExteriorBuffer(true, static_cast<WorldTextureSource*>(pWorldSpace))',
                'FreeExteriorBuffer(true, pWorldSpace)')
    body = edit(body, 'FUN_00454d50(true)', 'FreeInteriorBuffer(true)')
    body = edit(body, 'reinterpret_cast<::TES*>(this)->SetTESActive(false)', 'SetTESActive(false)')
    body = edit(body, 'FUN_00450d80()', 'ResetCachedValues()')
    return text[:start] + body + text[end:]
