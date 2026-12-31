#pragma once
#include "NiTStringPointerMap.h"

class NiD3DShaderProgramCreator;
using CreatorMap = NiTStringPointerMap<NiD3DShaderProgramCreator*>;
extern CreatorMap* NiD3DShaderProgramFactory_ms_pkShaderCreators;

void __cdecl CreateCreatorMap();
void __cdecl NiD3DShaderProgramFactory__SDMInit();
void __cdecl NiD3DShaderProgramFactory__SDMShutdown();
void __cdecl NiD3DShaderProgramFactory_UnregisterShaderCreator(NiD3DShaderProgramCreator*);
NiD3DShaderProgramCreator* __cdecl NiD3DShaderProgramFactory_GetShaderCreator(const char*);
bool __cdecl NiD3DUtility_GetFileExtension(const char*, char*, unsigned);
bool __cdecl NiD3DUtility_GetSplitPath(const char*, char*, char*, char*, char*);
