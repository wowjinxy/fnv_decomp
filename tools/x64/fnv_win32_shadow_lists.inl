#include "fnv_win32_shadow_entries.inl"

// At B5E79D / B5E7AD the specialized object-list base owns destruction.
// The light queues still use the derived destructor to do that work.
template<> inline ShadowSceneList<NiAVObject>::~ShadowSceneList() = default;

inline void ShadowList::RemoveAll()
{
    static_assert(offsetof(ShadowListItem, light) == 8);
    ClearShadowEntries(head, tail, count,
                       [](auto* item) { return item->next; },
                       [](auto* item) -> auto& { return item->light; });
}

template<class T> inline void ShadowSceneList<T>::RemoveAll()
{
    ClearShadowQueue<T>(*this);
}
