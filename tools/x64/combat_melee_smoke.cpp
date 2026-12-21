// Win32 only. Actor input and distance-query observations live in this test,
// never in the game build. The procedures and their getters come from source.
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "Actor.h"
#include "PathingSolution.h"
#include "ActorPathingMessage.h"
#include "PlayerMover.h"
#include "PathingRequest.h"
#include "CombatController.h"
#include "CombatProcedureAttackMelee.h"
#include "CombatDistance.h"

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

int main()
{
    testPathReplies();
    testDestinations();
    // Position and heading callbacks occupy the slots the PC calls.
    void* slots[0x2ac / 4 + 1]{};
    slots[0x1f4 / 4] = reinterpret_cast<void*>(&position);
    slots[0x2ac / 4] = reinterpret_cast<void*>(&heading);
    slots[0x214 / 4] = reinterpret_cast<void*>(&sitSleep);
    auto* table = slots;
    std::memcpy(attacker.storage, &table, sizeof(table));
    std::memcpy(target.storage, &table, sizeof(table));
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
