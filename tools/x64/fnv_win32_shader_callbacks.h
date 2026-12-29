#pragma once

// 00B57420 installs two independent tables. 00B63F10 passes the accumulator,
// geometry, property state, shader property and shader in that order. Each
// callback uses its own partial view of the objects behind those pointers.
namespace FnvShaderCallbacks {
using Register = bool (__cdecl*)(void*, void*, void*, void*, void*);
using Finish = void (__cdecl*)(void*);
}

extern FnvShaderCallbacks::Finish DAT_011f9f38, DAT_011f9f40[16];
extern FnvShaderCallbacks::Register DAT_011f9f3c, DAT_011f9f80[16];

bool __cdecl ProcessCommands(void*, void*, void*, void*, void*);
bool __cdecl BSShaderAccumulator_RegisterObject_ConstAlpha(void*, void*, void*, void*, void*);
bool __cdecl Object_ProcessAndReturnValue_00b64440(void*, void*, void*, void*, void*);
bool __cdecl InsertNodeAtHead(void*, void*, void*, void*, void*);
bool __cdecl ThisCall_Ret1(void*, void*, void*, void*, void*);
bool __cdecl AccumulateRenderPasses(void*, void*, void*, void*, void*);
bool __cdecl AddEntriesToAccumulator(void*, void*, void*, void*, void*);

void __cdecl BSShaderAccumulator_FinishAccumulating_Standard(void*);
void __cdecl BSShaderAccumulator_FinishAccumulating_Interface(void*);
void __cdecl RenderAccumulationPasses(void*);
void __cdecl BSShaderAccumulator_FinishAccumulating_WaterDepth(void*);
void __cdecl Object_DoNothing(); // 00A29680, shared with shutdown

namespace fnv_00b65ae0 {
void __cdecl BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(void*);
}
namespace fnv_00b65c60 {
void __cdecl BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(void*);
}
