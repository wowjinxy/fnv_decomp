"""Win32 request lock state: building it from an actor is not record assignment."""
from x86_doors import edit


def port_actor_lock(s, path):
    if path == 'include/PathingRequest.h':
        s = edit(s, '    void FUN_006e2b20(void*);', '    void SetActorLockData(Actor*);')
    if path == 'src/fallout_shared/doorlock.cpp':
        s = edit(s, '#include "../../include/PathingActorData.h"',
                 '#include "../../include/PathingActorData.h"\n#include "../../include/PathingRequest.h"')
        start = s.index('// Copy-assigns another actor')
        end = s.index('// @fnv 0x0073cb80', start)
        s = s[:start] + '''static_assert(offsetof(PathingRequest, PathingActorState) == 0x5C);
static_assert(sizeof(ActorData) == 12);

// @fnv 0x006e2b20
void PathingRequest::SetActorLockData(Actor* actor)
{
    PathingActorState.CopyFrom(ActorData(actor));
}

// Same three stores as 00502630. The trailing padding is not assigned.
PathingActorData& PathingActorData::operator=(const PathingActorData& other)
{
    m_pActorBaseFormItem = other.m_pActorBaseFormItem;
    m_pInventoryChangesValue = other.m_pInventoryChangesValue;
    m_bCanIgnoreLocks = other.m_bCanIgnoreLocks;
    return *this;
}

''' + s[end:]
    if path == 'src/staging/blk_006e0000_od.cpp':
        start = s.index('struct Copy9\n')
        end = s.index('// @fnv 0x006e29b0', start)
        s = s[:start] + s[end:]
        s = edit(s, '((Copy9*)((char*)this + 0x5c))->FUN_00502630(reinterpret_cast<const Copy9*>(a1));',
                 'PathingActorState = *a1;')
    if path == 'src/fallout_shared/pathfinding/pathbuilder.cpp':
        s += '''
const PathingActorData* PathingRequest::GetActorLockData() const
{
    return &PathingActorState;
}
'''
    if path == 'src/fallout/ai/movement/actormover.cpp':
        s = edit(s, '*(PathingActorData*)this = *(PathingActorData*)apActor;',
                 'reinterpret_cast<::PathingRequest*>(this)->SetActorLockData(apActor);')
        s = edit(s, '*(PathingActorData*)(unsigned int)(PathingRequest*)spCurrentRequest =\n'
                 '            *(PathingActorData*)pActor;', 'spCurrentRequest->SetActorLockData(pActor);')
        s = edit(s, 'spCurrentRequest.operator->()->FUN_006e2b20(pActor);',
                 'spCurrentRequest->SetActorLockData(pActor);', 2)
        s = edit(s, '(*(NiPointer<PathRequest>*)&spCurrentRequest).operator->()->Update(((PathActor_actormover*)pActor));',
                 'spCurrentRequest->SetActorLockData(pActor);', 2)
        s = edit(s, '((loadpath::Request*)*(NiPointer<loadpath::Request>*)&spCurrentRequest)->Attach(pActor);',
                 'spCurrentRequest->SetActorLockData(pActor);')
        s = edit(s, '((BackgroundPathRequest14*)(*(NiPointer<BackgroundPathRequest14>*)&spCurrentRequest))'
                 '->FUN_006e2b20(((MobileObject_Helper*)pActor));', 'spCurrentRequest->SetActorLockData(pActor);')
        s = edit(s, 'solution4.FUN_006e2b20(((Actor13*)pActor));',
                 'static_assert(sizeof(solution4) == sizeof(::PathingRequest));\n'
                 '        reinterpret_cast<::PathingRequest*>(&solution4)->SetActorLockData(pActor);')
    return s
