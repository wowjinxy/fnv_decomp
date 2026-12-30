#pragma once

// 005AE270 and 005A9D60 invalidate different per-thread lookups.
void __cdecl Script_ClearOptimizations();
void __cdecl ScriptLocals_ClearOptimizations();
