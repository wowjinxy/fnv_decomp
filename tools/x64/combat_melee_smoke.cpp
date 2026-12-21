// Win32 only. Actor input and distance-query observations live in this test,
// never in the game build. The procedures and their getters come from source.
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "Actor.h"
#include "PathingSolution.h"
#include "ActorPathingMessage.h"
#include "PacketNodeRecord.h"
#include "PathingGraphNode.h"
#include "VirtualActorPathHandler.h"
#include <cmath>
#include "PlayerMover.h"
#include "PathingRequest.h"
#include "CombatController.h"
#include "CombatProcedureAttackMelee.h"
#include "CombatDistance.h"
#include "LengthCheck.h"

static_assert(sizeof(void*) == 4 && offsetof(CombatProcedureAttackMelee, fFacingTargetDistance) == 0x5c);
static_assert(offsetof(CombatProcedure, pCombatController) == 4);

namespace {
struct Body {
    alignas(Actor) unsigned char storage[sizeof(Actor)]{};
    NiPoint3 position;
    Actor* actor() { return reinterpret_cast<Actor*>(storage); }
};
Body attacker{}, target{};
unsigned queries, headings;
float headingX, headingZ;

NiPoint3* __fastcall position(Actor* self)
{
    assert(self == attacker.actor() || self == target.actor());
    return self == target.actor() ? &target.position : &attacker.position;
}

void __fastcall heading(Actor* self, void*, NiPoint3& out)
{
    assert(self == target.actor());
    ++headings;
    out.x = headingX;
    out.y = 0;
    out.z = headingZ;
}

int sitState;
unsigned sitQueries;
int __fastcall sitSleep(Actor* self)
{
    assert(self == target.actor());
    ++sitQueries;
    return sitState;
}

// Qualified calls let the fixture exercise the real slot bodies.
void __fastcall forceMode(ActorMover* self, void*, unsigned mode)
{
    self->ActorMover::ForceMoveMode(mode);
}

unsigned int __fastcall actorMode(ActorMover* self)
{
    return self->ActorMover::GetMoveMode();
}

unsigned int __fastcall playerMode(ActorMover* self)
{
    return static_cast<PlayerMover*>(self)->PlayerMover::GetMoveMode();
}
}

float __cdecl CombatUtilities_GetDistanceBetweenFacingActors(Actor* first, Actor* second, bool melee)
{
    assert(first == attacker.actor() && second == target.actor() && !melee);
    ++queries;
    return 5.0f;
}

#include "melee_bodies.inl"

static void testDestinations()
{
    static_assert(offsetof(ActorMover, FailedPathDestination) == 0x44);
    static_assert(sizeof(PathingLocation) == 0x28 && sizeof(PathingRequest) == 0xb0);
    alignas(PathingRequest) unsigned char bytes[sizeof(PathingRequest)];
    auto* request = reinterpret_cast<PathingRequest*>(bytes);
    alignas(ActorMover) unsigned char actorBytes[sizeof(ActorMover)]{};
    auto* controller = reinterpret_cast<ActorMover*>(actorBytes);
    auto& failed = controller->FailedPathDestination;
    for (unsigned i = 0; i < 256; ++i)
    {
        std::memset(bytes, 0xa5, sizeof(bytes));
        bytes[0x34 + 0x26] = failed.uiFlags = static_cast<unsigned char>(i);
        assert(request->Destination.QUnused() == ((i & 2) != 0));
        assert(controller->GetPathingLocation() == ((i & 2) ? nullptr : &failed));
        request->PathingRequest_SetNoDestination();
        request->PathingRequest_SetNoDestination();
        for (unsigned j = 0; j < sizeof(bytes); ++j)
            assert(bytes[j] == (j == 0x34 + 0x26 ? (i | 2) : 0xa5));
        failed.SetUnused();
        assert(failed.uiFlags == (i | 2) && !controller->GetPathingLocation());
    }
}

