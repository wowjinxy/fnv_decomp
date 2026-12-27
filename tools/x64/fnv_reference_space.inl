// 00575CA0: persistent references fall back only to the parent world.
static_assert(offsetof(TESObjectREFR, pParentCell) == 0x40 && offsetof(TESObjectREFR, m_Extra) == 0x44);
void* TESObjectREFR::GetSpace()
{
    if (pParentCell) {
        if (auto* world = pParentCell->GetParentWorldSpace())
            return world;
        return pParentCell;
    }
    auto* persistent = GetExtraData()->GetPersistentCell();
    return persistent ? persistent->GetParentWorldSpace() : nullptr;
}
