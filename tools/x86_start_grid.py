"""Win32 exterior grid fallback, reload and shared water height listener."""
from x86_doors import edit, block


def port_grid_start(s, path):
    if path == 'include/ProcessLists.h':
        return edit(s, '    void UpdateHighProcess();',
                    '    void UpdateHighProcess();\n    void PlaceActorsinBedsOrChairs();')
    if path == 'src/havok/unplaced/loadedareabound.cpp':
        s = block(s, 'struct TopicArr\n', 'void* __fastcall TESObjectREFR_GetWorldSpace(',
                  '#include "ProcessLists.h"\n#include "IOManager.h"\n'
                  'extern TES* g_TES;\nextern IOManager* DAT_01202d98;\n')
        s = block(s, 'struct ThisCls\n', '// @fnv 0x00972d30', '''\
static_assert(offsetof(TES, ListofBedsAndChairs) == 0x94);
static_assert(offsetof(ProcessLists, m_kMobileObjectProcessList) == 4);
''')
        s = edit(s, 'void ThisCls::ProcessLists_PlaceActorsinBedsOrChairs()',
                 'void ProcessLists::PlaceActorsinBedsOrChairs()')
        s = edit(s, 'm_04.ProcessArray_GetProcessLevelTail(0)',
                 'm_kMobileObjectProcessList.ProcessArray_GetProcessLevelTail(0)')
        s = edit(s, 'b = m_04.ProcessArray_GetItem(slot);',
                 'b = static_cast<Actor*>(m_kMobileObjectProcessList.ProcessArray_GetItem(slot));')
        s = edit(s, 'MgrNode* iter =', 'auto* iter =')
        s = edit(s, 'DAT_011dea10->TES_GetBedChairList()', '&g_TES->ListofBedsAndChairs', 3)
        s = edit(s, 'iter->FUN_008256d0()', '(!iter->m_pkNext && !iter->m_item)', 2)
        s = edit(s, '*iter->FUN_006815c0()', 'reinterpret_cast<Refr*>(iter->m_item)', 2)
        s = edit(s, 'iter->RemoveMatchingItem(&currentReference);',
                 'iter->Remove(reinterpret_cast<TESObjectREFR*>(currentReference));', 2)
        s = edit(s, 'iter->FUN_00726070()', 'iter->m_pkNext', 2)
        return edit(s, 'DAT_011dea10->ClearList();', 'g_TES->ListofBedsAndChairs.RemoveAll();')
    if path == 'include/TES.h':
        return edit(s, '    void TES_InitGridCells(const NiPoint3*, bool);', '''\
    void TES_InitGridCells(const NiPoint3*, bool);
    void ReloadGridCells(const NiPoint3*, bool);
    void InitModelsToLoad(int);
    bool GetLandHeightAt(const NiPoint3&, float&);''')
    if path == 'include/TESWaterListener.h':
        return edit(s, '''\
    unsigned capacity = 0;
    unsigned dimension;
    void* first = nullptr;
    void* last = nullptr;''', '''\
    float maximum = 0.f;
    unsigned dimension;
    int originX = 0, originY = 0;
    void SetWaterHeight(float, int, int);
    static TESWaterListener* GetExteriorListener();
    static void RefreshExteriorWaterHeights();''')
    if path == 'src/fallout_shared/havok/teswaterlistener.cpp':
        # 62E630 has a single implementation in fnv_native_world_factory.
        s = block(s, 'struct FUN_00cb75d0\n', 'struct S_0062f320_Tmp\n', '')
        i = s.index('struct FUN_0062e710_shell\n')
        end = s.index('\n}', s.index('void __thiscall FUN_0062e710_shell::', i)) + 2
        return s[:i] + '''\
// @fnv 0x0062e710
void TESWaterListener::SetWaterHeight(float height, int x, int y)
{
    levels[x + y * dimension] = NI2HK_004a3e90(height);
}''' + s[end:]
    if path == 'src/fallout/interface/fadermanager.cpp':
        return s + '''
namespace FnvStartup {
void FadeGridToBlack(float speed)
{
    DAT_011d8804->AddFader(FADER_ENUM_FADER_TO_BLACK, speed, false);
}
}
'''
    if path == 'src/fallout/misc/main.cpp':
        s = edit(s, '    void LoadArea(SLPoint3* apPos, bool abFullreload);\n', '')
        s = edit(s, '            g_pSLTES->LoadArea(apos, true);', '''\
            NiPoint3 position(apos->x, apos->y, apos->z);
            ::g_TES->TES_InitGridCells(&position, true);''')
        # Preserve x86 SHL modulo 2^32 even for negative input.
        for axis in ('iX', 'iY4', 'pCell4->GetCellGridX()', 'pCell4->GetCellGridY()'):
            s = edit(s, f'({axis} << 12) + g_dCellHalfSize',
                     f'static_cast<int>(static_cast<unsigned>({axis}) << 12) + g_dCellHalfSize')
        return s
    if path == 'src/fallout/ai/playercharacter.cpp':
        return block(s, 'struct Save451\n', 'struct FUN_00493bb0_Class\n',
                     '#include "fnv_win32_start_grid.inl"\n\n')
    if path == 'src/fallout_shared/teswater.cpp':
        # 452580: all four interior checks are 5F36F0. The movement path
        # refreshes the same exterior listener as InitGridCells.
        i = s.index('int TES::FindCellAtPosition(')
        end = s.index('\n}', i)
        body = edit(s[i:end], 'IsCellInterior()', 'GetInteriorCell()', 4)
        body = edit(body, '    RefreshWorldSpace();', '    TESWaterListener::RefreshExteriorWaterHeights();')
        body = edit(body, 'pWorldSpace->GetWorldTerrainManager()->Update(*((const TESObjectREFR*)g_thePlayer)->GetPos(), 15);',
                    '''pWorldSpace->GetWorldTerrainManager()->Update_006fca90(
            *static_cast<const TESObjectREFR*>(::_g_thePlayer)->GetPos(), 15);''')
        return '#include "TESWaterListener.h"\nextern class PlayerCharacter* _g_thePlayer;\n' + s[:i] + body + s[end:]
    if path != 'src/fallout_shared/tes.cpp':
        return s
    s = edit(s, 'extern unsigned char DAT_011ad86c;', 'unsigned char DAT_011ad86c = 1;')
    s = edit(s, 'extern GlobalObject_0045cfe0 g_011c63cc;', 'extern Setting g_011c63cc;')
    s = block(s, 'struct LandscapeHeightQuery : TES\n', '// @fnv 0x004572e0', 'int FloatToInt(float);\n')
    s = edit(s, 'bool LandscapeHeightQuery::GetLandHeightAt(', 'bool TES::GetLandHeightAt(')
    s = edit(s, '_TruncateFloatToInt(coord.', 'FloatToInt(coord.', 2)
    s = edit(s, '_TruncateFloatToInt(aCoord->', 'FloatToInt(aCoord->', 2)
    s = edit(s, '    height = DAT_01017824;', '    height = -2048.f;')
    s = edit(s, 'this->FUN_00451900(icellX, icellY)', 'reinterpret_cast<TESCoordinateLookup*>(this)->FindCell(icellX, icellY)')
    s = block(s, 'namespace fnv_00457be0 {', '}  // namespace fnv_00457be0', '')
    s = edit(s, '}  // namespace fnv_00457be0', '#include "fnv_win32_start_models.inl"')
    s = block(s, 'struct Grid4512\n', 'struct WaterCellSearch : TES\n',
              '#include "fnv_win32_grid_reload.inl"\n\n')
    # Keep the cell-script import explicit until the scripted-reference
    # iteration in the native cell implementation has been checked.
    s = block(s, 'struct QuestCellGrid : GridCellArray\n', 'struct Q455490Lock\n', '')
    s = edit(s, 'bool __fastcall TESObjectCELL_GetAttached(void*);\n', '')
    s = block(s, 'struct QuestCellUpdate : TES\n', '// Under a lock, runs scripts',
              '}  // namespace fnv_00455490\n\n')
    i = s.index('void QuestCellUpdate::TES_RunScripts()')
    end = s.index('}  // namespace fnv_00455490', i)
    body = s[i:end]
    body = edit(body, 'void QuestCellUpdate::TES_RunScripts()\n{',
                'void TES::RunScripts()\n{\n    using namespace fnv_00455490;')
    body = edit(body, 'GetInteriorCell()->RunScripts(0, 0);',
                'reinterpret_cast<Q455490Cell*>(GetInteriorCell())->RunScripts(0, 0);')
    body = edit(body, 'g_dataHandler455490->GetQuestList()', '::g_dataHandler->GetQuestList()')
    body = edit(body, 'g_011c63cc_455490.Int()', '::g_011c63cc.Int()', 2)
    body = edit(body, 'TESObjectCELL_GetAttached(pCell)',
                'reinterpret_cast<TESObjectCELL*>(pCell)->cCellState == 6')
    body = edit(body, '*(*(QuestCellGrid**)((char*)this + 0x8))->Get(uiX, uiY)',
                'reinterpret_cast<Q455490Cell*>(pGridCellA->Get(uiX, uiY)->pCell)')
    s = s[:i] + body + s[end + len('}  // namespace fnv_00455490'):]
    s = edit(s, 'extern bool g_455490_busy;', 'static bool g_455490_busy = false; // 011C3ED1')
    s = edit(s, 'extern TESDataHandler* g_dataHandler455490;\nextern Q455490Setting g_011c63cc_455490;\n', '')
    s = block(s, 'namespace fnv_0062f460 {', '}  // namespace fnv_0062f460', '')
    return edit(s, '}  // namespace fnv_0062f460', '#include "fnv_win32_exterior_water.inl"')
