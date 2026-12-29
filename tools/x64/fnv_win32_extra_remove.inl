// 0040FE80 tests the presence bits, not the linked list.
static bool HasExtraBit(const BaseExtraList& list, unsigned char type)
{
    return type / 8 < sizeof list.iFlags && (list.iFlags[type / 8] & (1u << (type % 8))) != 0;
}

bool BaseExtraList::HasExtraData(unsigned char type) { return HasExtraBit(*this, type); }

// @fnv 0x00410220
BSExtraData* BaseExtraList::GetExtraData(unsigned char type) const
{
    if (!HasExtraBit(*this, type))
        return nullptr;
    if (auto* hit = BaseExtraList_GetLastExtra(this, type))
        return hit;
    const ExtraListGuard guard("BaseExtraList::GetExtraData()");
    auto* extra = FindExtra(*this, type);
    if (extra)
        BaseExtraList_SetLastExtra(this, extra);
    return extra;
}

// @fnv 0x004102d0
BSExtraData* BaseExtraList::GetPrevExtraData(unsigned char type)
{
    if (!HasExtraData(type))
        return nullptr;
    const ExtraListGuard guard("BaseExtraList::GetPrevExtraData()");
    BSExtraData* previous = nullptr;
    for (auto* it = pHead; it && it->cEtype != type; it = it->pNext)
        previous = it;
    return previous;
}

// @fnv 0x00410020
void BaseExtraList::RemoveExtra(BSExtraData* extra, bool destroy)
{
    if (!extra)
        return;
    const ExtraListGuard guard("BaseExtraList::RemoveExtra()");
    const auto type = extra->cEtype;
    // The caller supplies the first record of its type (e.g. 551480).
    auto* previous = GetPrevExtraData(type);
    (previous ? previous->pNext : pHead) = extra->pNext;
    BaseExtraList_ClearLastExtra(this, type);
    if (destroy)
        delete extra;
    else
        extra->pNext = nullptr;
    SetPresent(*this, type, false);
    AdvanceExtraStamp(); // 4100E7: additional to the one inside 40F7D0
}

// @fnv 0x00410140
void BaseExtraList::RemoveExtra(unsigned char type)
{
    const ExtraListGuard guard("BaseExtraList::RemoveExtra()");
    auto** link = &pHead;
    while (auto* extra = *link)
    {
        if (extra->cEtype == type)
        {
            *link = extra->pNext;
            BaseExtraList_ClearLastExtra(this, type);
            delete extra;
            break;
        }
        link = &extra->pNext;
    }
    SetPresent(*this, type, false);
}
