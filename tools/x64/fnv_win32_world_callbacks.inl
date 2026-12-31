#include "fnv_win32_world_callbacks.h"

namespace FnvWorldCallbacks {
Transform transform = nullptr;
Debug debug = nullptr;
}

// @fnv 0x004505d0
void __cdecl bhkNiCollisionObject_SetTransChangeCallback(FnvWorldCallbacks::Transform callback)
{
    FnvWorldCallbacks::transform = callback;
}

// @fnv 0x004505e0
void __cdecl bhkNiCollisionObject_SetDebugDisplayCallback(FnvWorldCallbacks::Debug callback)
{
    FnvWorldCallbacks::debug = callback;
}

namespace FnvStartup {
// TES::TES, 0044fe15. Install only; constructing the world does not fire either callback.
void InstallWorldCollisionCallbacks()
{
    bhkNiCollisionObject_SetTransChangeCallback(fnv_00577450::TESObjectREFR_TransChangeCallback);
    bhkNiCollisionObject_SetDebugDisplayCallback(FnvWorldCallbacks::DebugDisplay);
}
}
