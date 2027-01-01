"""Win32 water map policies and zone list cleanup, using the real pointer pool."""
from test_x86_pair_map import check


def run():
    check('water_containers', r'''
#include <cassert>
#include "fnv_native_pointer_pool.inl"
#include "fnv_win32_water_containers.inl"

class TESObjectREFR { public: int marker = 9; };
struct TESWaterForm {};
class WaterSurface { public: int marker = 3; };
class WadingWaterData { public: int marker = 5; };

int main()
{
    TESObjectREFR refs[38];
    TESWaterForm form;
    WadingWaterData data;
    WaterSurface surface;
    for (int j = 0; j < 2; ++j)
    {
        WaterRefMap a, b;
        WaterFlagMap flags;
        WaterWadingMap wading;
        assert(a.m_uiHashSize == 37 && b.m_uiHashSize == 37);
        assert(flags.m_uiHashSize == 37 && wading.m_uiHashSize == 37);
        assert(a.m_ppkHashTable != b.m_ppkHashTable);
        for (int i = 0; i < 37; ++i)
            assert(!a.m_ppkHashTable[i] && !b.m_ppkHashTable[i] &&
                   !flags.m_ppkHashTable[i] && !wading.m_ppkHashTable[i]);
        a.SetAt(refs, refs+1);
        a.SetAt(refs+37, refs+2);
        b.SetAt(refs, refs+3);
        TESObjectREFR* out = nullptr;
        assert(a.GetAt(refs, out) && out == refs+1);
        assert(a.GetAt(refs+37, out) && out == refs+2);
        a.RemoveAll();
        assert(!a.GetAt(refs, out) && b.GetAt(refs, out) && out == refs+3);
        flags.SetAt(&form, true);
        bool flag = false;
        assert(flags.GetAt(&form, flag) && flag);
        flags.SetAt(&form, false);
        assert(flags.GetAt(&form, flag) && !flag && flags.m_kItemCount.m_uiCount == 1);
        wading.SetAt(refs, &data);
        WadingWaterData* result = nullptr;
        assert(wading.GetAt(refs, result) && result == &data);
        WaterZoneList list;
        assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
        using Node = NiTListItem<WaterSurface*>;
        auto* first = ::new (list.m_kItemCount.Allocate()) Node{nullptr, nullptr, &surface};
        auto* last = ::new (list.m_kItemCount.Allocate()) Node{nullptr, first, &surface};
        first->m_pkNext = last;
        list.m_pkHead = first;
        list.m_pkTail = last;
        list.m_kItemCount.m_uiCount = 2;
        WaterContainers::Clear(list);
        assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
        assert(list.m_kItemCount.Allocate() == last);
        assert(list.m_kItemCount.Allocate() == first);
        list.m_kItemCount.Deallocate(first);
        list.m_kItemCount.Deallocate(last);
    }
    assert(data.marker == 5 && surface.marker == 3 && refs[1].marker == 9);
}
''', native_allocator=True)


if __name__ == '__main__':
    run()
