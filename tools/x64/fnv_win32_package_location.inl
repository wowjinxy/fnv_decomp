// 0055B980 returns the package's location. 00678CA0 reads the signed
// discriminator. 0067F390/0067F3E0 read the union only for kind 0/1.
static_assert(offsetof(TESPackage, pPackLoc) == 0x2C);
static_assert(offsetof(TESPackage::LocationData, locationType) == 0);
static_assert(offsetof(TESPackage::LocationData, object) == 8);
static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);

namespace {
int LocationKind(const TESPackage::LocationData* loc)
{
    return loc ? static_cast<signed char>(loc->locationType) : 2;
}

TESObjectCELL* LocationCell(const TESPackage::LocationData* loc)
{
    return LocationKind(loc) == 1 ? static_cast<TESObjectCELL*>(loc->object.form) : nullptr;
}

TESObjectREFR* LocationRef(const TESPackage::LocationData* loc)
{
    return LocationKind(loc) == 0 ? loc->object.refr : nullptr;
}

// The virtual targets are process +27C and +514, not +22C (current
// package). A missing target can fall back to the actor, but only
// after the package comparison succeeds.
TESObjectREFR* PackageTargetOrSelf(MobileObject* actor, TESPackage* package)
{
    if (!actor || !actor->pCurrentProcess ||
        actor->pCurrentProcess->GetOneTimePackage() != package)
        return nullptr;
    auto* target = actor->pCurrentProcess->GetActiveCombatTarget();
    return target ? target : actor;
}
}

// @fnv 0x00675a50
TESWorldSpace* TESPackage::GetPackageWorldSpace(MobileObject* actor)
{
    auto* loc = pPackLoc;
    TESObjectREFR* ref = nullptr;
    switch (LocationKind(loc))
    {
    case 0:
        ref = LocationRef(loc) ? LocationRef(loc) : actor;
        break;
    case 1:
        return LocationCell(loc) ? LocationCell(loc)->GetParentWorldSpace() : nullptr;
    case 2:
        if (!actor)
            return nullptr;
        if (auto* world = actor->GetPackageStartLocationWorld())
            return world;
        actor->ProcessAnimation(); // 009316C0: refresh the saved start location
        return actor->GetParentWorldSpace();
    case 3:
        return actor ? static_cast<TESWorldSpace*>(actor->Unk_A5()) : nullptr;
    case 4:
    case 5:
        ref = PackageTargetOrSelf(actor, this);
        break;
    case 6:
        ref = actor && actor->GetLinkedRef() ? actor->GetLinkedRef() : actor;
        break;
    }
    return ref ? ref->GetParentWorldSpace() : nullptr;
}

// @fnv 0x00675c20
TESObjectCELL* TESPackage::GetPackageLocationCell(MobileObject* actor)
{
    auto* loc = pPackLoc;
    TESObjectREFR* ref = nullptr;
    switch (LocationKind(loc))
    {
    case 0:
        ref = LocationRef(loc) ? LocationRef(loc) : actor;
        break;
    case 1:
        return LocationCell(loc);
    case 2:
        if (!actor)
            return nullptr;
        if (auto* cell = actor->GetPackageStartLocationInteriorCell())
            return cell;
        actor->ProcessAnimation();
        return actor->TESObjectREFR::GetParentCell();
    case 3:
        return actor ? static_cast<TESObjectCELL*>(actor->Unk_A6()) : nullptr;
    case 4:
    case 5:
        ref = PackageTargetOrSelf(actor, this);
        break;
    case 6:
        ref = actor && actor->GetLinkedRef() ? actor->GetLinkedRef() : actor;
        break;
    }
    return ref ? ref->GetParentCell() : nullptr;
}

// @fnv 0x00675de0
const NiPoint3 TESPackage::GetPackageLocationPosition(MobileObject* actor)
{
    auto* loc = pPackLoc;
    NiPoint3 pos = NiPoint3::ZERO;
    switch (LocationKind(loc))
    {
    case 0:
        if (LocationRef(loc))
            pos = *static_cast<const TESObjectREFR*>(LocationRef(loc))->GetPos();
        else if (actor)
        {
            ::Warning("AI: %s is assigned a reference location that doesnt exist for a package\n", actor->GetName());
            pos = actor->GetEditorPosition();
        }
        break;
    case 1:
        if (auto* cell = LocationCell(loc))
        {
            if (const auto* first = cell->GetFirstRefr())
                pos = *first->GetPos();
            else if (!cell->IsCellInterior())
            {
                // Win32 SHL followed by signed FILD, including negative grids.
                pos.x = static_cast<float>(static_cast<int>(static_cast<unsigned>(LocationCell(loc)->GetCellGridX()) << 12));
                pos.y = static_cast<float>(static_cast<int>(static_cast<unsigned>(LocationCell(loc)->GetCellGridY()) << 12));
                pos.z = 0.0f;
            }
        }
        break;
    case 2:
        if (actor)
        {
            if (!actor->GetExtraData()->GetPackageStartLocation())
                actor->ProcessAnimation();
            pos = *actor->GetPackageStartLocationCoord();
        }
        break;
    case 3:
        if (actor)
            pos = actor->GetEditorPosition();
        break;
    case 4:
    case 5:
        if (const auto* ref = PackageTargetOrSelf(actor, this))
            pos = *ref->GetPos();
        break;
    case 6:
        if (actor && actor->GetLinkedRef())
            pos = *static_cast<const TESObjectREFR*>(actor->GetLinkedRef())->GetPos();
        else if (actor)
        {
            ::Warning("AI: %s is assigned a linked reference and has none for a package\n", actor->GetName());
            pos = actor->GetEditorPosition();
        }
        break;
    }
    return pos;
}
