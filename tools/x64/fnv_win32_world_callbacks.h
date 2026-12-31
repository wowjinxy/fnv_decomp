#pragma once

class bhkNiCollisionObject;
class NiAVObject;
class NiColor;

namespace fnv_00577450 {
void __cdecl TESObjectREFR_TransChangeCallback(bhkNiCollisionObject*, unsigned);
}

namespace FnvWorldCallbacks {
using Transform = void(__cdecl*)(bhkNiCollisionObject*, unsigned);
using Debug = void(__cdecl*)(NiAVObject*, NiColor*);

extern Transform transform; // 01267b68
extern Debug debug;         // 01267b64
void __cdecl DebugDisplay(NiAVObject*, NiColor*);
}
