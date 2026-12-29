"""Win32 Main activation, start-cell reads and LoadingMenu (00876DD0)."""
from x86_doors import edit, block


START = (
    ('Cell', '011ded5c', 6), ('World', '011deb48', 4),
    ('CellX', '011dee8c', 6), ('CellY', '011debc4', 6),
)


def cell_lookup(s, path):
    if path == 'src/fallout/misc/main.cpp':
        return start_world(s)
    if path == 'src/fallout_shared/tesworldspace.cpp':
        # PC 5875D8 and 461C7F push the same format and the signed limits.
        s = edit(s, 'extern const char DAT_010187a0[];', '''\
extern const char DAT_010187a0[] =
    "CELLS: Trying to get exterior cell for invalid cell coordinate. Values must be between %i and %i.";''')
        # 588560: same native map as AddCell; calling +130 reads the CELL's
        # editor ID, not its display name. Keep null-value skips and order.
        start = s.index('namespace fnv_00588560 {')
        tail = '}  // namespace fnv_00588560'
        end = s.index(tail, start)
        body = s[s.index('// @fnv 0x00588560', start):end]
        body = edit(body, 'void* WorldSpaceEntryMethods::FindEntryByName(',
                    'TESObjectCELL* TESWorldSpace::LookupCellByEditorID(')
        body = edit(body, 'void* result2 = 0;', 'TESObjectCELL* result2 = nullptr;')
        body = edit(body, '_stricmp(', 'BSstricmp(')
        return s[:start] + 'int __cdecl BSstricmp(const char*, const char*);\n' + body + s[end + len(tail):]
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        s = edit(s, 'extern char UNK_010187a0;', 'extern const char DAT_010187a0[];')
        s = edit(s, 'Warning("Cell coordinates (%d, %d) outside [-32768, 32767].", x, y);',
                 'Warning(DAT_010187a0, -32768, 32767);')
        s = block(s, 'namespace fnv_00461ae0 {', '// @fnv 0x00461ae0', '''\
static_assert(offsetof(TESDataHandler, arrayInteriorCells) == 0x1dc);
static_assert(offsetof(TESDataHandler, listWorldSpaces) == 0x10);
''')
        s = edit(s, '} // namespace fnv_00461ae0\n', '')
        s = edit(s, '    using namespace fnv_00461ae0;\n', '')
        s = edit(s, '((fnv_00461ae0::Arr*)((char*)this + 0x1dc))->GetSize()', 'arrayInteriorCells->GetSize()')
        s = edit(s, '*(TESForm**)((fnv_00461ae0::Arr*)((char*)this + 0x1dc))->GetAt(i)',
                 'arrayInteriorCells->GetAt(i)')
        return edit(s, '((TESWorldSpaceCell*)pspace)->FindEntryByName(pcEditorID)',
                    'pspace->LookupCellByEditorID(pcEditorID)')
    return s


def start_world(s):
    # 87724F calls 44DDC0 (+8, grid), not the sky accessor.
    s = block(s, 'struct SLSky\n', 'struct SLTES\n', '')
    s = edit(s, '    SLSky* GetSky();\n', '')
    s = edit(s, 'struct SLPoint3\n', 'static_assert(offsetof(TES, pGridCellA) == 8);\nstruct SLPoint3\n')
    s = edit(s, 'g_pSLTES->GetSky()->AttachAllLand3D();', '::g_TES->pGridCellA->AttachAllLand3D();')
    # Keep the as-yet unconnected file search and scene transitions on
    # their original imports. They are not grid lookups or position stores.
    s = block(s, 'struct SLWorldSpace;\n', 'struct SLDataHandler\n', '''\
struct SLWorldSpace;
struct SLCell;
''')
    s = block(s, '    SLWorldSpaceList* GetWorldSpaces();', '    SLWorldSpace* GetWorldSpaceForCell(', '')
    s = block(s, '    SLCell* GetContainingCell(', '};\n', '')
    s = edit(s, '    void AssignWorldSpace(SLWorldSpace* apWorldSpace);\n', '')
    i = s.index('void __cdecl Main_InitStartCell(')
    end = s.index('\n}', i)
    body = s[i:end]
    for old, new, count in (
        ('SLCell* pCell4', 'TESObjectCELL* pCell4', 1),
        ('g_pSLDataHandler->GetCellByName(pforceLoadCell)',
         '::g_dataHandler->LookupCellByEditorID(const_cast<char*>(pforceLoadCell))', 1),
        ('g_pSLDataHandler->GetCellByName(::g_011ded5c.GetString())',
         '::g_dataHandler->LookupCellByEditorID(const_cast<char*>(::g_011ded5c.GetString()))', 1),
        ('SLWorldSpace* pWorld8 = g_pSLDataHandler->GetWorldSpaceForCell(',
         'auto* pWorld8 = reinterpret_cast<TESWorldSpace*>(g_pSLDataHandler->GetWorldSpaceForCell(', 1),
        ('&iX, &iY4);', '&iX, &iY4));', 1),
        ('g_pSLTES->AssignWorldSpace(', 'FnvStartup::SetWorldSpace(::g_TES, ', 2),
        ('g_pSLDataHandler->GetContainingCell(', '::g_dataHandler->GetCellAtGridPosition(', 2),
        ('SLWorldSpace* pWorldA = *g_pSLDataHandler->GetWorldSpaces()->GetItem();',
         'auto* pWorldA = ::g_dataHandler->GetTESWorldSpaceList()->m_item;', 1),
        ('SLWorldSpaceList* pIter_ = g_pSLDataHandler->GetWorldSpaces();',
         'auto* pIter_ = ::g_dataHandler->GetTESWorldSpaceList();', 1),
        ('!pIter_->IsEmpty()', '(pIter_->m_pkNext || pIter_->m_item)', 1),
        ('SLWorldSpace* m_pContainingWorldspace = *pIter_->GetItem();',
         'auto* m_pContainingWorldspace = pIter_->m_item;', 1),
        ('m_pContainingWorldspace->GetEditorID()', 'm_pContainingWorldspace->GetName()', 1),
        ('pIter_->GetNext()', 'pIter_->m_pkNext', 1),
        ('pWorldA->GetCellAtCoords(', 'pWorldA->LoadExteriorCell(', 1),
        ('pCell4->IsInterior()', 'pCell4->IsCellInterior()', 1),
        ('SetInteriorCell(pCell4, apos)', 'SetInteriorCell(reinterpret_cast<SLCell*>(pCell4), apos)', 1),
        ('pCell4->GetPosX()', 'pCell4->GetCellGridX()', 1),
        ('pCell4->GetPosY()', 'pCell4->GetCellGridY()', 1),
        ('g_pSLDataHandler->FUN_004650a0(-1)', '::g_dataHandler->SetSaveLoadGameState(-1)', 1),
    ):
        body = edit(body, old, new, count)
    return s[:i] + body + s[end:]