static void testPathReplies()
{
    // These observed inputs retain one reference each throughout the handoff.
    alignas(PathingSolution) unsigned char a[sizeof(PathingSolution)]{}, b[sizeof(PathingSolution)]{};
    auto* first = reinterpret_cast<PathingSolution*>(a);
    auto* second = reinterpret_cast<PathingSolution*>(b);
    first->m_uiRefCount = second->m_uiRefCount = 1;
    alignas(ActorMover) unsigned char storage[sizeof(ActorMover)]{};
    auto* mover = reinterpret_cast<ActorMover*>(storage);
    Body owner{};
    owner.actor()->pActorMover = mover;
    assert(owner.actor()->IsPathingComplete() && !mover->HasPathingSolution());
    {
        ActorPathingMessage reply;
        assert(reply.msgType == -1 && !reply.spSolution);
        ActorPathingMessage ok(PATHING_MESSAGE_TYPE_PMT_OK, NiPointer<PathingSolution>(first));
        assert(ok.msgType == 0 && first->GetRefCount() == 2);
        reply = ok;
        reply = ok;
        assert(reply.spSolution.operator->() == first && first->GetRefCount() == 3);
        mover->spCurrentPath = reply.spSolution;
        assert(first->GetRefCount() == 4);
        ActorPathingMessage error(PATHING_MESSAGE_TYPE_PMT_ERROR, NiPointer<PathingSolution>(second));
        reply = error;
        assert(reply.msgType == 1 && reply.spSolution.operator->() == second);
        assert(first->GetRefCount() == 3 && second->GetRefCount() == 3);
        mover->spCurrentPath = reply.spSolution;
        assert(first->GetRefCount() == 2 && second->GetRefCount() == 4);
    }
    assert(first->GetRefCount() == 1 && second->GetRefCount() == 2);

    // Distinguish unsigned counts from each other, capacities and validity.
    second->member1.SimpleArrayStorage = 71;
    second->member2.SimpleArrayStorage = 53;
    second->member1.iSize = 0x80000005u;
    second->member2.iSize = 19;
    assert(second->GetVirtualNodeCount() == 0x80000005u);
    assert(second->GetNodeCount() == 19);

    for (unsigned mask = 0; mask != 32; ++mask)
    {
        second->member1.iSize = mask & 1;
        second->member1.firstValue = (mask & 2) ? -1 : 0;
        second->member1.secondValue = (mask & 4) ? -1 : 1;
        second->member2.iSize = (mask & 8) ? 2 : 0;
        second->bIncompletePath = (mask & 16) != 0;
        assert(second->GetVirtualNodeCount() == (mask & 1));
        assert(second->GetNodeCount() == ((mask & 8) ? 2u : 0u));
        const bool valid = (mask & 1) && (mask & 14);
        assert(second->PathingSolution_IsValid() == valid);
        assert(mover->HasPathingSolution() == second->bIncompletePath);
        for (int state = 0; state <= 7; ++state)
        {
            mover->eState = state;
            for (unsigned flags = 0; flags != 4; ++flags)
            {
                mover->bWaitingForPath = (flags & 1) != 0;
                mover->bPathingFailed = (flags & 2) != 0;
                const bool complete = !(flags & 1) && (state == 6 || state == 7 || (state != 4 && !valid));
                assert(owner.actor()->IsPathingComplete() == complete);
            }
        }
    }
    assert(second->GetRefCount() == 2);
    mover->spCurrentPath = static_cast<PathingSolution*>(nullptr);
    assert(second->GetRefCount() == 1);
}

