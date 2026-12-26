#pragma once

class hkpWorld;
class hkpEntity;
class hkpSimulationIsland;
template<class T> struct hkArrayNative;

void __cdecl hkpWorldOperationUtil_splitSimulationIsland(
    hkpSimulationIsland*, hkpWorld*, hkArrayNative<hkpSimulationIsland*>*, hkArrayNative<hkpEntity*>*);
void __cdecl PropagateStateToChildren(hkpWorld*, hkpSimulationIsland*);
void __cdecl hkCpuSplitSimulationIslandJobImpl(hkpSimulationIsland*, hkArrayNative<hkpSimulationIsland*>*);
