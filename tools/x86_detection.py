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