static void testPathNodes()
{
    alignas(PacketNodeRecord) unsigned char virtualStorage[4 * sizeof(PacketNodeRecord)]{};
    alignas(PathingGraphNode) unsigned char detailedStorage[3 * sizeof(PathingGraphNode)]{};
    alignas(PathingSolution) unsigned char rawSolution[sizeof(PathingSolution)]{};
    auto* path = reinterpret_cast<PathingSolution*>(rawSolution);
    auto* v = reinterpret_cast<PacketNodeRecord*>(virtualStorage);
    auto* d = reinterpret_cast<PathingGraphNode*>(detailedStorage);
    path->m_uiRefCount = 1;
    path->member1.pBuffer = v;
    path->member2.pBuffer = d;
    path->member1.SimpleArrayStorage = 4;
    path->member2.SimpleArrayStorage = 3;
    assert(path->ComputeVirtualPathLength() == 0 && path->GetTotalPathLength() == 0);
    assert(path->ComputeSplineLength(0) == 0);

    path->member1.iSize = 3;
    path->member2.iSize = 2;
    for (unsigned i = 0; i < 4; ++i)
    {
        // GetAt indexes storage, including the spare slot beyond the logical end.
        assert(reinterpret_cast<void*>(path->GetVirtualNode(i)) == virtualStorage + 48 * i);
        assert(path->member1.GetAt(i) == v + i);
    }
    for (unsigned i = 0; i < 3; ++i)
    {
        assert(reinterpret_cast<void*>(path->GetNode(i)) == detailedStorage + 60 * i);
        assert(path->member2.GetAt(i) == d + i);
    }
    assert(path->GetLastVirtualNode() == v + 2);
    v[1].m_pDoorRef = target.actor();
    d[1].Tangent.x = 42;
    d[1].m_pDoorRef = attacker.actor();
    assert(path->GetVirtualNode(1)->m_pDoorRef == target.actor());
    assert(path->GetNode(1)->m_pDoorRef == attacker.actor() && path->GetNode(1)->Tangent.x == 42);
    for (unsigned flags = 0; flags < 256; ++flags)
    {
        v[0].iFlags = d[0].iFlags = flags;
        assert(v[0].VirtualPathingNode_HasActualLocation() == ((flags & 2) != 0));
        assert(v[0].IsTransitionNode() == ((flags & 4) != 0));
        assert(d[0].PathingNode_IsTeleportDoorNode() == ((flags & 3) == 3));
    }

    auto& mid = v[1].Location.Location;
    mid.x = 3; mid.y = 4; mid.z = 12;
    d[1].Location.Location = mid;
    auto& end = v[2].Location;
    end.Location.x = 9; end.Location.y = 12; end.Location.z = -11;
    end.usTriangle = 35;
    end.iCellKey = 0xabc;
    end.uiFlags = 0x65;
    v[0].iFlags = 3;
    v[2].iFlags = 4; // The final node's own flag must not skip the incoming segment.
    assert(path->ComputeVirtualPathLength() == 15);
    v[1].iFlags = 4;
    assert(path->ComputeVirtualPathLength() == 5);
    v[1].iFlags = 0;
    v[0].iFlags = 4;
    assert(path->ComputeVirtualPathLength() == 10);
    assert(path->GetTotalPathLength() == 13);
    assert(path->ComputeSplineLength(0) == 13 && path->ComputeSplineLength(1) == 0);

    alignas(VirtualActorPathHandler) unsigned char rawHandler[sizeof(VirtualActorPathHandler)]{};
    auto* handler = reinterpret_cast<VirtualActorPathHandler*>(rawHandler);
    handler->pActor = target.actor();
    NiPoint3 point;
    point.x = 123;
    assert(!handler->GetPointAtIndex(0, &point) && point.x == 123);
    handler->pCurrentPathingSolution = path;
    assert(!handler->GetPointAtIndex(3, &point) && point.x == 123);
    assert(handler->GetPointAtIndex(1, &point) && point.x == 3 && point.z == 12);
    assert(handler->GetNextPathPoint().x == 3);
    handler->m_uiPathPointIndex = 2;
    assert(handler->GetNextPathPoint().x == 9);
    path->member2.iSize = 0;
    target.position.x = 73;
    assert(handler->GetNextPathPoint().x == 73);
    target.position.x = 0;
    handler->pCurrentPathingSolution = static_cast<PathingSolution*>(nullptr);

    alignas(ActorMover) unsigned char rawMover[sizeof(ActorMover)]{};
    auto* mover = reinterpret_cast<ActorMover*>(rawMover);
    mover->spCurrentPath = path;
    auto& dest = mover->FailedPathDestination;
    static_assert(offsetof(Actor, pActorMover) == 0x190);
    static_assert(sizeof(PathingLocation) == 0x28);
    target.actor()->pActorMover = mover;
    struct { NiPoint3 xyz; unsigned int guard; } goal{point, 0x789abcde};
    dest.unk27 = 0x7e;
    assert(!target.actor()->Actor_GetCurrentPathfindingGoal(&goal.xyz) && goal.xyz.x == 3);
    assert(!target.actor()->Actor_GetCurrentPathfindingGoal(&dest) && dest.usTriangle == 0);
    path->member1.firstValue = -1;
    assert(target.actor()->Actor_GetCurrentPathfindingGoal(&goal.xyz));
    assert(goal.xyz.x == 9 && goal.xyz.y == 12 && goal.xyz.z == -11 && goal.guard == 0x789abcde);
    assert((goal.xyz - mid).NiPoint3_XYLength() == 10); // delta (6, 8, -23)
    assert(target.actor()->Actor_GetCurrentPathfindingGoal(&dest) && dest.usTriangle == 35);
    assert(dest.unk27 == 0x7e && dest.Location.x == 9 && dest.Location.y == 12);
    target.actor()->pActorMover = nullptr;
    dest.ResetLocation();
    assert(dest.usTriangle == 0xffff && dest.Location.z == -11 && dest.iCellKey == 0xabc && dest.uiFlags == 0x65);
    assert(end.usTriangle == 35);
    mover->spCurrentPath = static_cast<PathingSolution*>(nullptr);
    assert(path->GetRefCount() == 1);
}

