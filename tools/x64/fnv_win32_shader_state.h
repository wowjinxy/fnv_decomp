#pragma once

class NiAVObject;
using ShaderObjectTypeCallback = unsigned int (__cdecl *)(NiAVObject*);

// Win32 BSShaderManager state. 00B54280 clears byte zero of each path.
extern char DAT_011f9200[260]; // cache override
extern char DAT_011f9308[260]; // package path
extern bool DAT_011f91de;
extern unsigned char DAT_011f91dd;
extern ShaderObjectTypeCallback BSShaderManager_pObjectTypeCallback;
