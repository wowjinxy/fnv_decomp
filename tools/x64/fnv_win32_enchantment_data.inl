// MagicItem's secondary vtable receives this at +18. The C++ overrides
// supply that adjustment; the data offsets below are on the whole form.
static_assert(offsetof(EnchantmentItem, type) == 0x34);
static_assert(offsetof(EnchantmentItem, charge) == 0x38);
static_assert(offsetof(EnchantmentItem, cost) == 0x3C);
static_assert(offsetof(EnchantmentItem, flags) == 0x40);

// 00409360 returns true for a difference, despite the base declaration's name.
bool EnchantmentItem::IsMagicItemEqual(MagicItem* other)
{
    auto* item = dynamic_cast<EnchantmentItem*>(other);
    return !item || item->charge != charge || item->cost != cost ||
           item->type != type || item->flags != flags;
}

// 00409400 copies only these fields, not the padding following the flags.
void EnchantmentItem::CopyMagicItemData(MagicItem* other)
{
    if (auto* item = dynamic_cast<EnchantmentItem*>(other))
    {
        charge = item->charge;
        cost = item->cost;
        type = item->type;
        flags = item->flags;
    }
}
