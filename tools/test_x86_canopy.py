"""Win32 canopy lookup and device reset without renderer or world startup."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_canopy import MAIN, CELL, EXTRAS


def run():
    native = (ROOT / 'tools/x64/fnv_native_tes_extra_list.inl').read_text(encoding='latin1')
    world = source('src/fallout_shared/tesworldspace.cpp')
    grid = source('src/staging/blk_00440000_od.cpp')
    check('canopy', '\n'.join([r'''
#include <cassert>
#include <mutex>
#include "fnv_win32_canopy.h"
#include "fnv_world_grid.h"
#include "BaseExtraList.h"
void* BaseExtraList::vf00(unsigned) { std::abort(); }
class ExtraDataList : public BaseExtraList {};
class TESObjectCELL {
public:
    unsigned char cCellFlags = 0;
    ExtraDataList extraData;
    bool IsCellInterior() const;
    int GetCanopyShadowMask(NiCanopyTexture**, FnvCanopy::LockedRect**);
};
struct GridCellArray {
    FnvStartup::WorldGridSlots cells{5};
    unsigned GetGridDimension() { return cells.Side(); }
    GridCell* Get(unsigned x, unsigned y) { return cells.Get(x, y); }
};
struct TES {
    GridCellArray* pGridCellA;
    GridCell* GetGridCell(int, int);
    GridCell* GetGridCell_00457050(int, int);
};
TES* g_TES;
''',
        method(native, 'std::recursive_mutex& NativeExtraListLock()'),
        method(native, 'BSExtraData* FindExtra('),
        native[native.index('BSExtraData::BSExtraData('):native.index('void* BaseExtraList::vf00')],
        native[native.index('BSExtraData* BaseExtraList::GetExtraData('):native.index('BSExtraData* ExtraDataList::GetExtraData(')],
        method(world, 'bool TESObjectCELL::IsCellInterior() const'),
        method(source(EXTRAS), 'int FnvCanopy::GetMask('),
        method(source(CELL), 'int TESObjectCELL::GetCanopyShadowMask('),
        method(source('src/fallout_shared/tes.cpp'), 'GridCell* TES::GetGridCell(int'),
        method(grid, 'GridCell* TES::GetGridCell_00457050('),
        'namespace FnvStartup {',
        method(source(MAIN), 'void InvalidateCanopyShadowMasksForDeviceReset()\n{'),
        '}',
        r'''
struct Mask : FnvCanopy::MaskView {
    Mask(NiCanopyTexture* t, unsigned char* p) {
        texture = t;
        state = 2;
        rect = {128, p};
    }
};
int main()
{
    GridCellArray grid;
    TES world{&grid};
    g_TES = &world;
    unsigned char pixels = 71;
    auto* token = reinterpret_cast<NiCanopyTexture*>(&world);
    Mask first(token, &pixels), second(token, &pixels), noTex(nullptr, &pixels);
    Mask inner(token, &pixels), last(token, &pixels);
    BSExtraData decoy(11);
    TESObjectCELL a{}, b{}, c{}, d{}, missing{};
    missing.extraData.pHead = nullptr;
    a.extraData.pHead = &decoy;
    decoy.pNext = &first;
    first.pNext = &second;
    b.extraData.pHead = &noTex;
    c.extraData.pHead = &inner;
    c.cCellFlags = 3;
    d.extraData.pHead = &last;
    d.cCellFlags = 2;
    last.state = 0;
    NiCanopyTexture* tex = nullptr;
    FnvCanopy::LockedRect* lock = nullptr;
    assert(a.GetCanopyShadowMask(&tex, &lock) == 2 && tex == token && lock == &first.rect);
    assert(!c.GetCanopyShadowMask(&tex, &lock) && tex == token && lock == &first.rect);
    assert(!missing.GetCanopyShadowMask(&tex, &lock) && !tex && !lock);
    grid.cells.Set(0, 0, &a);
    grid.cells.Set(2, 1, &b);
    grid.cells.Set(3, 1, &c);
    grid.cells.Set(3, 3, &missing);
    grid.cells.Set(4, 4, &d);
    for (unsigned i = 0; i != 2; ++i) {
        FnvStartup::InvalidateCanopyShadowMasksForDeviceReset();
        assert(!first.rect.pixels && !last.rect.pixels);
        assert(first.rect.pitch == 128 && first.texture == token && first.state == 2);
        assert(second.rect.pixels == &pixels && noTex.rect.pixels == &pixels);
        assert(inner.rect.pixels == &pixels && pixels == 71);
    }
}
''']))


if __name__ == '__main__':
    run()
