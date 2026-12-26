#pragma once
#include <cstddef>
struct BlockPoolArrayLocalForm;

// DA48E0 copies the caller's 32-byte input before visiting each record.
void __cdecl hkAgent1nMachine_UpdateShapeCollectionFilter(BlockPoolArrayLocalForm*, const void*);
void __cdecl hkAgentNmMachine_UpdateShapeCollectionFilter(BlockPoolArrayLocalForm*, const void*);

struct S_00da40e0_Input;
struct S_00da40e0_Entry;
struct S_00da40e0_AgentData;
using ChildVisitor = S_00da40e0_Entry* (__cdecl*)(const S_00da40e0_Input&, S_00da40e0_Entry*, S_00da40e0_AgentData*);
S_00da40e0_Entry* __cdecl ProcessCollisionEntry(const S_00da40e0_Input&, S_00da40e0_Entry*, S_00da40e0_AgentData*);
void __cdecl hkAgent1nMachine_VisitAllAgents(BlockPoolArrayLocalForm*, const void*, ChildVisitor);
