#pragma once

// 004E1610 consumes a pending delay. 00A29680 is the existing shared RET.
void __cdecl SleepManager_RunSleep();
void __cdecl Object_DoNothing();
