extern TESDataHandler* g_dataHandler;

// @fnv 0x008a6a40 Actor::UnlockLockDoorsProcedure
void Actor::RefreshPackageState()
{
    if (!pCurrentProcess || HasHealth(false) || g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading())
        return;
    auto* package = pCurrentProcess->GetCurrentPackage();
    if (!package || !TESObjectREFR::GetParentCell() || package->IsPackageBlockingGreeting())
        return;

    auto visit = [this](bool (__cdecl *callback)(TESObjectREFR*, long)) {
        auto* second = static_cast<const TESObjectREFR*>(this)->GetPos();
        auto* first = static_cast<const TESObjectREFR*>(this)->GetPos();
        auto* cell = TESObjectREFR::GetParentCell();
        ::g_dataHandler->GetReferencesInArea(cell, *first, 5000.0f, *second, 5000.0f,
                                             callback, reinterpret_cast<long>(this));
    };
    if (package->TESPackage_GetLockDoorsAtStart())
        visit(LowProcess::HandlePackageLocationLoaded);
    else if (package->GetUnlockDoorsAtStart())
        visit(LowProcess::HandlePackageTargetLoaded);

    if (package->IsActorWithinPackageRadius(this, false, -1.0f, false) &&
        !pCurrentProcess->IsAnimationStateActive())
    {
        if (package->GetLockDoorsAtLocation())
        {
            visit(LowProcess::HandlePackageLocationLoaded);
            pCurrentProcess->SetAnimationStateActive(true);
        }
        else if (package->GetUnlockDoorsAtLocation())
            visit(LowProcess::HandlePackageTargetLoaded);
    }
}
