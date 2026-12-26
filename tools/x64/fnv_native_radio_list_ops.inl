// Use only for the radio lists of raw pointers and unsigned station IDs.
// Smart-pointer lists have different destruction and comparison rules.
#include "fnv_native_radio_lists.h"

// 00905330. The argument may alias the item that is being removed.
template<class T> static void RemoveRadioItem(BSSimpleList<T>& list, const T& item)
{
    if (!item || list.IsEmpty())
        return;
    if (list.m_item == item)
    {
        list.RemoveHead();
        return;
    }
    for (auto* prev = &list; prev->m_pkNext; prev = prev->m_pkNext)
    {
        auto* node = prev->m_pkNext;
        if (node->m_item == item)
        {
            prev->m_pkNext = node->m_pkNext;
            node->m_pkNext = nullptr;
            delete node;
            return;
        }
    }
}

// 005F65D0 compares the embedded head even for a zero search key.
template<class T> static bool HasRadioItem(BSSimpleList<T>& list, T& item)
{
    for (auto* node = &list; node; node = node->m_pkNext)
        if (node->m_item == item)
            return true;
    return false;
}

// 00726C60 only replaces the item on a nonzero input.
using RadioStationPtr = FalloutRadio::RadioStationState*;
using RadioReceiverPtr = FalloutRadio::RadioReceiver*;
template<> void BSSimpleList<RadioStationPtr>::Remove(const RadioStationPtr& item) { RemoveRadioItem(*this, item); }
template<> void BSSimpleList<RadioReceiverPtr>::Remove(const RadioReceiverPtr& item) { RemoveRadioItem(*this, item); }
template<> void BSSimpleList<unsigned>::Remove(const unsigned& item) { RemoveRadioItem(*this, item); }
template<> bool BSSimpleList<RadioStationPtr>::IsInList(RadioStationPtr& item) { return HasRadioItem(*this, item); }
template<> bool BSSimpleList<RadioReceiverPtr>::IsInList(RadioReceiverPtr& item) { return HasRadioItem(*this, item); }
template<> bool BSSimpleList<unsigned>::IsInList(unsigned& item) { return HasRadioItem(*this, item); }
template<> void BSSimpleList<RadioStationPtr>::SetItem(const RadioStationPtr& item) { if (item) m_item = item; }
template<> void BSSimpleList<RadioReceiverPtr>::SetItem(const RadioReceiverPtr& item) { if (item) m_item = item; }
template<> void BSSimpleList<unsigned>::SetItem(const unsigned& item) { if (item) m_item = item; }
