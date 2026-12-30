#include "PlayerCharacter.h"
extern PlayerCharacter* _g_thePlayer;

// 006DCD70. Unlike the explicit-point overload, a player reference that
// currently has neither a cell nor a world can use the active TES context.
PathingLocation::PathingLocation(TESObjectREFR* ref)
{
    static_assert(offsetof(TES, pInteriorCell) == 0x34 && offsetof(TES, pWorldSpace) == 0x88);
    auto* cell = ref->GetParentCell();
    auto* world = ref->GetParentWorldSpace();
    if (!cell && !world && ref == ::_g_thePlayer)
    {
        cell = ::g_TES->pInteriorCell;
        if (!cell)
            world = ::g_TES->pWorldSpace;
    }
    // Slot 0x1F4: select the const virtual overload, not the nonvirtual getter.
    SetLocationData(*static_cast<const TESObjectREFR*>(ref)->GetPos(), cell, world);
}
