"""Disambiguate PC 004FD3E0 on TES and CombatController by receiver."""
from x86_doors import AI, SHARED, block, edit


WORLD_READS = {
    'src/bgsterrainnode.cpp': 2,
    'src/fallout/misc/main.cpp': 1,
    SHARED + 'tesdatahandler.cpp': 2,
    SHARED + 'tesobjectrefr.cpp': 1,
    SHARED + 'tesscriptfunctions.cpp': 3,
}


def port_detection(text, path):
    if path == SHARED + 'distant terrain system/bgsterrainmanager.cpp':
        return text + '\n#include "fnv_terrain_root.inl"\n'
    if path == SHARED + 'tes.cpp':
        text = edit(text, 'namespace fnv_00454450 {',
                    '#include "BGSTerrainManager.h"\nnamespace fnv_00454450 {')
        # TES::LeaveInterior, both the first world lookup and 00454A7E.
        text = edit(text, 'ReloadWorld* world = FUN_004fd3e0();',
                    'auto* world = reinterpret_cast<::TES*>(this)->GetParentWorldSpace();')
        text = edit(text, 'world->FUN_00586170()->Update_006fca90(apPos, 15);',
                    'world->GetWorldTerrainManager()->Update_006fca90(*reinterpret_cast<const ::NiPoint3*>(apPos), 15);')
        text = edit(text, 'world->FUN_00586170()->FUN_006fcdb0(apPos);',
                    'world->GetWorldTerrainManager()->UpdateMorphParameters(apPos);')
        return edit(text, 'FUN_004fd3e0()->FUN_00586170()->FUN_00454b70()',
                    'reinterpret_cast<::TES*>(this)->GetParentWorldSpace()->GetWorldTerrainManager()->GetHasLOD()')
    # Only the sites reading the TES singleton (011DEA10).
    if path in (AI + 'playercharacter.cpp', 'src/fallout/audio/falloutaudio.cpp'):
        text = edit(text, 'g_TES->GetLogDate()', 'g_TES->GetSky()')
    if path == SHARED + 'tesconditionfunctions.cpp':
        text = edit(text, '((TES*)g_TES)->GetLogDate()', '((TES*)g_TES)->GetSky()', 2)
    if path == SHARED + 'tesscriptfunctions.cpp':
        text = edit(text, 'reinterpret_cast<TES*>(g_TES)->GetLogDate()',
                    'reinterpret_cast<TES*>(g_TES)->GetSky()', 4)
    if path in (SHARED + 'tesdatahandler.cpp', SHARED + 'teslight.cpp'):
        text = edit(text, 'g_TES->GetPrevPath()', 'g_TES->GetInteriorCell()',
                    2 if path.endswith('/teslight.cpp') else 1)
    if path in WORLD_READS:
        return edit(text, 'g_TES->GetHitSound()', 'g_TES->GetParentWorldSpace()', WORLD_READS[path])
    if path == SHARED + 'tessaveloadgame.cpp':
        return edit(text, 'DAT_011dea10->GetHitSound()', 'DAT_011dea10->GetParentWorldSpace()')
    if path == 'include/CombatProcedureBeInCover.h':
        return edit(text, '    void UpdateCoverState();',
                    '    bool GetBehindCover();\n    void UpdateCoverState();')
    if path == AI + 'combat/combatstate.cpp':
        text = block(text, '// Returns true when state is neither 3 nor 4.',
                     'struct RegionPoint\n', '#include "fnv_combat_detection.inl"\n\n')
        return block(text, 'struct Container\n{\n    bool CombatState_CheckShouldUpdateDetection',
                     'namespace fnv_0099a680 {', '')
    if path in (AI + 'combat/combatgroup.cpp', AI + 'combat/combatgroup_iso_variant.cpp'):
        # 00988A54: the pushes are arguments to the state check, not the getter.
        text = edit(text, 'namespace CombatAssessment {', '''#include "CombatController.h"
#include <cstddef>
static_assert(offsetof(CombatController, pTarget) == 0xc0);
static_assert(offsetof(CombatController, combat) == 0x9c);
namespace CombatAssessment {''')
        text = edit(text, 'CombatState* stateLocal7;', '::CombatController* stateLocal7;')
        text = edit(text, 'stateLocal7 = reinterpret_cast<CombatState*>(memberLocal19->GetCombatController());',
                    'stateLocal7 = memberLocal19->GetCombatController();')
        text = edit(text, 'stateLocal7->CombatController_GetTarget()', 'stateLocal7->pTarget')
        state = 'stateLocal7->CombatController_GetCombatState(memberLocal19, apTarget)'
        if path.endswith('/combatgroup.cpp'):
            state = f'reinterpret_cast<DetectionViewData*>({state})'
        return edit(text, state + '->CombatState_CheckShouldUpdateDetection()',
                    'stateLocal7->combat->CheckShouldUpdateDetection(memberLocal19, apTarget)')
    return text
