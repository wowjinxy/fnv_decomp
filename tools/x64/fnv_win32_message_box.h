#pragma once
using NiMessageBoxCallback = int (__cdecl*)(const char*, const char*, int);
extern NiMessageBoxCallback g_niMessageBox;
