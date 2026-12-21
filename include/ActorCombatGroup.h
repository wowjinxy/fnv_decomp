#pragma once

#include "CombatTargetTimestamp.h"
#include <stddef.h>

class Actor;
class BGSLoadGameBuffer;
class CombatActor;
class CombatStrategy;
class CombatTarget;
class NiPoint3;
class PathingAvoidNodeArray;
template <class T, unsigned int Growth> class BSSimpleArray;
struct Inner097;
struct Member;

// 009890e0 copies the position and its owning world/cell as one record.
// The space is borrowed. A null space means the position is not usable.
struct CombatDetectedLocation
{
    float x, y, z;
    void* space;
};
static_assert(sizeof(void*) != 4 || (offsetof(CombatDetectedLocation, space) == 12 &&
                                    sizeof(CombatDetectedLocation) == 16),
              "Win32 combat location layout");

class ActorCombatGroup
{
public:
    // 00985d10: the group slot and the ID precede the target array.
    unsigned slot;
    unsigned id;

    ~ActorCombatGroup();
    Actor* __thiscall GetIntAt(int index);
    CombatActor* GetIntAt(unsigned int index);
    unsigned int __thiscall GetCount();
    bool CombatGroup_IsSearching();
    bool GetDetectedTargetLocation(const Actor* target, CombatDetectedLocation& location);
    void FillTargetArray(BSSimpleArray<Actor*, 1024>& actors);
    void FillMemberArray(BSSimpleArray<Actor*, 1024>& actors);
    unsigned int CombatGroup_GetTargetCount();
    void ComputeMemberBoundingBox(NiPoint3* corners, bool alreadyInitialized);
    void ComputeTargetBoundingBox(NiPoint3* corners, bool alreadyInitialized);
    float ComputeMemberBoundingSphere(NiPoint3& center);
    float ComputeTargetBoundingSphere(NiPoint3& center);
    Actor* CombatGroup_GetTarget(unsigned int index);
    PathingAvoidNodeArray* CombatGroup_CreateMovementAvoidNodeArray(Actor*, const NiPoint3*, float,
                                                                   PathingAvoidNodeArray*, Actor*);
    PathingAvoidNodeArray* CombatGroup_CreateFleeAvoidNodeArray(Actor*, PathingAvoidNodeArray*);
    PathingAvoidNodeArray* CombatGroup_CreateFlankingAvoidNodeArray(Actor*, const NiPoint3*, float,
                                                                  PathingAvoidNodeArray*);
    CombatTarget* CombatGroup_GetCombatTarget(unsigned int index);
    CombatTarget* CombatGroup_GetCombatTargetForNumericID(unsigned int formID);
    CombatTarget* CombatGroup_GetCombatTargetForActor(const Actor* actor);
    void RemoveByTarget(Actor* actor);
    void CombatGroup_RemoveTarget(unsigned int index);
    unsigned int CombatGroup_GetMemberCount();
    unsigned char __thiscall GetByteAtOffset100(int index);
    void* CombatGroup_FindMemberWithStrategyAssignment(int aiAssigment);
    void SetElementValue(int i, int a2);
    CombatTargetTimestamp GetLastDetectedTimestamp(Actor* actor);
    void RemoveActorsNotInGroup(BGSLoadGameBuffer* buffer);
    bool TryGetQuadForState(int state, Inner097* quad, float value);
    void CombatGroup_AddTarget(Actor* apActor);
    void CombatGroup_ForceGroupStrategy(CombatStrategy* strategy);
    unsigned char CombatGroup_IsTarget(void* apActor);
    void CombatGroup_AddMember(CombatActor* member);
    void CombatGroup_CopyTargets(ActorCombatGroup* apGroup);
    void CombatGroup_RemoveMember(CombatActor* member);
};
