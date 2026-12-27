"""Route the 46 verified Win32 Actor radius calls to the float-returning method."""
from x86_doors import AI, SHARED, edit


def port_actor_radius(text, path):
    if path == 'include/Actor.h':
        return edit(text, '    float FUN_008be1b0();', '    float GetPathingRadius();')
    if path == AI + 'actor.cpp':
        text = edit(text, '((::Actor*)tmp)->FUN_008be1b0()', '((::Actor*)tmp)->GetPathingRadius()')
        for prefix in ('&location6, ', 'length3 < ', 'kDirection * ', '() + '):
            text = edit(text, prefix + 'FUN_008be1b0()',
                        prefix + 'reinterpret_cast<::Actor*>(this)->GetPathingRadius()')
    if path == AI + 'movement/detailedactorpathhandler_o2_variant_od_oy_noo2_variant.cpp':
        text = '#include "../../../../include/Actor.h"\n' + text
        return edit(text, 'actor->Radius()', 'reinterpret_cast<::Actor*>(actor)->GetPathingRadius()', 3)
    if path == AI + 'movement/detailedactorpathhandler.cpp':
        text = edit(text, '(*(Actor**)((char*)this + 4))->FUN_008be1b0()',
                    '(*(Actor**)((char*)this + 4))->GetPathingRadius()', 5)
        text = edit(text, 'pAvoidActor->ProcessCoverLOSResult()', 'pAvoidActor->GetPathingRadius()')
        text = edit(text, 'pavoidActor->FUN_008be1b0()', 'pavoidActor->GetPathingRadius()')
    if path == AI + 'combat/combatstate.cpp':
        text = edit(text, 'actor13->Radius()', 'reinterpret_cast<::Actor*>(actor13)->GetPathingRadius()', 3)
    if path == AI + 'combat/combatproceduremove.cpp':
        return edit(text, 'a->FUN_008be1b0()', 'a->GetPathingRadius()')
    if path == SHARED + 'aiformulas.cpp':
        return edit(text, 'follower->FUN_008be1b0()', 'follower->GetPathingRadius()')

    sites = {
        AI + 'actor.cpp': {'g_011dea3c': 1, 'currentActor': 1},
        AI + 'combat/combatgroup.cpp': {'memberActor3': 1},
        AI + 'combat/combatprocedureattackmelee.cpp': {'actor2': 1},
        AI + 'combat/combatstate.cpp': {'A9': 1, 'actor': 2, 'pkAlly': 1, 'pkOwner': 1,
                                       'pActor': 1, 'pActorOld': 1},
        AI + 'highprocess.cpp': {'pActorA': 1},
        AI + 'movement/detailedactorpathhandler.cpp': {
            '((PathAngleActor*)pActor)': 3, 'g_thePlayer': 1, 'obstacle': 1, 'current': 4, 'apOtherActor': 1,
        },
        'src/staging/blk_00980000_od.cpp': {'best20': 1, 'actor15': 2, 'other': 1},
    }
    for receiver, count in sites.get(path, {}).items():
        text = edit(text, receiver + '->FUN_008be1b0()',
                    f'reinterpret_cast<::Actor*>({receiver})->GetPathingRadius()', count)
    return text
