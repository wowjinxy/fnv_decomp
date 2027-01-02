#include "NiAVObjectPropertyLink.h"

void __cdecl _NiFree_00aa10f0(void*);

// A5B230 calls A5AAC0 with an empty smart pointer and releases the
// result immediately. The lookup uses the live list, not property state.
void NiAVObject::RemoveProperty(unsigned int type)
{
    if (static_cast<int>(type) >= NiProperty::COUNT)
        return;

    auto& list = m_kPropertyList;
    using Link = NiTListItem<NiPointer<NiProperty>>;
    static_assert(sizeof(Link) == 12 && offsetof(Link, m_element) == 8);
    for (auto* cursor = list.m_pkHead; cursor;) {
        NiPointer<NiProperty> current(cursor->m_element);
        cursor = cursor->m_pkNext;
        if (!current.m_pObject || static_cast<unsigned>(current->GetType()) != type)
            continue;

        // 57C5D0 -> 57C6A0 searches by identity from the head again
        // after GetType. Never unlink a stale link across a virtual call.
        auto* link = list.m_pkHead;
        while (link && link->m_element.m_pObject != current.m_pObject)
            link = link->m_pkNext;
        if (!link)
            return;

        if (link->m_pkPrev)
            link->m_pkPrev->m_pkNext = link->m_pkNext;
        else
            list.m_pkHead = link->m_pkNext;
        if (link->m_pkNext)
            link->m_pkNext->m_pkPrev = link->m_pkPrev;
        else
            list.m_pkTail = link->m_pkPrev;

        link->~Link();
        _NiFree_00aa10f0(link);
        --list.m_kItemCount.m_uiCount;
        // current holds the property until both links and count are valid.
        return;
    }
}
