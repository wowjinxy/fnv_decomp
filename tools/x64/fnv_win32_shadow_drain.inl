#include "NiTListItem.h"
#include "NiTPointerList.h"
#include "fnv_win32_shadow_entries.inl"

// B5FD60: light flags and texture, or an object's optional bound.
// The two kinds of entries have a common NiRefObject prefix only.
static_assert(offsetof(Item, bound) == 0x20);
static_assert(offsetof(Item, flag_ec) == 0xec);
static_assert(offsetof(Item, flag_fc) == 0xfc);
static_assert(offsetof(Item, field_10c) == 0x10c);
static_assert(offsetof(Owner, list0e4) == 0xe4);
static_assert(offsetof(Owner, list0f0) == 0xf0);
static_assert(offsetof(Owner, list0fc) == 0xfc);
static_assert(offsetof(Owner, list108) == 0x108);
static_assert(offsetof(Owner, list114) == 0x114);
static_assert(offsetof(Owner, field_1e0) == 0x1e0);
static_assert(offsetof(Owner, flag_1fc) == 0x1fc);

template<> inline void TPtrList<Item*>::RemoveAll()
{
    static_assert(offsetof(TListItem<Item*>, m_element) == 8);
    ClearShadowEntries(m_pkHead, m_pkTail, m_uiCount,
                       [](auto* node) { return node->m_pkNext; },
                       [](auto* node) -> auto& { return node->m_element; });
}
