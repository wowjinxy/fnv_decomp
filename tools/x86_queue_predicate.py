"""Narrowly bind 008C7AA0's verified bool/AL calls in the Win32 tree."""
from x86_doors import edit

PREDICATE = '::AILinearTaskThreadManager_ShouldQueue3DTask()'
# The addresses are call instructions in the PC image, not function starts.
SITES = {
    'src/fallout/ai/actor.cpp': [('bool __cdecl IsConditionMet', 1)],  # 8A1A97
    'src/fallout/ai/combat/muzzleflash.cpp': [('bool __cdecl IsConditionMet', 1)],  # 9BAE44
    'src/fallout/ai/movement/actormover.cpp': [
        ('extern bool SpecialMovement', 1), ('bool IsConditionMet', 1)],  # 9DD6E4/9DF019
    'src/fallout/interface/interface.cpp': [('bool __cdecl IsConditionMet', 1)],  # 7094D1
    'src/fallout/magic/activeeffect.cpp': [('bool __cdecl IsConditionMet', 1)],  # 804833
    'src/fallout/magic/magicshaderhiteffect.cpp': [('bool IsConditionMet', 1)],  # 8209BC
    'src/fallout_shared/bgsopencloseform.cpp': [
        ('bool IsConditionMet', 1), ('bool ShouldQueue', 2)],  # 47AEF0/47AD92/47AE85
    'src/fallout_shared/bipedanim.cpp': [('bool __cdecl IsConditionMet', 1)],  # 4AB03F
    'src/fallout_shared/tesobjectrefr.cpp': [
        ('bool __cdecl IsConditionMet', 1), ('bool threaded', 5)],  # 56734E and 573800's five calls
    'src/staging/blk_009a0000_od.cpp': [('bool __cdecl CalleeC', 1)],  # 9A3E04
}


def queue_predicate(s, path):
    if path not in SITES:
        return s
    for decl, count in SITES[path]:
        s = edit(s, decl + '();\n', '')
        # Leave AIThreadManager::IsConditionMet() alone: it returns a
        # reference to exclude, not the worker scheduling decision.
        old = decl.split()[-1] + '()'
        prefix = 'if (!' if 'if (!' + old in s else 'if ('
        s = edit(s, prefix + old, prefix + PREDICATE, count)
    header = '#include "fnv_native_ai.h"\n'
    return s if header in s else header + s
