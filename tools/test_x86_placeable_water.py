"""Exercise both PC water factories, their native setters and cached returns."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_placeable_water import WATER, FORM, STAGE, HEADER


def run():
    header = source(HEADER)
    declarations = header[header.index('    void ResetFormData();'):header.index('    bool IsFlagSet(')]
    bodies = []
    for path in (WATER, STAGE, FORM):
        text = source(path)
        for line in text.splitlines():
            if line.startswith(('void BGSPlaceableWater::Set', 'void BGSPlaceableWater::BGSPlaceableWater_Set',
                                'void BGSPlaceableWater::ResetFormData(', 'void PlaceableWaterData::',
                                'PlaceableWaterData* BGSPlaceableWater::GetExtraPartList(',
                                'BGSPlaceableWater* TESWaterForm::GetPlaceable')):
                bodies.append(method(text, line))
    check('water', r'''
#include <cassert>
#include <cstdio>
#include <cstring>
#define _sprintf_s sprintf_s
#include "PlaceableWaterData.h"
struct TESForm {
    unsigned notifications = 0;
    char editorID[48] = {};
    void NotifySaveLoadGameOfFormChange() { ++notifications; }
    void SetEditorID_AtRuntime(const char* id) {
        assert(notifications == 1);
        strcpy_s(editorID, id);
    }
};
struct BGSPlaceableWater : TESForm {
    PlaceableWaterData Data;
    BGSPlaceableWater() { Data.FUN_004019f0(); ResetFormData(); }
''' + declarations + r'''
};
struct TESWaterForm {
    BGSPlaceableWater *pPlaceableAutoWater = nullptr, *pPlaceableLODWater = nullptr;
    BGSPlaceableWater* GetPlaceableAutoWater();
    BGSPlaceableWater* GetPlaceableLODWater();
};
''' + '\n'.join(bodies) + r'''
int main() {
    TESWaterForm owner, other;
    BGSPlaceableWater item;
    auto& data = item.Data;
    assert(item.GetExtraPartList() == &data);
    assert(data.flags == 0x10000a4d && !data.m_pOwningWater);
    data.flags = 0xffffffff;
    item.SetOwningWater(&other);
    item.SetRefractsActors(false);
    item.BGSPlaceableWater_SetReflectsLODBuildings(false);
    item.BGSPlaceableWater_SetReflectsLODTrees(false);
    item.BGSPlaceableWater_SetUnderwaterFog(true);
    assert(data.flags == 0x7ffffbcf && data.m_pOwningWater == &other);
    item.BGSPlaceableWater_SetUnderwaterFog(false);
    assert(data.flags == 0xfffffbcf);
    item.ResetFormData();
    assert(data.flags == 0x10000a4d && !data.m_pOwningWater);

    auto a = owner.GetPlaceableAutoWater();
    assert(a->Data.flags == 0x50000e7d && a->Data.m_pOwningWater == &owner);
    assert(!strcmp(a->editorID, "PlaceableAutoWater") && !owner.pPlaceableLODWater);
    auto b = owner.GetPlaceableLODWater();
    assert(a != b && !strcmp(b->editorID, "PlaceableLODWater"));
    assert(b->Data.flags == 0x18000859 && b->Data.m_pOwningWater == &owner);
    a->Data.flags = 13;
    b->SetOwningWater(&other);
    assert(a == owner.GetPlaceableAutoWater() && a->Data.flags == 13);
    assert(b == owner.GetPlaceableLODWater() && b->Data.m_pOwningWater == &other);
    assert(a->notifications == 1 && b->notifications == 1);
    delete b;
    delete a;
}
''', ['include/PlaceableWaterData.h'])


if __name__ == '__main__':
    run()
