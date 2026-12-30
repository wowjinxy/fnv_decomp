#pragma once
#include "fnv_win32_critical_section.h"

// 00F9E520 constructs this lock and registers 00FD8A90 for destruction.
// Broadcast, station update and conversation entry all use the same object.
extern FnvWin32CriticalSection g_011dd5e8;
