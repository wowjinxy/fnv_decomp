#pragma once
struct DaDest;
struct DaSource;

// DA49B0: the first two arguments are scratch and current input, in that
// order. The caller supplies the second child's shape and key separately.
void __cdecl hkAgent1nMachine_initInputAtTime(DaDest* scratch, DaSource* current, void* result);
