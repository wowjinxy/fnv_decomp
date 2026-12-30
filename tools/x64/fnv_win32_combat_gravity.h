#pragma once

class bhkWorld;
class TESObjectCELL;
class hkVector4;

bhkWorld* __cdecl TESObjectCELL_ExteriorWorld();
bhkWorld* __fastcall TESObjectCELL_GetbhkWorld(TESObjectCELL*);

namespace FnvCombat
{
    extern float worldGravity; // PC 011F1C00, positive for downward acceleration
    const hkVector4* __fastcall Gravity(bhkWorld*);
}
