
// src/fallout_shared/tesconditionfunctions_decl_variant.cpp - declaration variant unit created 2026-10-26 by decl_variants.py for paused function 0x0059c010: the skeleton of src/fallout_shared/tesconditionfunctions.cpp
// with declarations corrected to what the original code does (tesconditionfunctions_conditionfn_dep_layout_support.h: TESObjectCELL += void* FUN_00546c20();; tesconditionfunctions_conditionfn_dep_TESObjectREFR.h: TESObjectREFR += class TESWorldSpace* FUN_00575d70();). Move the function to its real unit once
// that unit declares it this way.

#include "../../include/Actor.h"
#include "../../include/ScriptConsole.h"
#include "../../include/TESWorldSpace.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/TESObjectCELL.h"
class PlayerCharacter;
extern PlayerCharacter* g_thePlayer;
struct PlayerCharacterMovingStateView
{
    unsigned char padding[0x20c];
    unsigned char movingIntoNewSpace;
};
bool __cdecl Script_IsEssentialConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue);
bool __cdecl IsPlayerEnteringSpaceConditionFunction(TESObjectREFR* reference, void* arg1, void* arg2, double& result);
bool Script_GetHitLocationConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue);

#include "../../include/InterfacePrint.h"
// @fnv 0x0059c010
// src: XBOX_PDB 0x0059c010
// pdb: Script::GetInZoneConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pzone, pcell, prefzone, pworld
bool __cdecl Script_GetInZoneConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    void* zone = apParam1;
    if (apRefObject && zone)
    {
        void* found = 0;
        TESObjectCELL* cell = apRefObject->GetParentCell();
        if (cell)
            found = cell->FUN_00546c20();
        if (!found)
        {
            TESWorldSpace* world = apRefObject->TESObjectREFR_GetWorldSpace();
            if (world)
                found = world->GetFieldD0();
        }
        if (found == zone)
            afReturnValue = 1.0;
    }
    if (g_scriptConsoleOutput)
        Interface_PrintLine("GetInZone >> %0.2f", afReturnValue);
    return true;
}
