// 00568FA0 / 00569000: the returned vectors are borrowed from the
// destination's teleport record, not the record on the departure door.
static const TeleportableReference* LinkedDoorData(TESObjectREFR* ref)
{
    const auto* source = ref->GetTeleport();
    auto* door = source ? source->m_pLinkedDoorReference : nullptr;
    return door ? door->GetTeleport() : nullptr;
}

const NiPoint3& TESObjectREFR::GetLinkedDoorTeleportPosition()
{
    const auto* target = LinkedDoorData(this);
    return target ? target->position : NiPoint3::ZERO;
}

const NiPoint3& TESObjectREFR::GetLinkedDoorTeleportRotation()
{
    const auto* target = LinkedDoorData(this);
    return target ? target->rotation : NiPoint3::ZERO;
}
