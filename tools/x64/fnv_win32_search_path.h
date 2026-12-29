#pragma once

class NiSearchPath;
using FnvSearchFactory = NiSearchPath* (__cdecl*)();
extern FnvSearchFactory g_searchPathFactory;
NiSearchPath* __cdecl BSSearchPath_GetBSSearchPath();
void __cdecl NiSearchPath_SetSearchPathCreateCallback(FnvSearchFactory value);
