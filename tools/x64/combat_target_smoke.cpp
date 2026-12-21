// Real array, manager, target and reservation methods; only the actor and controller
// inputs are field fixtures. A full gameplay world isn't part of this Win32 test.
#define FNV64_NIPOINTER_INLINE_BODIES
#include <fnv_combat_storage.h>
#include <fnv_combat_maps.inl>
#include <fnv_combat_api.h>
#include <fnv_combat_group.h>
#include "ActorCombatGroup.h"
#include "Actor.h"
#include "CombatController.h"
#include "CombatProcedure.h"
#include "CombatState.h"
#include "BaseProcess.h"
#include "TESObjectCELL.h"
#include "TESWorldSpace.h"
#include "BGSWorldLocation.h"
#include <cmath>
#include <cstdio>
#include <cfloat>
#include <initializer_list>
#include <cstdlib>
#include <cstring>
#include <new>

#include "PathingAvoidNodeArray.h"
#include "PathingAvoidNode.h"
template <> PathingAvoidNode* BSSimpleArray<PathingAvoidNode>::_Allocate(unsigned int);
template <> void BSSimpleArray<PathingAvoidNode>::InitializeItems(PathingAvoidNode*, unsigned int);

// Only the settings are inputs. Exercise the generated reads and actual node storage.
namespace FnvGame {
struct AvoidSettingInput
{
    float value;
    float* Float() { return &value; }
};
static AvoidSettingInput Float382{1.25f}, Float383{512.0f}, Float384{25.0f};
static AvoidSettingInput Float440{21.0f}, Float441{5.0f}, Float442{7.0f};
}
// Only the extra-list lookup and CRT boundary are provided here.
static const ExtraDataList* persistentList;
static TESObjectCELL* persistentCell;
TESObjectCELL* ExtraDataList::GetPersistentCell() const
{
    return this == persistentList ? persistentCell : nullptr;
}
float sqrt_004019b0(float value) { return static_cast<float>(std::sqrt(static_cast<double>(value))); }
#include "combat_target_bodies.inl"
#include "PathingAvoidNodes.inl"

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "target:%d %s\n", __LINE__, #expr); std::abort(); } } while (false)

namespace {
struct ActorInput {
    unsigned char pad[12];
    unsigned id;
    NiPoint3 position;
    unsigned char padding[0x40 - 0x1c];
    TESObjectCELL* parent;
    unsigned char extra[sizeof(ExtraDataList)];
    static NiPoint3* __fastcall GetPos(ActorInput* self) { return &self->position; }
    Actor* actor() { return reinterpret_cast<Actor*>(this); }
};
struct ControllerInput {
    unsigned char pad[0x80];
    ActorCombatGroup* group;
    unsigned char other[0x38];
    Actor* attacker;
    CombatController* controller() { return reinterpret_cast<CombatController*>(this); }
};
static_assert(offsetof(ActorInput, id) == offsetof(Actor, iFormID), "actor form ID");
static_assert(offsetof(ActorInput, parent) == offsetof(TESObjectREFR, pParentCell), "cell");
static_assert(offsetof(ActorInput, extra) == offsetof(TESObjectREFR, m_Extra), "extra data");
static_assert(offsetof(ControllerInput, group) == offsetof(CombatController, m_pCombatData), "group");
static_assert(offsetof(ControllerInput, attacker) == offsetof(CombatController, m_pkAttacker), "attacker");

void SetTarget(CombatTarget& target, Actor* actor, unsigned char tag)
{
    std::memset(target.pActor, tag, sizeof(target.pActor));
    std::memcpy(target.pActor, &actor, sizeof(actor));
}
}

