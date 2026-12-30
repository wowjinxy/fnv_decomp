#include "fnv_win32_combat_gravity.h"
#include "bhkWorld.h"
#include "hkpWorld.h"

float HK2NI(float);
void* __cdecl hkVector4_getZero();

namespace FnvCombat
{
    float worldGravity = 0.0f;

    // 009A6080. Each 006219C0 read marker asks for the world again.
    // Its conditional 00483710 call is empty on PC, but v37 is not.
    const hkVector4* __fastcall Gravity(bhkWorld* wrapper)
    {
        static_assert(offsetof(hkpWorld, m_gravity) == 0x10 && sizeof(hkVector4) == 16);
        auto* physics = static_cast<hkpWorld*>(wrapper->v37());
        wrapper->v37();
        const auto* result = physics ? &physics->m_gravity
                                     : static_cast<const hkVector4*>(hkVector4_getZero());
        wrapper->v37();
        return result;
    }
}

// @fnv 0x009a6050
void NegateCharacterControllerValue()
{
    const auto* gravity = FnvCombat::Gravity(TESObjectCELL_ExteriorWorld());
    FnvCombat::worldGravity = -HK2NI(gravity->m_fComponents[2]);
}