static void testLengthChecks()
{
    NiPoint3 a, b;
    a.x = 4; a.y = 2; a.z = -9;
    b.x = 1; b.y = -2; b.z = 3;
    const NiPoint3 delta = a - b;
    assert(delta.SqrLength() == 169);
    for (int i = -1; i <= 1; ++i)
    {
        const float limit = 13.0f - i;
        assert(LengthCheck_004b5470(delta, limit) == i);
        assert(LengthCheck(a, b, limit) == i && LengthCheck(b, a, -limit) == i);
    }
    // Rounding each product before the sum loses both unit terms at 4096.
    a.x = 4096; a.y = 1; a.z = 1;
    assert(a.SqrLength() == 16777218.0f);
    assert(static_cast<const NiPoint3&>(a).SqrLength() == 16777218.0f);
}

int main()
{
    testPathReplies();
    testDestinations();
    testLengthChecks();
    // Position and heading callbacks occupy the slots the PC calls.
    void* slots[0x2ac / 4 + 1]{};
    slots[0x1f4 / 4] = reinterpret_cast<void*>(&position);
    slots[0x2ac / 4] = reinterpret_cast<void*>(&heading);
    slots[0x214 / 4] = reinterpret_cast<void*>(&sitSleep);
    auto* table = slots;
    std::memcpy(attacker.storage, &table, sizeof(table));
    std::memcpy(target.storage, &table, sizeof(table));
    testPathNodes();
    alignas(CombatController) unsigned char control[sizeof(CombatController)]{};
    auto* controller = reinterpret_cast<CombatController*>(control);
    alignas(CombatProcedureAttackMelee) unsigned char bytes[sizeof(CombatProcedureAttackMelee)]{};
    auto* proc = reinterpret_cast<CombatProcedureAttackMelee*>(bytes);
    proc->pCombatController = controller;
    controller->m_pkAttacker = attacker.actor();
    proc->fFacingTargetDistance = -1;
    assert(!proc->IsTargetMovingAway());
    controller->pTarget = target.actor();
    assert(!target.actor()->GetActorStateFlags());
    assert(!proc->IsTargetMovingAway());
    static_assert(offsetof(ActorMover, uiPreferredMoveMode) == 0x34);
    static_assert(offsetof(ActorMover, iCachedLastValidMoveMode) == 0x3c);
    static_assert(offsetof(ActorMover, bPathingFailed) == 0x70);
    static_assert(offsetof(ActorMover, bForceMoveMode) == 0x71);
    static_assert(offsetof(ActorMover, uiForcedMoveMode) == 0x38);
    static_assert(sizeof(ActorMover) == 0x88 && sizeof(PlayerMover) == 0xa0);
    static_assert(offsetof(PlayerMover, MoveMode) == 0x94);
    static_assert(offsetof(PlayerMover, LastTurnDir) == 0x98);
    static_assert(offsetof(PlayerMover, fMinTurnTime) == 0x9c);
    alignas(PlayerMover) unsigned char moverBytes[sizeof(PlayerMover)]{};
    auto* mover = reinterpret_cast<PlayerMover*>(moverBytes);
    void* moverSlots[9]{};
    moverSlots[0x20 / 4] = reinterpret_cast<void*>(&actorMode);
    auto* moverTable = moverSlots;
    std::memcpy(moverBytes, &moverTable, sizeof(moverTable));
    target.actor()->pActorMover = mover;
    mover->uiPreferredMoveMode = 0x12345678;
    mover->iCachedLastValidMoveMode = 0x89abcdef;
    moverSlots[0xc / 4] = reinterpret_cast<void*>(&forceMode);
    target.actor()->ForceMoveMode(0x4321abcd);
    assert(mover->bForceMoveMode && mover->uiForcedMoveMode == 0x4321abcd);
    assert(mover->ActorMover::GetPreferredMoveMode() == 0x12345678);
    mover->pActor = target.actor();
    mover->MoveMode = 0x200;
    mover->LastTurnDir = 0x10;
    mover->fMinTurnTime = 0.25f;
    mover->ActorMover::UpdateTurnTimer(0.5f);
    assert(mover->fMinTurnTime == 0.25f && sitQueries == 0);
    mover->PlayerMover::UpdateTurnTimer(0.5f);
    assert(mover->fMinTurnTime == -0.25f && mover->MoveMode == 0x210 && sitQueries == 1);
    mover->PlayerMover::UpdateTurnTimer(0.5f);
    assert(mover->fMinTurnTime == -0.25f && sitQueries == 1);
    mover->PlayerMover::ClearMoveModePreference(0x10);
    mover->PlayerMover::SetMoveModePreference(0x400);
    sitState = 1;
    mover->fMinTurnTime = 1;
    mover->PlayerMover::UpdateTurnTimer(0.25f);
    assert(mover->fMinTurnTime == 0.75f && sitQueries == 2);
    assert(mover->PlayerMover::GetPreferredMoveMode() == 0x600);
    mover->MoveMode = 0x10;
    assert(target.actor()->GetActorStateFlags() == 0x89abcdef);
    mover->bPathingFailed = true;
    assert(target.actor()->GetActorStateFlags() == 0x5600);
    moverSlots[0x20 / 4] = reinterpret_cast<void*>(&playerMode);
    assert(target.actor()->GetActorStateFlags() == 0x10);
    assert(!proc->IsTargetMovingAway());
    assert(!queries && !headings && proc->fFacingTargetDistance == -1);

    mover->MoveMode = 1;
    target.position.x = 5;
    headingX = -1;
    headingZ = 100;
    assert(!proc->IsTargetMovingAway());    // 4 < 5, vertical heading ignored
    assert(queries == 1 && headings == 1 && proc->fFacingTargetDistance == 5);
    headingX = 1;
    assert(proc->IsTargetMovingAway());     // 6 > 5
    headingX = 0;
    assert(proc->IsTargetMovingAway());     // equality counts
    target.position.x = 3;
    assert(!proc->IsTargetMovingAway());
    target.position.z = 4;
    assert(proc->IsTargetMovingAway());     // actual elevation still counts
    assert(queries == 1 && headings == 5);
    proc->fFacingTargetDistance = 0;
    assert(proc->GetFacingTargetDistance() == 0 && queries == 1);
    proc->fFacingTargetDistance = -2;
    assert(proc->GetFacingTargetDistance() == 5 && queries == 2);
}
