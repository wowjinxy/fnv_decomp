#pragma once

class NiAVObject;
class NiFixedString;

// 00C4B310 interns raw text for the duration of a lookup. 00C4B470 borrows
// an existing interned name instead. Both prefer the controller palette.
NiAVObject* __cdecl BSUtilities_GetObjectByName_00c4b310(NiAVObject*, const char*, bool);
NiAVObject* __cdecl BSUtilities_GetObjectByName_00c4b470(NiAVObject*, const NiFixedString&, bool);
NiAVObject* __cdecl BSUtilities_GetObjectByName(NiAVObject*, const char*);