// Feed the PC slots, not C++ calls to the virtual getters, so a misplaced
// declaration changes the result even if it has the right return type.
namespace {
struct ProcessInput {
    using Get = TESPackage* (__fastcall*)(const ProcessInput*);
    Get* table;
    TESPackage* package;
    static TESPackage* __fastcall Current(const ProcessInput* self) { return self->package; }
};

struct GroupInput {
    FnvCombat::GroupPrefix prefix;
    unsigned char pad[0xd0 - sizeof(FnvCombat::GroupPrefix)];
    unsigned searchCount;
};
static_assert(offsetof(GroupInput, searchCount) == 0xd0, "search count");
}

static CombatController* __fastcall FromPackage(Actor* self)
{
    return self->Actor::GetCombatController();
}

static void CheckCombatCache()
{
    // Test-only field fixtures: no game process or full actor hierarchy.
    alignas(Actor) unsigned char actorBytes[sizeof(Actor)]{};
    auto* actor = reinterpret_cast<Actor*>(actorBytes);
    using Get = CombatController* (__fastcall*)(Actor*);
    Get actorTable[0x428 / sizeof(void*) + 1]{};
    actorTable[0x428 / sizeof(void*)] = FromPackage;
    auto* table = actorTable;
    std::memcpy(actorBytes, &table, sizeof(table));

    ProcessInput::Get processTable[0x22c / sizeof(void*) + 1]{};
    processTable[0x22c / sizeof(void*)] = ProcessInput::Current;
    ProcessInput process{processTable, nullptr};
    alignas(CombatController) unsigned char controllerBytes[sizeof(CombatController)]{};
    auto* controller = reinterpret_cast<CombatController*>(controllerBytes);
    ActorInput a{}, b{}, c{};
    GroupInput group{};
    // Keep all four reads distinguishable, including the adjacent actor slots.
    CHECK(!controller->GetCombatGroup() && !controller->GetCombatState());
    CHECK(!controller->GetAttacker() && !controller->CombatController_GetTarget());
    static_assert(offsetof(CombatProcedure, pCombatController) == 4 && sizeof(CombatProcedure) == 0x10,
                  "Win32 procedure layout");
    alignas(CombatProcedure) unsigned char procedureBytes[sizeof(CombatProcedure)]{};
    auto* procedure = reinterpret_cast<CombatProcedure*>(procedureBytes);
    procedure->pCombatController = controller;
    CHECK(!procedure->GetAttacker() && !procedure->GetTarget());
    CHECK(!CombatController_IsSearching(controller));
    controller->combat = reinterpret_cast<CombatState*>(&process);
    controller->m_pkAttacker = c.actor();
    group.searchCount = 2;
    auto& targets = group.prefix.targets;
    targets.pBuffer = targets._Allocate(4);
    targets.SimpleArrayStorage = targets.iSize = 4;
    for (unsigned i = 0; i < 4; ++i)
    {
        new (targets.pBuffer + i) CombatTarget{};
        SetTarget(targets.pBuffer[i], i & 1 ? b.actor() : a.actor(), 7);
    }
    auto& members = group.prefix.members;
    members.pBuffer = members._Allocate(1);
    members.SimpleArrayStorage = members.iSize = 1;
    new (members.pBuffer) FnvCombat::MemberEntry{};
    members.pBuffer[0].actor = c.actor();

    actor->bInCombat = true;
    actor->pCurrentCombatTarget = b.actor();
    actor->UpdateCombatData();
    CHECK(actor->pCurrentCombatTarget == b.actor());
    actor->pCurrentProcess = reinterpret_cast<BaseProcess*>(&process);
    CHECK(!actor->Actor::GetCombatController());
    process.package = controller;
    controller->type = PTYPE_FOLLOW;
    CHECK(!actor->Actor::GetCombatController());
    controller->type = PTYPE_COMBAT;
    controller->pTarget = a.actor();
    controller->m_pCombatData = reinterpret_cast<ActorCombatGroup*>(&group);
    CHECK(actor->Actor::GetCombatController() == controller);
    CHECK(controller->GetCombatGroup() == reinterpret_cast<ActorCombatGroup*>(&group));
    CHECK(controller->GetCombatState() == reinterpret_cast<CombatState*>(&process));
    CHECK(controller->GetAttacker() == c.actor());
    CHECK(controller->CombatController_GetTarget() == reinterpret_cast<CombatActor*>(a.actor()));
    CHECK(procedure->GetAttacker() == c.actor() && procedure->GetTarget() == a.actor());
    controller->pTarget = b.actor();
    CHECK(procedure->GetTarget() == b.actor() && procedure->GetAttacker() == c.actor());
    controller->pTarget = a.actor();
    CHECK(controller->GetCombatGroup()->CombatGroup_IsSearching());
    actor->UpdateCombatData();
    auto* t = actor->pCurrentCombatTargetArray;
    auto* m = actor->pCurrentCombatMemberArray;
    CHECK(t && m && t != m && t->iSize == 4 && m->iSize == 1);
    CHECK(actor->bSearchingInCombat && actor->pCurrentCombatTarget == a.actor());
    CHECK(t->pBuffer[0] == a.actor() && t->pBuffer[3] == b.actor() && m->pBuffer[0] == c.actor());

    group.searchCount = 0;
    CHECK(!controller->GetCombatGroup()->CombatGroup_IsSearching());
    targets.iSize = 2;
    actor->UpdateCombatData();
    CHECK(!actor->bSearchingInCombat && t->iSize == 2 && t->SimpleArrayStorage == 4);
    targets.iSize = 1;
    actor->UpdateCombatData();
    CHECK(t->iSize == 1 && t->SimpleArrayStorage == 1);
    targets.iSize = 4;
    actor->UpdateCombatData();
    CHECK(t->iSize == 4 && t->SimpleArrayStorage == 4 && t->pBuffer[3] == b.actor());
    controller->m_pCombatData = nullptr;
    controller->pTarget = c.actor();
    actor->UpdateCombatData();
    CHECK(actor->pCurrentCombatTarget == c.actor() && !actor->bSearchingInCombat);
    process.package = nullptr;
    actor->UpdateCombatData();
    CHECK(actor->pCurrentCombatTarget == c.actor());
    CHECK(t == actor->pCurrentCombatTargetArray && m == actor->pCurrentCombatMemberArray);
    CHECK(t->iSize == 4 && m->iSize == 1);

    process.package = controller;
    controller->m_pCombatData = reinterpret_cast<ActorCombatGroup*>(&group);
    members.iSize = targets.iSize = 0;
    actor->UpdateCombatData();
    CHECK(!t->pBuffer && !m->pBuffer && !t->SimpleArrayStorage && !m->SimpleArrayStorage);
    actor->bInCombat = false;
    CHECK(!actor->Actor::GetCombatController());
    actor->UpdateCombatData();
    CHECK(!actor->pCurrentCombatTarget && !actor->bSearchingInCombat);
    CHECK(!actor->pCurrentCombatTargetArray && !actor->pCurrentCombatMemberArray);
    actor->UpdateCombatData();
}

