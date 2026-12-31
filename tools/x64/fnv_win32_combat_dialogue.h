#pragma once

class CombatController;
struct P029Actor;
struct P029Input;

// CombatDialogueManager: controller-taking entry (00983970) and explicit
// speaker/target entry (009839B0). The cooldown is not an instance field.
struct P029Manager
{
    bool StartDialogue(CombatController*, int, int, bool);
    bool TryStartDialogue(P029Actor*, void*, int, int, bool, P029Input*);
};
static_assert(sizeof(P029Manager) == 1);

extern P029Manager* g_combatDialogue;
void __cdecl EnsureGlobalAllocated();
void __cdecl FreeGlobalPointer();
