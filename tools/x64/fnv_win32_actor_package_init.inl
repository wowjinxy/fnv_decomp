// @fnv 0x00893340 Actor::InitPackageLocations
void Actor::Actor_InitPackageLocations(bool useInitial)
{
    if (TESForm::GetDisabled())
        return;
    if (!useInitial)
    {
        pCurrentProcess->ResetPackageState();
        if (GetReferencePersistence())
            pCurrentProcess->SetMobileObjectState(this, false);
        pCurrentProcess->CheckForNewPackage(this, false);
    }

    auto* package = pCurrentProcess->GetCurrentPackage();
    if (!FnvStartup::MainActivationFlag(FnvStartup::MainInstance()) && !pInitialPackage)
        pInitialPackage = package;
    if (useInitial)
        package = pInitialPackage;

    if (package && package->GetPackType() > 2 &&
        !package->IsActorWithinPackageRadius(this, false, -1.0f, false))
    {
        auto* cell = package->GetPackageLocationCell(this);
        auto* world = package->GetPackageWorldSpace(this);
        TESObjectREFR_SetAngleOnReferenceX(3.402823466e+38F);
        // The angle reset also applies to these two non-moving cases.
        if ((!package->pPackLoc || package->pPackLoc->locationType != 1) &&
            package->GetPackType() != 0x0d)
        {
            NiPoint3 pos = package->GetPackageLocationPosition(this);
            SetPos(&pos);
            TESObjectREFR::SetParentCellAndWorldspace(this, cell, world);
        }
    }
    RefreshPackageState();
}
