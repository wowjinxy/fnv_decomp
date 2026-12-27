// 00418460: type 2B stores a pointer, unlike type 68's inline radio data.
static_assert(sizeof(ExtraTeleport) == 0x10 && offsetof(ExtraTeleport, data) == 0x0C);
TeleportableReference* ExtraDataList::GetTeleport()
{
    auto* extra = static_cast<ExtraTeleport*>(GetExtraData(0x2B));
    return extra ? extra->data : nullptr;
}
