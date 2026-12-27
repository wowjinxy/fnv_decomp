"""Verified request accessors and actor movement setup in the Win32 port."""
from x86_doors import edit
from x86_destination import AI, SHARED


def port_request_origin(s, path):
    if path == 'include/PathingRequest.h':
        s = edit(s, '    void SetCanSwim(bool);',
                 '    void SetCanSwim(bool);\n    void SetCanFly(bool);')
    if path == 'include/Actor.h':
        s = edit(s, '    bool DoesFly_0087f390();',
                 '    float GetPathingWidth();\n    bool DoesSwim_0087f350();\n    bool DoesFly_0087f390();')
    if path == SHARED + 'pathingrequest.cpp':
        # The folded +98 byte writer is also used by Caravan cards.
        # Keep their original entry independent from the request class.
        start = s.index('struct FUN_006e2b70_shell : public PathingRequest')
        end = s.index('struct FUN_006e3a80\n', start)
        s = s[:start] + '''static_assert(offsetof(PathingRequest, fActorRadius) == 0x68);
static_assert(offsetof(PathingRequest, fActorHeight) == 0x6C);
static_assert(offsetof(PathingRequest, fInitialPathHeading) == 0x90);
static_assert(offsetof(PathingRequest, bCantOpenDoors) == 0x98);
static_assert(offsetof(PathingRequest, bCanSwim) == 0x9d);
static_assert(offsetof(PathingRequest, bCanFly) == 0x9e);
static_assert(offsetof(PathingRequest, bFirstTangentUsesHeading) == 0xa0);

// 0069EF80. The legacy GetActorRadius in the adjacent unit reads +6C.
float PathingRequest::GetFloatAtOffset68()
{
    return fActorRadius;
}
float PathingRequest::GetFloatAtOffset68() const
{
    return fActorRadius;
}
void PathingRequest::SetCantOpenDoors(bool value)
{
    bCantOpenDoors = value;
}
// @fnv 0x006e2b70
void PathingRequest::SetCanSwim(bool value)
{
    bCanSwim = value;
}
// @fnv 0x006e2bb0
void PathingRequest::SetInitialPathHeading(float heading)
{
    fInitialPathHeading = heading;
    bFirstTangentUsesHeading = true;
}

''' + s[end:]
        start = s.index('struct FUN_006e2b90\n')
        end = s.index('\n}', s.index('void FUN_006e2b90::SetFlag(', start)) + 2
        s = s[:start] + '''// @fnv 0x006e2b90
void PathingRequest::SetCanFly(bool value)
{
    bCanFly = value;
}''' + s[end:]
    if path == AI + 'movement/actormover.cpp':
        start = s.index('struct FUN_006d3ae0\n')
        end = s.index('// @fnv 0x009de060', start)
        s = s[:start] + '''// @fnv 0x006d3ae0
void PathingRequest::FUN_006d3ae0(float value)
{
    fActorRadius = value;
}

''' + s[end:]
        start = s.index('namespace fnv_006e29f0 {')
        keep = s.index('struct FUN_006e29f0_sub\n', start)
        end = s.index('struct FUN_006e29f0_shell\n', keep)
        tail = s.index('namespace fnv_009dbc90 {', end)
        s = s[:start] + 'namespace fnv_006e29f0 {\n' + s[keep:end] + '''}

// @fnv 0x006e29f0
void PathingRequest::InitFromActor(Actor* apActor)
{
    Origin = PathingLocation(static_cast<TESObjectREFR*>(apActor));
    // 010290B8 is the double promotion of the single precision constant.
    FUN_006d3ae0(static_cast<float>(apActor->GetPathingWidth() * static_cast<double>(0.6f)));
    SetActorLockData(apActor);
    SetCanSwim(apActor->DoesSwim_0087f350());
    SetCanFly(apActor->DoesFly_0087f390());
    if (apActor->IsCreature())
    {
        auto* component = reinterpret_cast<fnv_006e29f0::FUN_006e29f0_sub*>(
            reinterpret_cast<char*>(apActor->GetActorBase()) + 0x30);
        SetCantOpenDoors(component->v10());
    }
    SetInitialPathHeading(apActor->GetCurrentTargetDistance(false));
}

''' + s[tail:]
        s = edit(s, '((FUN_006e2b50_shell*)apRequest)\n            ->SetCantOpenDoors(',
                 'apRequest->SetCantOpenDoors(')
        s = edit(s, '((FUN_006e2b70_shell*)apRequest)->SetCanSwim(', 'apRequest->SetCanSwim(')
        s = edit(s, '((FUN_006e2b90*)apRequest)->SetFlag(', 'apRequest->SetCanFly(')
        for old, new in [('FUN_006d3ae0', 'FUN_006d3ae0'), ('SetCantOpenDoors', 'SetCantOpenDoors'),
                         ('SetCanSwim', 'SetCanSwim'), ('FUN_006e2b90', 'SetCanFly')]:
            s = edit(s, 'solution4.' + old + '(', 'reinterpret_cast<::PathingRequest*>(&solution4)->' + new + '(')
    if path == AI + 'actor.cpp':
        s = edit(s, 'bool FUN_0087f350_shell::Actor_DoesSwim()', 'bool ::Actor::DoesSwim_0087f350()')
        start = s.index('struct FloatValueProvider\n', s.index('namespace fnv_008be280 {'))
        end = s.index('// @fnv 0x008be280', start)
        tail = s.index('}  // namespace fnv_008be280', end)
        body = s[end:tail].replace('float FloatValueProvider::Actor_GetWidth()\n{',
                                  'float Actor::GetPathingWidth()\n{\n    using namespace fnv_008be280;')
        body = edit(body, 'CombatLOS**', 'fnv_008be280::CombatLOS**', 3)
        s = s[:start] + '}\n' + body + s[tail + len('}  // namespace fnv_008be280'):]
        start = s.index('namespace fnv_008bb630 {')
        end = s.index('}  // namespace fnv_008bb630', start) + len('}  // namespace fnv_008bb630')
        s = s[:start] + '''static_assert(offsetof(Actor, pActorMover) == 0x190);
// @fnv 0x008bb630
bool Actor::Actor_SetPathfindingFlee(PathingRequest* request)
{
    return pActorMover->SetGoal(request);
}''' + s[end:]
        s = edit(s, 'pathDataB.InitFromActor(reinterpret_cast< ::MoveActor454*>(this));',
                 'pathDataB.InitFromActor(reinterpret_cast<::Actor*>(this));')
        s = edit(s, 'request.PathingRequest_SetOrigin(g_011dea3c);',
                 'reinterpret_cast<::PathingRequest*>(&request)->InitFromActor(reinterpret_cast<::Actor*>(g_011dea3c));')
    if path == AI + 'combat/combatprocedureevade.cpp':
        s = edit(s, 'fleeRequest.PathingRequest::InitFromActor(actor);',
                 'fleeRequest.PathingRequest::InitFromActor(reinterpret_cast<::Actor*>(actor));')
        s = edit(s, 'actor->Actor_SetPathfindingFlee(&fleeRequest)',
                 'reinterpret_cast<::Actor*>(actor)->Actor_SetPathfindingFlee(&fleeRequest)')
        for name in ('SetInitialPathHeading', 'SetCantOpenDoors'):
            s = edit(s, 'fleeRequest.' + name + '(', 'fleeRequest.PathingRequest::' + name + '(')
    if path == AI + 'highprocess.cpp':
        for var, count in (('request', 1), ('move', 2), ('_area', 1)):
            prefix = 'reinterpret_cast<::PathingRequest*>(&' + var + ')->'
            s = edit(s, var + '.PathingRequest_SetOrigin(actor);',
                     prefix + 'InitFromActor(reinterpret_cast<::Actor*>(actor));', count)
            s = edit(s, var + '.SetCantOpenDoors(', prefix + 'SetCantOpenDoors(', count)
            s = edit(s, var + '.SetInitialPathHeading(', prefix + 'SetInitialPathHeading(',
                     4 if var == 'move' else 1)
    if path == AI + 'spectatorpackage_od_variant.cpp':
        s = '#include "fnv_spectator_path.h"\n' + s
        start = s.index('namespace fnv_009f8300 {')
        end = s.index('}  // namespace fnv_009f8300', start) + len('}  // namespace fnv_009f8300')
        s = s[:start] + '''// @fnv 0x009f8300
NiPoint3 SpectatorPathView::GetEventCenter() const
{
    return eventCenter;
}''' + s[end:]
        start = s.index('struct FUN_009f8570_class\n')
        end = s.index('// @fnv 0x009f8570', start)
        s = s[:start] + 'static_assert(sizeof(FUN_006e3850) == 0x18);\n' + s[end:]
        start = s.index('FUN_006e3850* __thiscall FUN_009f8570_class::SpectatorPackage_CreateAvoidNodeArray()')
        end = s.index('\n}', start)
        body = s[s.index('\n{', start):end]
        body = edit(body, 'reinterpret_cast<char*>(this) + 0xa0', 'threats', 2)
        body = edit(body, 'return output;', 'return reinterpret_cast<PathingAvoidNodeArray*>(output);')
        s = s[:start] + 'PathingAvoidNodeArray* SpectatorPathView::CreateAvoidNodeArray()' + body + s[end:]
    if path == AI + 'highprocess_rtti_variant.cpp':
        s = '#include "fnv_spectator_path.h"\n#include "PathingRequestHide.h"\n' + s
        start = s.index('struct Location\n')
        end = s.index('struct System\n', start)
        s = s[:start] + s[end:]
        for decl in ('NiPoint3 SpectatorPackage_GetEventCenter()', 'int SpectatorPackage_CreateAvoidNodeArray()',
                     'float BGSProjectile_GetMuzzleFlashDuration()'):
            s = edit(s, '    ' + decl + ';\n', '')
        s = edit(s, '    NiPoint3 pointSlot13 = package->SpectatorPackage_GetEventCenter();',
                 '    auto* spectator = reinterpret_cast<SpectatorPathView*>(package);\n'
                 '    NiPoint3 pointSlot13 = spectator->GetEventCenter();')
        s = edit(s, '            PackagePathing::Request requestSlot13;',
                 '            static_assert(sizeof(PathingRequestHide) == 0xdc);\n'
                 '            PathingRequestHide requestSlot13;')
        s = edit(s, 'requestSlot13.PathingRequest_SetOrigin(apActor);', 'requestSlot13.InitFromActor(apActor);')
        start = s.index('            requestSlot13.SetPathingLocation(')
        end = s.index('                return;', start)
        s = s[:start] + '''            requestSlot13.ThreatLocation = PathingLocation(spectator->GetEventCenter(),
                                                          static_cast<TESObjectREFR*>(apActor));
            requestSlot13.fMinHideDistance = static_cast<float>(spectator->distance + 128.0);
            requestSlot13.SetCenterRadius(64.0f);
            // 006D61E0 assigns the raw return into the owning NiPointer at +94.
            requestSlot13.SetAvoidNodeArray(reinterpret_cast<BSSimpleArray<void*, 1024>*>(
                spectator->CreateAvoidNodeArray()));
            if (!apActor->Actor_SetPathfindingFlee(&requestSlot13))
''' + s[end:]
    return s
