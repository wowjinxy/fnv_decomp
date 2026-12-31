"""Win32: 011F1708 contains one combat dialogue manager, not per-caller views."""
from x86_combat_targets import ARRAY, ISO, MAIN, USERS, replace

AI = 'src/fallout/ai/'
COMBAT = AI + 'combat/'
HEADER = '#include "fnv_win32_combat_dialogue.h"\n'

# PC sites that load the manager into ECX and call 00983970, not 009839B0.
CONTROLLERS = {
    COMBAT + 'combatprocedureattackgrenade.cpp': (
        ('GlobalObj', 'DAT_011f1708', 'CombatDialogueManager_StartDialogue', 'm_04', 2),),
    COMBAT + 'combatprocedureattackmelee.cpp': (
        ('GlobalObj', 'DAT_011f1708', 'CombatDialogueManager_StartDialogue', 'm_04', 2),
        ('xMgr', 'xCombatMgr', 'Notify', 'm_pCtx', 1)),
    COMBAT + 'combatprocedureattackranged.cpp': (
        ('RManager', 'DAT_011f1708', 'Notify', '((RContext*)self->pCombatController)', 2),),
    COMBAT + 'combatprocedureevade.cpp': (
        ('EvadeManager', 'DAT_011f1708', 'CombatDialogueManager_StartDialogue', 'context', 1),),
    COMBAT + 'combatstate.cpp': (
        ('UpdateManager', 'DAT_011f1708', 'Notify', 'controller', 1),),
    AI + 'combatcontroller.cpp': (
        ('void', 'DAT_011f1708', 'CombatDialogueManager_StartDialogue', 'this', 2),),
}

LIFETIME = '''P029Manager* g_combatDialogue = nullptr;

// One byte, no constructor writes; never replace a live manager.
// @fnv 0x00983910
void __cdecl EnsureGlobalAllocated()
{
    if (!g_combatDialogue)
        g_combatDialogue = new P029Manager;
}

// Use the game's unsized deallocator even for a null slot.
extern "C" void __cdecl Deallocate(void*);
// @fnv 0x00983940
void __cdecl FreeGlobalPointer()
{
    Deallocate(g_combatDialogue);
    g_combatDialogue = nullptr;
}
'''


def controller_calls(text, path):
    for view, name, method, arg, count in CONTROLLERS[path]:
        text = replace(text, f'extern {view}* {name};', '')
        receiver = '((Manager80830*)DAT_011f1708)' if view == 'void' else name
        controller = 'this' if arg == 'this' else f'reinterpret_cast<::CombatController*>({arg})'
        text = replace(text, f'{receiver}->{method}({arg},',
                       f'::g_combatDialogue->StartDialogue({controller},', count)
    return text


def speaker(text, old, arg, count=1):
    return replace(text, old, '::g_combatDialogue->TryStartDialogue('
                   f'reinterpret_cast<::P029Actor*>({arg}),', count)


def combat_dialogue(text, path):
    if path == COMBAT + 'combatdialoguemanager.cpp':
        start = text.index('struct CombatDialogueHandler\n{')
        text = text[:start] + text[text.index('// Starts dialogue', start):]
        text = replace(text, 'CombatDialogueHandler::CombatDialogueManager_StartDialogue(',
                       'P029Manager::StartDialogue(')
        text = replace(text, 'TryStartDialogue(apCombatController->GetFieldBC(),',
                       'TryStartDialogue(reinterpret_cast<P029Actor*>(apCombatController->GetFieldBC()),')
        text = replace(text, 'abInterrupt, apCombatController);',
                       'abInterrupt, reinterpret_cast<P029Input*>(apCombatController));')
    elif path == COMBAT + 'combatmanager.cpp':
        text = replace(text, 'void __cdecl EnsureGlobalAllocated();', '')
    elif path in CONTROLLERS:
        text = controller_calls(text, path)
    elif path == USERS:
        start = text.index('extern void* DAT_011f1708;')
        end = text.index('struct FUN_00984270_Class', start)
        if text[start:end].count('DAT_011f1708') != 9 or text[start:end].count('// @fnv ') != 2:
            raise ValueError('Recheck 00983910/40')
        text = text[:start] + LIFETIME + '\n' + text[end:]
        text = replace(text, 'extern unsigned DAT_011f170c;', 'static unsigned DAT_011f170c = 0;')
        text = speaker(text, '((Manager_98d030*)DAT_011f1708)->Notify(target,', 'target', 2)
    elif path in (MAIN, ISO, ARRAY):
        if path == ARRAY:
            text = replace(text, 'extern GroupNotification* DAT_011f1708;', '')
            text = replace(text, 'using fnv_00967da0::DAT_011f1708;', '')
            text = speaker(text, 'DAT_011f1708->TryStartDialogue(l,', 'l')
        else:
            text = replace(text, 'extern Manager* DAT_011f1708;', '', 2)
            if path == MAIN:
                for name in ('bestLocal4', 'actor'):
                    text = speaker(text, f'DAT_011f1708->TryStartDialogue({name},', name, 2)
    elif path == AI + 'actor.cpp':
        for view in ('MgrObj', 'DialogueMgr', 'HEventMgr', 'void'):
            text = replace(text, f'extern {view}* DAT_011f1708;', '')
        text = speaker(text, 'DAT_011f1708->TryStartDialogue((Actor*)this,', 'this')
        text = speaker(text, 'DAT_011f1708->TryStartDialogue(this,', 'this', 2)
        text = replace(text, 'apData->attacker, 2, 2, 1, reaction);',
                       'apData->attacker, 2, 2, 1, reinterpret_cast<::P029Input*>(reaction));')
        text = speaker(text, '((KillSupport::Glob983*)KillSupport::DAT_011f1708)->TryStartDialogue(this,', 'this', 2)
    elif path == AI + 'playercharacter.cpp':
        text = replace(text, 'extern ThingX* xpThing;', '')
        text = speaker(text, 'xpThing->Notify(xpPlayer,', 'xpPlayer')
    else:
        return text
    if any(name in text for name in ('DAT_011f1708', 'xpThing', 'xCombatMgr')):
        raise ValueError(f'Recheck dialogue receiver in {path}')
    return HEADER + text
