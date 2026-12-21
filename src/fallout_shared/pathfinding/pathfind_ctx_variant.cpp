#include "../../../include/FnvFloatConstants.h"
// pathfind_ctx_variant.cpp: context variant of src/fallout_shared/pathfinding/pathfind.cpp: its stripped skeleton, as these functions were checked
// against, for verified matches whose own declarations clash with the unit's current types.
#include "../../../include/NiPoint3.h"
#include "../../../include/NiMatrix3.h"
#include "../../../include/PathingLocation.h"

extern const NiPoint3 DAT_011f426c;
extern const float DAT_01032adc;
extern const float DAT_01018204;
extern const double DAT_0106cbc8;
extern const double DAT_010240c0;
extern bool __cdecl FUN_006d7490(PathingLocation&, const NiPoint3&, PathingLocation*, void*);
extern bool __cdecl Pathing_CheckLineOfSight(PathingLocation&, PathingLocation&, PathingLocation*, void*);

// @fnv 0x006d99a0
// src: COMMUNITY 0x006d99a0
// pdb: Pathing::ComputeInitialTangentForActor | Pathfind.obj | retail, upstream name already matches, high
// pdb params: afHeading, aLocation, aNextLocation, afRadius
// pdb locals: startLoc, startLeft, retIntersection, goalRight, delta, startRight, nextLeft, retIntersection2, nextRightVec, start, end, next, rot, rightVec, nextDelta, goalLeft, nextGoalRight, nextLoc, direction, fdot, deltaToNext, fdeltaToNextLength, nextRight, nextGoalLeft
NiPoint3 __cdecl Pathing_ComputeInitialTangentForActor(float afHeading, PathingLocation* aLocation, PathingLocation* aNextLocation, float afRadius)
{
    NiMatrix3 rotation6;
    rotation6.MakeZRotation(afHeading);
    NiPoint3 forwardAxis = rotation6.operator*(NiPoint3::UNIT_Y);
    PathingLocation start0(*aLocation);
    NiPoint3 origin20 = start0.FUN_005c3420();
    NiPoint3 goalId_ = origin20.FUN_00439e90(forwardAxis.ApplyScaled(DAT_01032adc));
    PathingLocation first2;
    if (!FUN_006d7490(start0, goalId_, &first2, 0))
        goalId_ = first2.FUN_005c3420();
    NiPoint3 initial = goalId_.SubtractIntoVector(origin20);
    NiPoint3 sideShape7 = initial.CrossProduct(NiPoint3::UNIT_Z).ApplyScaled(afRadius);
    PathingLocation leftStartB(origin20.SubtractIntoVector(sideShape7), start0);
    PathingLocation leftEnd5(goalId_.SubtractIntoVector(sideShape7), start0);
    if (!Pathing_CheckLineOfSight(leftStartB, leftEnd5, &first2, 0))
    {
        if (first2.FUN_005c3420().SubtractIntoVector(leftStartB.FUN_005c3420()).SqrLength() <
            initial.SqrLength())
            goalId_ = first2.FUN_005c3420();
    }
    PathingLocation rightStart2(origin20.FUN_00439e90(sideShape7), start0);
    PathingLocation rightEnd2(goalId_.FUN_00439e90(sideShape7), start0);
    if (!Pathing_CheckLineOfSight(rightStart2, rightEnd2, &first2, 0))
    {
        if (first2.FUN_005c3420().SubtractIntoVector(rightStart2.FUN_005c3420()).SqrLength() <
            initial.SqrLength())
            goalId_ = first2.FUN_005c3420();
    }
    goalId_.Subtract(forwardAxis.ApplyScaled(afRadius).ApplyScaled(DAT_01018204));
    PathingLocation end19(*aNextLocation);
    NiPoint3 endOriginVal = end19.FUN_005c3420();
    PathingLocation endHitX;
    if (!FUN_006d7490(end19, goalId_, &endHitX, 0))
        return DAT_011f426c;
    NiPoint3 endDelta = goalId_.SubtractIntoVector(endOriginVal);
    NiPoint3 endSide = endDelta.CrossProduct(NiPoint3::UNIT_Z).ApplyScaled(afRadius);
    PathingLocation endLeftEndA(endOriginVal.SubtractIntoVector(sideShape7), end19);
    PathingLocation endLeftStart6(goalId_.SubtractIntoVector(sideShape7), end19);
    if (!Pathing_CheckLineOfSight(endLeftEndA, endLeftStart6, &endHitX, 0))
        return DAT_011f426c;
    PathingLocation endRightStart4(endOriginVal.FUN_00439e90(sideShape7), end19);
    PathingLocation endRightEnd2(goalId_.FUN_00439e90(sideShape7), end19);
    if (!Pathing_CheckLineOfSight(endRightStart4, endRightEnd2, &endHitX, 0))
        return DAT_011f426c;
    NiPoint3 directionX = endOriginVal.SubtractIntoVector(origin20);
    float distance29 = directionX.UnitizeGetLength();
    float i = directionX.DotProduct(forwardAxis);
    if (i < DAT_0106cbc8)
    {
        return DAT_011f426c;
    }
    else if (i < DAT_01012060 && distance29 < DAT_010240c0)
    {
        return DAT_011f426c;
    }
    return goalId_.SubtractIntoVector(origin20);
}
