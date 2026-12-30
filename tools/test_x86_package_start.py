"""Exercise native Win32 package-start storage, fallback and linked-reference reads."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    objects = source('src/fallout_shared/extradataobjects.cpp')
    lists = source('src/fallout_shared/extradatalist.cpp')
    refs = source('src/fallout_shared/tesobjectrefr.cpp')
    cell = source('src/fallout_shared/tesobjectcell.cpp')
    begin = lists.index('BSExtraData::BSExtraData(unsigned char type)')
    check('package_start', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "ExtraPackageStartLocation.h"
''', source('include/ExtraLinkedRef.h').replace('#pragma once', '').replace('public:',
    'public: ExtraLinkedRef() : BSExtraData(0x51) {}'), r'''
ExtraLinkedRef::~ExtraLinkedRef() = default;
bool ExtraLinkedRef::Compare(BSExtraData*) { assert(false); return true; }
struct TESForm {
    unsigned type;
    unsigned GetFormType() const { return type; }
};
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {
public:
    struct { TESObjectREFR* m_item; } references{};
    int locks = 0;
    void CellRefLockEnter() { assert(locks++ == 0); }
    void CellRefLockLeave() { assert(locks++ == 1); }
    TESObjectREFR* GetFirstRefr();
};
struct ExtraDataList {
    BSExtraData* start = nullptr;
    ExtraLinkedRef* link = nullptr;
    BSExtraData* GetExtraData(unsigned char t) {
        assert(t == 0x18 || t == 0x51);
        return t == 0x18 ? start : link;
    }
    void AddExtra(BSExtraData* item) {
        assert(!start && item->cEtype == 0x18);
        start = item;
    }
    FnvPackageStart* GetPackageStartLocation();
    void SetPackageStartLocation(TESWorldSpace*, TESObjectCELL*, const NiPoint3&, float);
    TESObjectREFR* GetLinkedRef();
};
class TESObjectREFR {
public:
    ExtraDataList m_Extra;
    struct { NiPoint3 Angle; } data;
    NiPoint3 here;
    unsigned changes = 0;
    virtual NiPoint3* GetPos() const { return const_cast<NiPoint3*>(&here); }
    void MarkAsModified(unsigned mask) { assert(!changes); changes = mask; }
    TESObjectREFR* GetLinkedRef();
    TESWorldSpace* GetPackageStartLocationWorld();
    TESObjectCELL* GetPackageStartLocationInteriorCell();
    const NiPoint3* GetPackageStartLocationCoord();
    void RelocateTo(TESWorldSpace*, TESObjectCELL*, const NiPoint3&, float);
    void TESObjectREFR_SetAngleOnReferenceX(float);
};
''', lists[begin:lists.index('void* BaseExtraList::vf00', begin)],
        objects[objects.index('ExtraPackageStartLocation::~ExtraPackageStartLocation()'):objects.index('// @fnv 0x00432650')],
        method(objects, 'ExtraPackageStartLocation::ExtraPackageStartLocation(TESWorldSpace*'),
        method(objects, 'bool ExtraPackageStartLocation::Compare('),
        method(lists, 'FnvPackageStart* ExtraDataList::GetPackageStartLocation('),
        method(lists, 'void ExtraDataList::SetPackageStartLocation('),
        method(lists, 'TESObjectREFR* ExtraDataList::GetLinkedRef('),
        method(refs, 'TESObjectREFR* TESObjectREFR::GetLinkedRef('),
        method(refs, 'TESWorldSpace* TESObjectREFR::GetPackageStartLocationWorld('),
        method(refs, 'TESObjectCELL* TESObjectREFR::GetPackageStartLocationInteriorCell('),
        method(refs, 'const NiPoint3* TESObjectREFR::GetPackageStartLocationCoord('),
        method(refs, 'void TESObjectREFR::RelocateTo('),
        method(refs, 'void TESObjectREFR::TESObjectREFR_SetAngleOnReferenceX('),
        method(cell, 'TESObjectREFR* TESObjectCELL::GetFirstRefr('), r'''
int main() {
    TESObjectREFR ref, other;
    TESObjectCELL cell;
    TESWorldSpace world;
    cell.type = 0x39;
    world.type = 0x41;
    assert(!ref.GetLinkedRef() && !ref.GetPackageStartLocationWorld());
    assert(!ref.GetPackageStartLocationInteriorCell());
    assert(ref.GetPackageStartLocationCoord() == &ref.here);
    assert(!cell.GetFirstRefr() && cell.locks == 2);
    cell.locks = 0;
    cell.references.m_item = &other;
    assert(cell.GetFirstRefr() == &other && cell.locks == 2);
    ExtraLinkedRef link;
    link.m_pLinkedReference = &other;
    ref.m_Extra.link = &link;
    NiPoint3 point;
    point.x = -9; point.y = 6; point.z = 2;
    ref.RelocateTo(&world, &cell, point, 4.5f);
    auto* record = static_cast<ExtraPackageStartLocation*>(ref.m_Extra.start);
    assert(ref.changes == 0x800 && ref.GetPackageStartLocationWorld() == &world);
    assert(!ref.GetPackageStartLocationInteriorCell() && ref.GetLinkedRef() == &other);
    assert(ref.GetPackageStartLocationCoord() == &record->placement.pos);
    assert(record->placement.rotation == 4.5f && !memcmp(&point, &record->placement.pos, 12));
    ExtraPackageStartLocation copy(&world, nullptr, &point, 4.5f);
    assert(record->Compare(&link) && !record->Compare(&copy));
    for (int i = 0; i < sizeof(copy.placement); ++i) {
        auto& byte = reinterpret_cast<unsigned char*>(&copy.placement)[i];
        byte ^= 1;
        assert(record->Compare(&copy));
        byte ^= 1;
    }
    point.x = 1; point.y = 2; point.z = 3;
    ref.changes = 0;
    ref.RelocateTo(nullptr, &cell, point, -7.f);
    assert(ref.changes == 0x800 && ref.m_Extra.start == record);
    assert(!ref.GetPackageStartLocationWorld() && ref.GetPackageStartLocationInteriorCell() == &cell);
    assert(record->placement.rotation == 4.5f && !memcmp(&point, ref.GetPackageStartLocationCoord(), 12));
    ref.m_Extra.SetPackageStartLocation(nullptr, nullptr, point, 0);
    assert(!ref.GetPackageStartLocationWorld() && !ref.GetPackageStartLocationInteriorCell());
    ref.data.Angle = point;
    ref.changes = 0;
    ref.TESObjectREFR_SetAngleOnReferenceX(-8);
    assert(ref.changes == 2 && ref.data.Angle.x == -8 && ref.data.Angle.y == 2 && ref.data.Angle.z == 3);
    assert(ref.GetLinkedRef() == &other);
    delete ref.m_Extra.start;
}
''']), headers=['include/BSExtraData.h', 'include/NiPoint3.h', 'include/ExtraPackageStartLocation.h'])


if __name__ == '__main__':
    run()
