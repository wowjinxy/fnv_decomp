#pragma once
class AgentSectorPointerArray;
class hkpShapeContainer;
namespace fnv_00da4aa0 {
struct Q14;
struct Q6;
void __cdecl hkAgent1nMachine_Process(AgentSectorPointerArray&, const Q14&, const hkpShapeContainer*,
                                     const unsigned*, Q6&);
}
char* __cdecl hkBvTreeAgent3_process(char* input, int entry, char* agentData, int separatingNormal, int output);
