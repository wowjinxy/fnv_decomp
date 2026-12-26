#pragma once
// DA6FD0, DA6EB0: the collection wrapper initializes this table first.
void __cdecl Object_InitializeDispatchFunctionTable(void*);
void* __cdecl hkListAgent3_process(void*, void*, void*, void*, void*);
namespace fnv_00d32cd0 {
struct Context;
struct Agent;
struct CollisionResult;
struct Output;
void* __cdecl hkConvexListAgent3_process(Context*, int, Agent*, CollisionResult*, Output*);
}
