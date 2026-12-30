// @fnv 0x008b8e90
bool Actor::HasFaction(TESFaction* faction)
{
    auto* changes = GetExtraData()->GetFactionChangesExtra();
    const bool base = GetActorBase()->TESActorBaseData::HasFaction(faction);
    if (!changes)
        return base;
    return (base && !changes->HasMatchingValue(faction)) || changes->HasActiveRank(faction);
}