static void CheckThreatTime()
{
    alignas(CombatState) unsigned char bytes[0x22c];
    std::memset(bytes, 0xA5, sizeof(bytes));
    auto* state = ::new (bytes) CombatState;
    DAT_011f1bf0 = 19.25f;
    state->SetThreatsConsideredTimeStamp(CombatTimer_GetTimer());
    float stored;
    std::memcpy(&stored, bytes + 0xc0, sizeof(stored));
    CHECK(stored == 19.25f);
    for (unsigned i = 0; i < sizeof(bytes); ++i)
        if (i < 0xc0 || i >= 0xc4)
            CHECK(bytes[i] == 0xA5);
    CombatTargetTimestamp stamp(stored);
    CHECK(stamp.GetElapsedTime() == 0.0f);
    DAT_011f1bf0 = 20.0f;
    CHECK(stamp.GetElapsedTime() == 0.75f);
    DAT_011f1bf0 = 18.0f;
    CHECK(stamp.GetElapsedTime() == -1.25f);
}

void CheckCombatTargets(CombatManager& manager)
{
    CheckCombatCache();
    CheckThreatTime();
    FnvCombat::GroupPrefix storage{};
    storage.slot = 4;
    auto* group = reinterpret_cast<ActorCombatGroup*>(&storage);
    ActorInput a{}, b{}, c{}, missing{};
    a.id = b.id = 0x23456;
    c.id = 0xAC11;
    missing.id = 0x431;
    auto& members = storage.members;
    members.pBuffer = members._Allocate(1);
    members.iSize = members.SimpleArrayStorage = 1;
    new (members.pBuffer) FnvCombat::MemberEntry{};
    members.pBuffer[0].actor = missing.actor();
    CHECK(!group->CombatGroup_GetTargetCount());
    CHECK(!group->CombatGroup_IsTarget(missing.actor()));
    auto& targets = storage.targets;
    CombatTarget* buffer = targets.pBuffer = targets._Allocate(3);
    targets.SimpleArrayStorage = targets.iSize = 3;
    for (unsigned i = 0; i < 3; ++i)
        new (buffer + i) CombatTarget{};
    SetTarget(buffer[0], a.actor(), 1);
    SetTarget(buffer[1], b.actor(), 2);
    SetTarget(buffer[2], c.actor(), 3);
    using PositionSlot = NiPoint3* (__fastcall*)(ActorInput*);
    PositionSlot positionSlots[0x1f4 / sizeof(void*) + 1]{};
    positionSlots[0x1f4 / sizeof(void*)] = ActorInput::GetPos;
    auto* table = positionSlots;
    for (ActorInput* actor : {&a, &b, &c, &missing})
        std::memcpy(actor->pad, &table, sizeof(table));
    {
        // A four-unit half-segment scaled by 1.25 gives radius 5.
        const NiPoint3 end(8, 0, 0);
        missing.position = NiPoint3(0, 0, 0);
        a.position = NiPoint3(4, 3, 4);
        b.position = NiPoint3(4, 1, 1);
        c.position = NiPoint3(4, 0, 6);
        CHECK(!group->CombatGroup_CreateMovementAvoidNodeArray(missing.actor(), &end, 0, nullptr, b.actor()));
        auto* nodes = group->CombatGroup_CreateMovementAvoidNodeArray(missing.actor(), &end, 0, nullptr, nullptr);
        CHECK(nodes && nodes->iSize == 1 && nodes->pBuffer[0].m_kLocation.y == 1);
        CHECK(nodes->pBuffer[0].fRadius == 512 && nodes->pBuffer[0].m_fPathingCostCur == 25);
        CHECK(group->CombatGroup_CreateMovementAvoidNodeArray(missing.actor(), &end, 3, nodes, a.actor()) == nodes);
        CHECK(nodes->iSize == 3 && nodes->pBuffer[2].m_kLocation.z == 6);
        delete nodes;
    }
    {
        alignas(TESObjectCELL) unsigned char raw[2][sizeof(TESObjectCELL)]{};
        auto* interior = reinterpret_cast<TESObjectCELL*>(raw[0]);
        auto* exterior = reinterpret_cast<TESObjectCELL*>(raw[1]);
        alignas(TESWorldSpace) unsigned char world[sizeof(TESWorldSpace)]{};
        auto* space = reinterpret_cast<TESWorldSpace*>(world);
        interior->cCellFlags = 1;
        interior->pParentWorldSpace = exterior->pParentWorldSpace = space;
        missing.parent = a.parent = interior;
        b.parent = exterior;
        persistentList = &c.actor()->m_Extra;
        persistentCell = exterior;
        CHECK(missing.actor()->TESObjectREFR_GetSpace() == interior);
        CHECK(c.actor()->TESObjectREFR_GetSpace() == space);
        persistentCell = interior;
        CHECK(!c.actor()->TESObjectREFR_GetSpace());
        missing.position = NiPoint3(0, 0, 0);
        a.position = NiPoint3(3, 0, 4);
        b.position = c.position = NiPoint3(1, 0, 0);
        CHECK(!group->CombatGroup_CreateFleeAvoidNodeArray(missing.actor(), nullptr));
        a.position.z = 3;
        auto* nodes = group->CombatGroup_CreateFleeAvoidNodeArray(missing.actor(), nullptr);
        CHECK(nodes && nodes->iSize == 1 && nodes->pBuffer[0].m_kLocation.z == 3);
        CHECK(nodes->pBuffer[0].fRadius == 21 && nodes->pBuffer[0].m_fPathingCostCur == 7);
        missing.parent = nullptr; // both spaces null: c still qualifies
        CHECK(group->CombatGroup_CreateFleeAvoidNodeArray(missing.actor(), nodes) == nodes);
        CHECK(nodes->iSize == 2);
        CHECK(group->CombatGroup_CreateFlankingAvoidNodeArray(nullptr, nullptr, 42, nodes) == nodes);
        CHECK(nodes->iSize == 3 && nodes->pBuffer[2].fRadius == 1024 && nodes->pBuffer[2].m_fPathingCostCur == 100);
        delete nodes;
        a.position = NiPoint3(1500, 0, 0);
        b.position = NiPoint3(0, 0, 0);
        c.position = NiPoint3(3000, 0, 0);
        nodes = group->CombatGroup_CreateFlankingAvoidNodeArray(nullptr, nullptr, 0, nullptr);
        CHECK(nodes && nodes->iSize == 1 && nodes->pBuffer[0].fRadius == 3000);
        CHECK(nodes->pBuffer[0].m_kLocation.x == 1500);
        delete nodes;
        persistentList = nullptr;
        persistentCell = a.parent = b.parent = nullptr;
    }
    a.position = NiPoint3(2, 1, 8);
    b.position = NiPoint3(-1, 4, 0);
    c.position = NiPoint3(0, 5, -4);
    missing.position = NiPoint3(20, -8, 3);
    NiPoint3 corners[8], center;
    group->ComputeTargetBoundingBox(corners, false);
    for (unsigned i = 0; i < 8; ++i)
    {
        CHECK(corners[i].x == ((i & 4) ? -1 : 2));
        CHECK(corners[i].y == ((i & 2) ? 1 : 5));
        CHECK(corners[i].z == ((i & 1) ? -4 : 8));
    }
    CHECK(group->ComputeTargetBoundingSphere(center) == 169);
    CHECK(center.x == 0.5f && center.y == 3 && center.z == 2);
    group->ComputeMemberBoundingBox(corners, true);
    CHECK(corners[0].x == 20 && corners[0].y == 5 && corners[0].z == 8);
    CHECK(corners[7].x == -1 && corners[7].y == -8 && corners[7].z == -4);
    CHECK(group->ComputeMemberBoundingSphere(center) == 0);
    CHECK(center.x == 20 && center.y == -8 && center.z == 3);
    members.iSize = 0;
    group->ComputeMemberBoundingBox(corners, false);
    CHECK(corners[0].x == -FLT_MAX && corners[7].z == FLT_MAX);
    members.iSize = 1;
    CHECK(group->CombatGroup_GetTargetCount() == 3);
    CHECK(group->CombatGroup_GetTarget(1) == b.actor());
    CHECK(group->CombatGroup_GetCombatTarget(1) == buffer + 1);
    CHECK(group->CombatGroup_GetCombatTargetForActor(b.actor()) == buffer);
    CHECK(group->CombatGroup_GetCombatTargetForNumericID(c.id) == buffer + 2);
    CombatDetectedLocation detected{1.0f, 2.0f, 3.0f, &a};
    const auto original = detected;
    CHECK(!group->GetDetectedTargetLocation(missing.actor(), detected));
    CHECK(!std::memcmp(&detected, &original, sizeof(detected)));
    CombatDetectedLocation stored{7.0f, -4.0f, 1.5f, nullptr};
    std::memcpy(buffer[2].pActor + 0x18, &stored, sizeof(stored));
    CHECK(!group->GetDetectedTargetLocation(c.actor(), detected));
    CHECK(!std::memcmp(&detected, &original, sizeof(detected)));
    stored.space = &b;
    std::memcpy(buffer[2].pActor + 0x18, &stored, sizeof(stored));
    CHECK(group->GetDetectedTargetLocation(c.actor(), detected));
    CHECK(!std::memcmp(&detected, &stored, sizeof(detected)));
    CHECK(!group->CombatGroup_IsTarget(missing.actor()));

    ControllerInput requester{}, occupied{}, neutral{};
    requester.group = group;
    occupied.attacker = c.actor();
    neutral.attacker = missing.actor();
    ReservedCoverLocation location{};
    auto& slots = location.reservations;
    slots.pBuffer = slots._Allocate(2);
    slots.SimpleArrayStorage = 2;
    new (slots.pBuffer) CoverReservation{neutral.controller(), nullptr};
    new (slots.pBuffer + 1) CoverReservation{occupied.controller(), nullptr};
    CHECK(location.CanReserveCoverLocation(requester.controller()));
    slots.iSize = 1;
    CHECK(location.CanReserveCoverLocation(requester.controller()));
    CHECK(!location.CanReserveCoverLocation(neutral.controller()));
    slots.iSize = 2;
    CHECK(location.CanReserveCoverLocation(nullptr));
    CHECK(!location.CanReserveCoverLocation(requester.controller()));

    manager.TargetLocalActor(a.actor(), group);
    manager.TargetLocalActor(b.actor(), group);
    auto* map = manager.pLocalActorTargetingMap;
    unsigned __int64 mask;
    group->RemoveByTarget(missing.actor());
    CHECK(targets.iSize == 3 && map->GetCount() == 2);
    const CombatTarget last = buffer[2];
    group->RemoveByTarget(b.actor());
    CHECK(targets.iSize == 2 && group->CombatGroup_GetTarget(0) == a.actor());
    CHECK(std::memcmp(&last, buffer + 1, sizeof(last)) == 0);
    CHECK(map->GetAt(b.actor(), mask) && mask == 0);
    CHECK(map->GetAt(a.actor(), mask) && mask == 16);
    group->RemoveByTarget(c.actor());
    CHECK(location.CanReserveCoverLocation(requester.controller()));
    CHECK(targets.iSize == 1 && group->CombatGroup_IsTarget(b.actor()));
    group->RemoveByTarget(a.actor());
    CHECK(!targets.iSize && !group->CombatGroup_IsTarget(b.actor()));
    CHECK(map->GetAt(a.actor(), mask) && mask == 0);
    manager.RemoveLocalActor(a.actor());
    manager.RemoveLocalActor(b.actor());
    CHECK(map->IsEmpty());

    SetTarget(buffer[0], a.actor(), 1);
    SetTarget(buffer[1], b.actor(), 2);
    targets.MoveItems(buffer + 1, buffer, 2);
    CHECK(FnvCombat::TargetActor(buffer[1]) == a.actor() && FnvCombat::TargetActor(buffer[2]) == b.actor());
    targets.MoveItems(buffer, buffer + 1, 2);
    CHECK(FnvCombat::TargetActor(buffer[0]) == a.actor() && FnvCombat::TargetActor(buffer[1]) == b.actor());
    targets.iSize = 3;
    buffer[2] = last;
    targets.RemoveFast(0, 2);
    CHECK(targets.iSize == 1 && std::memcmp(&last, buffer, sizeof(last)) == 0);
}
