"""Use the shared Win32 process manager at the verified 011E0E80 sites."""
from x86_doors import AI, SHARED, edit
from x86_process_phases import FRAME

COMBAT = AI + 'combat/combatutilities.cpp'
CASTER = 'src/fallout/magic/magiccaster.cpp'
TELE = 'src/fallout/magic/telekinesiseffect.cpp'
WORLD = SHARED + 'tes.cpp'
OLD = 'extern int DAT_011e0e80;\n'
OWNER = 'extern ProcessLists g_processLists; // 011E0E80\n'
ARRAY = '::g_processLists.m_kMobileObjectProcessList'


def process_receivers(s, path):
    if path in (COMBAT, CASTER):
        # 00717E50 returns this + 4, not a position or topic array.
        s = edit(s, OLD, '#include "ProcessLists.h"\n' + OWNER +
                 'static_assert(offsetof(ProcessLists, m_kMobileObjectProcessList) == 4);\n')
        if path == CASTER:
            return edit(s, '(MobileObjectProcessArray*)((TgtOps*)&DAT_011e0e80)->GetPosition()',
                        '&' + ARRAY)
        s = edit(s, 'ContNode* __fastcall FUN_00717e50(void* p);\n', '')
        s = edit(s, '    Actor* actorAt4 = 0;', '    MobileObject* actorAt4 = nullptr;')
        base = '((TopicInfoArray*)FUN_00717e50(&DAT_011e0e80))->'
        s = edit(s, base + 'ProcessArray_GetProcessLevelTail(0)', ARRAY + '.GetTail(PROCESS_TYPE_PROCESS_TYPE_HIGH)')
        s = edit(s, base + 'ProcessArray_GetItem(i)', ARRAY + '.GetItem(i)')
        return edit(s, 'cand7 = actorAt4;', 'cand7 = static_cast<Actor*>(actorAt4);')
    if path == TELE:
        s = edit(s, OLD, 'class ProcessLists;\n' + OWNER)
        return edit(s, '&DAT_011e0e80', '&::g_processLists', 2)
    if path == FRAME:
        # 0086E95B uses the same world and aggregate flag test as startup.
        # The second check at 0086E973 reads *only* the +52h flag.
        s = edit(s, '''struct FUN_0086ef70_Class
{
    char TES_CellTestRunning2();
};''', '''static_assert(offsetof(TES, bRunningCellTests) == 0x51);
static_assert(offsetof(TES, bRunningCellTests2) == 0x52);''')
        s = edit(s, '''char FUN_0086ef70_Class::TES_CellTestRunning2()
{
    return *(char*)((char*)this + 0x52);
}''', '''bool TES::CellTestRunning2()
{
    return bRunningCellTests2;
}''')
        s = edit(s, '    bool TES_CellTestRunning();\n    bool TES_CellTestRunning2();\n', '')
        s = edit(s, 'DAT_011dea10->TES_CellTestRunning() && !DAT_011dea10->TES_CellTestRunning2()',
                 'FnvStartup::CellTestRunning(::g_TES) && !::g_TES->CellTestRunning2()')
        s = edit(s, 'DAT_011dea10->TES_TestAllCells(0);',
                 'reinterpret_cast<Service*>(::g_TES)->TES_TestAllCells(0);')
        # The later Extra86 declaration belongs to a different scope.
        s = edit(s, OLD + 'extern TESWorldSpace*', 'extern TESWorldSpace*')
        for name in ('ProcessLists_ChangeProcessLevelTempList', 'ProcessLists_UpdateProcessLists'):
            s = edit(s, name + '(&DAT_011e0e80);', name + '(&::g_processLists);')
        s = edit(s, '''struct ShadowActors
{
    ShadowActor** TESDataHandler_GetFactions();
    int MissileProjectile_GetImpactResult();
};''', '''static_assert(offsetof(ProcessLists, m_apActorCache) == 0x88);
static_assert(offsetof(ProcessLists, m_iActorCount) == 0x150);''')
        s = edit(s, 'ShadowActor** actors8 = ((ShadowActors*)&DAT_011e0e80)->TESDataHandler_GetFactions();',
                 'auto* actors8 = ::g_processLists.m_apActorCache;')
        s = edit(s, '((ShadowActors*)&DAT_011e0e80)->MissileProjectile_GetImpactResult()',
                 '::g_processLists.m_iActorCount')
        return edit(s, 'ShadowActor* actor = actors8[i];',
                    'ShadowActor* actor = reinterpret_cast<ShadowActor*>(actors8[i]);')
    if path == WORLD:
        s = edit(s, OLD, '', 2)
        header = '#include "../../include/ProcessLists.h"\n'
        s = edit(s, header, header + OWNER)
        s = edit(s, '((ProcessLists*)&DAT_011e0e80)->RemoveActorFromTempChangeList(',
                 '::g_processLists.RemoveActorFromTempChangeList(')
        s = edit(s, 'ProcessLists_PostProcessProjectiles((char*)&DAT_011e0e80);',
                 'ProcessLists_PostProcessProjectiles(reinterpret_cast<char*>(&::g_processLists));')
        s = edit(s, 'the listener and DAT_011e0e80.', 'the listener and projectiles.')
        return edit(s, '&DAT_011e0e80', '&::g_processLists', 3)
    return s
