#pragma once
#include <cstddef>
class AgentSectorPointerArray;
class CollisionAgentContext;

// DA3510 and DA35F0 take the track itself, not a child shape.
void __cdecl hkAgent1nMachine_InvalidateTim(AgentSectorPointerArray&, const CollisionAgentContext&);
void __cdecl hkAgent1nMachine_WarpTime(AgentSectorPointerArray&, float, float, const CollisionAgentContext&);

void __cdecl Object__hkAgent1nMachine_WarpTime_Thunk(void*, void*, float, float, int);
void __cdecl Object__hkAgent1nMachine_WarpTime_Thunk_00d34d80(void*, void*, float, float, void*);
void __cdecl Hkplistagent3_HkAgent1nMachine_WarpTime_Thunk(int, int, float, float, int);
void __cdecl InvalidateCollectionTim_00d34d60(int, int, int);
