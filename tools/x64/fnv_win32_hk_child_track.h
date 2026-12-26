#pragma once
#include <cstddef>

// One-to-many sector stream. The agent's physical storage can also hold
// contact data, so select the active member before converting the address.
struct BlockPoolArrayLocalForm;
struct S_00da40e0_Dispatcher;
struct S_00da40e0_ContactMgr;
struct S_00da40e0_ConstraintOwner;
void __cdecl hkAgent1nMachine_Create(BlockPoolArrayLocalForm*);
void __cdecl hkAgent1nMachine_Destroy(BlockPoolArrayLocalForm*, S_00da40e0_Dispatcher*,
                                     S_00da40e0_ContactMgr*, S_00da40e0_ConstraintOwner&);

void* __cdecl InitAndReturnTail(void*, void*, void*);
void __cdecl Object_HkAgent1nMachine_Destroy_Thunk(void*, void*, void*, void*, void*);
