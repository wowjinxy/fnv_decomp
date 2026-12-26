#pragma once

struct hkpSerializedAgentNnEntry;
void __cdecl swapContactEndian(void* collisionInput, hkpSerializedAgentNnEntry* saved);

// E06070 takes a byte flag by value, then independent int and bool outputs.
struct Context;
struct Input;
void __cdecl ProcessInput(Context** context, Input* input, void* track,
                          bool isNnEntry, int* consumed, bool* nested);
