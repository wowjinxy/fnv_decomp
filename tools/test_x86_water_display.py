"""Win32 grouped water visibility: production list/flag code, virtual node boundary."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_water_startup import TES, WATER
from x86_water_system import WORLD
from x86_water_display import LISTS
from x86_placeable_water import WATER as PLACEABLE


def run():
    water = source(WATER)
    tile = source('src/bsmenu/tile3d.cpp')
    ref = (ROOT / 'tools/x64/fnv_native_tes_reference_cell.inl').read_text(encoding='latin1')
    check('water_display', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include "NiTListItem.h"
#include "NiTPointerList.h"
struct NiAVObject {
    enum { APP_CULLED = 1 };
    char pad[0x30];
    unsigned m_uFlags;
    void SetBit(bool, unsigned int);
    void SetAppCulled(bool);
    bool GetAppCulled_00456610();
};
struct NiNode : NiAVObject {
    void SetAppCulled(bool) = delete; // must use base writer
};
struct PlaceableWaterData { unsigned flags; };
struct TESBoundObject { char pad[0x48]; };
struct BGSPlaceableWater : TESBoundObject {
    PlaceableWaterData Data;
    PlaceableWaterData* GetExtraPartList();
    bool IsFlagSet(unsigned int);
};
struct TESObjectREFR {
    char pad[0x20];
    struct { TESBoundObject* m_pPlacedObject; } data;
    TESBoundObject* GetObjectReference();
    NiNode* read;
    NiNode* write;
    unsigned calls;
    void (*onFetch)();
    NiNode* GetNiNode() {
        if (onFetch) onFetch();
        return calls++ == 0 ? read : write;
    }
};
struct WaterSurface {
    char pad[0x24];
    NiTPointerList<TESObjectREFR*> m_kWaterReferences;
};
struct TESWaterSystem {
    char pad[0x3c];
    NiTPointerList<WaterSurface*> m_kWaterZoneList;
    void DisplayWater(bool, bool, bool);
};
''', LISTS,
        next(line for line in ref.splitlines() if line.startswith('TESBoundObject* TESObjectREFR::GetObjectReference() {')),
        method(source(PLACEABLE), 'PlaceableWaterData* BGSPlaceableWater::GetExtraPartList()'),
        method(source(TES), 'bool __thiscall BGSPlaceableWater::IsFlagSet('),
        method(water, 'bool __fastcall CheckWaterFlag8000000('),
        method(tile, 'inline void NiAVObject::SetBit('),
        method(tile, 'void NiAVObject::SetAppCulled('),
        method(source(WORLD), 'bool NiAVObject::GetAppCulled_00456610()'),
        method(water, 'void TESWaterSystem::DisplayWater('),
        r'''
NiTListItem<WaterSurface*> first;
NiTListItem<TESObjectREFR*> item;
void unlinkNext() {
    first.m_pkNext = nullptr;
    item.m_pkNext = nullptr;
}

int main() {
    TESWaterSystem water{};
    water.DisplayWater(false, true, true);
    WaterSurface a{}, empty{}, b{};
    NiTListItem<WaterSurface*> last{nullptr, nullptr, &b}, mid{&last, nullptr, &empty};
    first = {&mid, nullptr, &a};
    water.m_kWaterZoneList.m_pkHead = &first;
    assert(!water.m_kWaterZoneList.GetNextPos(nullptr));
    assert(&water.m_kWaterZoneList.Get(&first) == &first.m_element);
    NiNode read{}, written{}, normal{}, other{};
    BGSPlaceableWater lod{}, plain{};
    lod.Data.flags = 0x08000000;
    plain.Data.flags = ~lod.Data.flags;
    TESObjectREFR r1{}, r2{}, r3{};
    r1.data.m_pPlacedObject = r3.data.m_pPlacedObject = &lod;
    r2.data.m_pPlacedObject = &plain;
    r1.read = &read;
    r1.write = &written;
    r2.read = r2.write = &normal;
    r3.read = r3.write = &other;
    NiTListItem<TESObjectREFR*> second{nullptr, nullptr, &r2}, third{nullptr, nullptr, &r3};
    item = {&second, nullptr, &r1};
    a.m_kWaterReferences.m_pkHead = &item;
    assert(!a.m_kWaterReferences.GetNextPos(nullptr));
    assert(&a.m_kWaterReferences.Get(&item) == &item.m_element);
    b.m_kWaterReferences.m_pkHead = &third;
    for (int flags = 0; flags < 8; ++flags) {
        const bool visible = flags & 1, onlyLod = flags & 2, inverse = flags & 4;
        read.m_uFlags = 0xA4;
        written.m_uFlags = 0xE0;
        other.m_uFlags = normal.m_uFlags = 0xB7;
        r1.calls = r2.calls = r3.calls = 0;
        water.DisplayWater(visible, onlyLod, inverse);
        assert(r1.calls == 1u + inverse && r3.calls == r1.calls);
        assert(r2.calls == (onlyLod ? 0u : r1.calls));
        assert(read.m_uFlags == (inverse || visible ? 0xA4 : 0xA5));
        assert(written.m_uFlags == (inverse ? 0xE1 : 0xE0));
        assert(other.m_uFlags == (inverse || visible ? 0xB6 : 0xB7));
        assert(normal.m_uFlags == (onlyLod ? 0xB7 : other.m_uFlags));
    }
    r1.calls = r2.calls = r3.calls = 0;
    r1.onFetch = unlinkNext;
    water.DisplayWater(true, false, false);
    assert(r1.calls == 1 && r2.calls == 1 && r3.calls == 1);
}
''']), ('include/NiTListItem.h',))


if __name__ == '__main__':
    run()
