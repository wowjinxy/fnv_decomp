"""Win32: actor stop requests and the mover's distinct path-state transitions."""
from x86_doors import edit


AI = 'src/fallout/ai/'
ACTOR = AI + 'actor.cpp'
MOVER = AI + 'movement/actormover.cpp'
DIALOG = 'src/fallout/interface/menus/dialogmenu.cpp'

# Only these parameterless calls go to 008B3AB0. Keep facial animation
# StopMoving(bool), ForceStopMoving and the mover's own StopMoving separate.
CALLS = {
    ACTOR: {
        '008a6ce0': ('StopMoving_008b3ab0', 'this'),
        '008860d0': ('StopMoving_008b3ab0', 'this'),
    },
    AI + 'combat/combatprocedurebeincover.cpp': {'009d25b0': ('actor_->StopMoving', 'actor_')},
    AI + 'combat/combatproceduremove.cpp': {'009d6ca0': ('actorsB->Stop', 'actorsB')},
    AI + 'highprocess.cpp': {
        '008feab0': ('reinterpret_cast<Cl_008b3ab0*>(apActor)->StopMoving_008b3ab0', 'apActor'),
    },
    AI + 'lowprocess.cpp': {'00912150': ('((FUN_008b3ab0_shell*)apActor)->StopMoving_008b3ab0', 'apActor')},
    AI + 'middlehighprocess.cpp': {
        '009213e0': ('apActor->StopMoving_008b3ab0', 'apActor'),
        '0092ac10': ('((TimerTail*)apActor)->StopMoving_008b3ab0', 'apActor'),
    },
    DIALOG: {
        '00762160': ('actor->StopMoving', 'actor'),
        '00761a20': ('reinterpret_cast<ActorView*>(apSpeaker)->StopMoving', 'apSpeaker'),
    },
    'src/fallout_shared/tesscriptfunctions.cpp': {
        '005ccb20': ('actorSource->StopMoving_008b3ab0', 'actorSource'),
    },
    'src/staging/blk_008c0000_od.cpp': {'008df060': ('actor->StopMoving_008b3ab0', 'actor')},
}


def port_actor_stop(s, path):
    if path == DIALOG:
        s = '#include "Actor.h"\n' + s
    for addr, (old, receiver) in CALLS.get(path, {}).items():
        start = s.lower().index('// @fnv 0x' + addr)
        end = s.index('\n}', start)
        call = f'reinterpret_cast<::Actor*>({receiver})->StopMoving();'
        s = s[:start] + edit(s[start:end], old + '();', call) + s[end:]

    if path == ACTOR:
        s = edit(s, 'void ::Actor::StopMoving_008b3ab0()', 'void ::Actor::StopMoving()')
        s = edit(s, '(*(::ActorMover**)((char*)this + 0x190))->StopMoving();',
                 'pActorMover->StopMoving();')
        return s + '\nstatic_assert(offsetof(Actor, pActorMover) == 0x190);\n'

    count = {
        AI + 'combat/combatprocedureattackmelee.cpp': 2,
        AI + 'highprocess.cpp': 8,
        AI + 'spectatorpackage_od_variant.cpp': 1,
    }.get(path)
    if count:
        s = edit(s, '->StopMoving_008b3ab0();', '->StopMoving();', count)
    if path != MOVER:
        return s

    # 009DD0A0 requests a stop; 009DD150 also occurs on its own.
    s = edit(s, 'FUN_009dd0a0();', 'StopMoving();')
    s = edit(s, 'FUN_009dd150();', 'ClearMovementPath();', 2)
    s = edit(s, 'ResetPathing();', 'ClearMovementPath();', 3)
    # 009DE490 takes a byte, not the unresolved SetEnabled(int) overload.
    s = edit(s, 'SetEnabled(1);', 'SetEnabled(true);', 7)
    s = edit(s, 'SetEnabled(0);', 'SetEnabled(false);')
    s = edit(s, 'UpdateMovementStatus(', 'SetEnabled(', 5)
    s = edit(s, 'SetPathFailed(true);', 'SetEnabled(true);', 2)
    s = edit(s, '((ActorMovement::Queue*)&FailedPathDestination)->FUN_006d2c00();',
             'FailedPathDestination.SetUnused();')
    s = edit(s, 'DebugOnStopMoving();', 'FUN_00483710();', 2)
    s = edit(s, 'RefreshMovementState();', 'FUN_00483710();', 2)
    s = edit(s, '((TESForm*)this)->TESForm::ClearData();', 'FUN_00483710();', 3)
    s = edit(s, 'pForm->TESForm::ClearData();', 'reinterpret_cast<ActorMover*>(pForm)->FUN_00483710();')
    return s + '''
// Retail 00483710 is an empty thiscall (save ecx, restore frame, ret).
// No result is consumed by these mover notifications.
void ActorMover::FUN_00483710() {}
static_assert(sizeof(ActorMover) == 0x88);
static_assert(offsetof(ActorMover, m_pPathHandler) == 0x24);
static_assert(offsetof(ActorMover, FailedPathDestination) == 0x44);
static_assert(offsetof(PathingLocation, uiFlags) == 0x26);
static_assert(offsetof(ActorMover, eState) == 0x6C);
static_assert(offsetof(ActorMover, bPathingFailed) == 0x70);
static_assert(offsetof(ActorMover, bStopMovementNextUpdate) == 0x72);
'''
