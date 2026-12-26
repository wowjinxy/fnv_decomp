#pragma once

class hkpAgentNnEntry;
class hkpLinkedCollidable;
class hkpSimulationIsland;
class hkpCollisionDispatcher;

hkpAgentNnEntry* __cdecl FindEntryValue(const hkpLinkedCollidable*, const hkpLinkedCollidable*);
hkpSimulationIsland* __cdecl PickIslandByValue(const void*, hkpSimulationIsland*, hkpSimulationIsland*);
void __cdecl hkpWorldAgentUtil_removeAgent(hkpAgentNnEntry*);
void __cdecl hkpWorldAgentUtil_removeAgentAndItsToiEvents(hkpAgentNnEntry*);
void __cdecl hkAgentNnMachine_DestroyAgent(void*, hkpAgentNnEntry*, hkpCollisionDispatcher*, void*);
