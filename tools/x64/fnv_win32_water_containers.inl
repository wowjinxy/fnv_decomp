// PC 010231F4 / 01023214 / 01023234: three concrete pointer-map vtables.
// Each table owns its bucket storage but borrows keys and pointer values.
#include "NiTMapStorage.inl"
#include "NiTListItem.h"
#include "fnv_win32_water_members.h"
#include "fnv_win32_water_globals.h"
class TESObjectREFR;

namespace WaterContainers
{
    template<class K, class V>
    using Base = NiTMapBase<NiTPointerAllocator<unsigned>, K, V>;
    using Refs = Base<TESObjectREFR*, TESObjectREFR*>;
    using Flags = Base<TESWaterForm*, bool>;
    using Wading = Base<TESObjectREFR*, WadingWaterData*>;

    template<class Map>
    void Init(Map& map)
    {
        using Entry = typename Map::EntryType;
        static_assert(sizeof(Map) == 16 && sizeof(Entry) == 12);
        static_assert(offsetof(Entry, m_key) == 4 && offsetof(Entry, m_val) == 8);
        map.m_kItemCount.m_uiCount = 0;
        const auto bytes = map.m_uiHashSize * sizeof(Entry*);
        map.m_ppkHashTable = static_cast<Entry**>(_NiMalloc_00aa1070(bytes));
        for (unsigned i = 0; i < map.m_uiHashSize; ++i)
            map.m_ppkHashTable[i] = nullptr;
    }

    // 004ED900 -> 004A49E0: clear the payload before recycling the node.
    template<class T>
    void Clear(NiTPointerList<T*>& list)
    {
        auto* node = list.m_pkHead;
        while (node)
        {
            auto* next = node->m_pkNext;
            node->m_element = nullptr;
            list.m_kItemCount.Deallocate(node);
            node = next;
        }
        list.m_kItemCount.m_uiCount = 0;
        list.m_pkHead = list.m_pkTail = nullptr;
    }
}

// Only these three specializations use the TES water pool policy here.
// Keep the general DFALL constructor and its type restrictions unchanged.
#define WATER_POINTER_MAP(BASE, MAP) \
    template<> BASE::NiTMapBase(unsigned size) : m_uiHashSize(size) { WaterContainers::Init(*this); } \
    template<> MAP::NiTPointerMap(unsigned size) : BASE(size) {} \
    template<> MAP::~NiTPointerMap() { RemoveAll(); } \
    template<> BASE::EntryType* MAP::NewItem() \
    { \
        return ::new (m_kItemCount.Allocate()) EntryType; \
    } \
    template<> void MAP::DeleteItem(EntryType* item) \
    { \
        item->m_val = {}; \
        item->~EntryType(); \
        m_kItemCount.Deallocate(item); \
    }

using WaterRefMap = NiTPointerMap<TESObjectREFR*, TESObjectREFR*>;
using WaterFlagMap = NiTPointerMap<TESWaterForm*, bool>;
using WaterWadingMap = NiTPointerMap<TESObjectREFR*, WadingWaterData*>;
WATER_POINTER_MAP(WaterContainers::Refs, WaterRefMap)
WATER_POINTER_MAP(WaterContainers::Flags, WaterFlagMap)
WATER_POINTER_MAP(WaterContainers::Wading, WaterWadingMap)
#undef WATER_POINTER_MAP

WaterZoneList::WaterZoneList()
{
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

WaterZoneList::~WaterZoneList() { WaterContainers::Clear(*this); }

WaterRenderList::WaterRenderList()
{
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

WaterRenderList::~WaterRenderList() { RemoveAll(); }
void WaterRenderList::RemoveAll() { WaterContainers::Clear(*this); }