def port_start_cell(s, path):
    if path == 'src/generated/global_object_initializers2.cpp':
        for _, key, _ in START:
            s = edit(s, f'GlobalObject2_0045cfe0 g_{key}(g_{key}_arg0, g_{key}_arg1);\n', '')
        return s
    if path == 'src/fallout/interface/menus/loadingmenu.cpp':
        # 0078CFDB calls 008905F0: read the byte set by BSThread::Initialize
        # at 00AA64A7, not the unrelated decal accessor with the same layout.
        s = edit(s, 'reinterpret_cast<LoadingMenuThread*>(DAT_011da0c4)->', 'DAT_011da0c4->', 5)
        s = edit(s, 'DAT_011da0c4->TESAnimGroup_GetDecal()', 'DAT_011da0c4->m_bThreadStarted')
        s = edit(s, 'void LoadingMenu::UpdateLoadingScreenThread()\n', '''static_assert(offsetof(BSThread, m_bThreadStarted) == 0x2c);
static_assert(offsetof(LoadingMenuThread, m_bFirstThreadFlag) == 0x48);
static_assert(offsetof(LoadingMenuThread, m_kSecondSemaphore) == 0x3c);
void LoadingMenu::UpdateLoadingScreenThread()
''')
        # 0078887C, 00789702, 0078D4EB read the first character via 00403DF0.
        s = edit(s, 'extern SettingT_GameSettingCollection_ g_011ded5c;\n', '')
        s = edit(s, 'reinterpret_cast<SettingT_GameSettingCollection_*>(&g_011ded5c)->String()',
                 '::g_011ded5c.GetString()')
        return edit(s, '((SettingT_GameSettingCollection_*)&g_011ded5c)->String()',
                    '::g_011ded5c.GetString()', 2)
    if path != 'src/fallout/misc/main.cpp':
        return s

    # 00871C97 reads bAlwaysActive before resetting input and the timer.
    s = edit(s, 'extern GlobalObject_0045cf30 g_011deed8;\n', '')
    s = edit(s, '*((FlagGetterView*)&g_011deed8)->GetLifeStateControlFlag()', '*::g_011deed8.Bool()')
    s = block(s, 'struct SLSetting\n', 'unsigned int __cdecl BSStringLength(', '')
    s = edit(s, 'long __cdecl SLStrToLong(const char* apString);\n', '')
    s = edit(s, 'SLStrICmp(', 'BSstricmp(', 2)
    # PC qword 01016968 used by all four position additions.
    s = edit(s, 'extern double g_dCellHalfSize;', 'static constexpr double g_dCellHalfSize = 2048.0;')
    for suffix, key, count in START:
        s = edit(s, f'extern SLSetting g_kStarting{suffix};\n', '')
        s = edit(s, f'g_kStarting{suffix}.GetString()', f'::g_{key}.GetString()', count)
    # 00464F30 is identity for these strings. 00ECA6D3 tail-calls
    # 00ECA6BD: decimal strtol with no end pointer, not base detection.
    s = edit(s, 'PrepareScriptMessage(::g_011ded5c.GetString(), false)', '::g_011ded5c.GetString()', 2)
    for key in ('011dee8c', '011debc4'):
        s = edit(s, f'SLStrToLong(PrepareScriptMessage(::g_{key}.GetString(), false))',
                 f'std::strtol(::g_{key}.GetString(), nullptr, 10)')
    return '#include <cstdlib>\n' + s
