namespace {
// 004186C0 / 00418690. Read only this list, even for the linked door.
int DirectOwnerRank(ExtraDataList& data)
{
    auto* rank = static_cast<ExtraRank*>(data.GetExtraData(0x23));
    return rank ? rank->m_iRank : -1;
}

TESGlobal* DirectOwnerGlobal(ExtraDataList& data)
{
    auto* global = static_cast<ExtraGlobal*>(data.GetExtraData(0x22));
    return global ? global->pGlobalForm : nullptr;
}
}

// @fnv 0x00567960
TESGlobal* TESObjectREFR::GetOwnershipGlobal()
{
    auto* global = DirectOwnerGlobal(m_Extra);
    if (!global)
    {
        auto* link = GetTeleport();
        if (link && link->m_pLinkedDoorReference)
            global = DirectOwnerGlobal(link->m_pLinkedDoorReference->m_Extra);
    }
    if (!global && GetParentCell())
        global = DirectOwnerGlobal(GetParentCell()->extraData);
    return global;
}

// @fnv 0x005679f0
int TESObjectREFR::GetOwnershipRank()
{
    int rank = DirectOwnerRank(m_Extra);
    if (rank == -1)
    {
        auto* link = GetTeleport();
        if (link && link->m_pLinkedDoorReference)
            rank = DirectOwnerRank(link->m_pLinkedDoorReference->m_Extra);
    }
    if (rank == -1)
    {
        auto* zone = FindEncounterZone();
        if (zone && zone != BGSEncounterZone_GetNoZone())
            rank = static_cast<signed char>(zone->Data.m_cRank);
        if (rank == -1 && GetParentCell())
            rank = DirectOwnerRank(GetParentCell()->extraData);
    }
    return rank == -1 ? 0 : rank;
}

// @fnv 0x005785e0 TESObjectREFR::IsAnOwner
bool TESObjectREFR::CanBeUsed(Actor* actor, bool useFaction)
{
    TESForm* owner = nullptr;
    TESGlobal* global = nullptr;
    if (GetOwner())
    {
        owner = GetOwner();
        GetOwnershipRank(); // Queried, but not compared by this PC routine.
        global = GetOwnershipGlobal();
    }
    if (!owner)
        return true;
    if (!actor)
        return false;
    auto* base = reinterpret_cast<TESBoundObject*>(actor->GetActorUnk0148());
    if (!base)
        base = actor->GetObjectReference();

    TESActorBase* actorBase = nullptr;
    switch (base->GetFormType())
    {
        case 42:
        case 43:
            actorBase = dynamic_cast<TESActorBase*>(base);
            break;
    }
    if (owner == base)
        return true;
    auto* faction = owner->GetFormType() == 8 ? static_cast<TESFaction*>(owner) : nullptr;
    if (faction && (faction->data.iFlags & 0x200))
        useFaction = true;

    if (!faction || !useFaction)
    {
        // 0057870E: neither result of the global check grants access.
        if (global)
            (void)global->GetValue();
        return false;
    }
    return actorBase && actor->HasFaction(faction);
}
