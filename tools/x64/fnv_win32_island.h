#pragma once
class hkpWorld;
class hkpSimulationIsland;
void __cdecl hkpWorldOperationUtil_markIslandActive(hkpWorld*, hkpSimulationIsland*);
void __cdecl hkpWorldOperationUtil_markIslandInactive(hkpWorld*, hkpSimulationIsland*);
void __cdecl hkpWorldOperationUtil_markIslandInactiveMt(hkpWorld*, hkpSimulationIsland*);
