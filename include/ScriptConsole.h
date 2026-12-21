#pragma once

// PC TLS +0x268. Script initialization and the console compiler write the
// same per-thread byte that script commands and conditions read directly.
extern __declspec(thread) bool g_scriptConsoleOutput;
bool __cdecl IsScriptDebuggingEnabled(); // 005E23F0
