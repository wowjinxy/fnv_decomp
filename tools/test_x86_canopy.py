"""Win32 canopy lookup and device reset without renderer or world startup."""
from test_x86_actor_stop import source, method
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER
from x86_canopy import MAIN, CELL, EXTRAS
from x86_cell_middle_low import native_lists


def run():
    native = native_lists()
    extra = source(EXTRAS)
    world = source('src/fallout_shared/tesworldspace.cpp')
    grid = source('src/staging/blk_00440000_od.cpp')
    check('canopy', '\n'.join([lock_support(source(OWNER), extra), r'''
#include <cassert>
#include "fnv_win32_extra_cache.inl"
#include "fnv_win32_canopy.h"
#include "fnv_world_grid.h"
RecursiveSpinLock g_011c3920;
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
        method(native, 'void SetPresent('),
        method(native, 'BSExtraData* FindExtra('),
        method(extra, 'bool __cdecl BaseExtraList_IsHighUseExtra('),
        method(native, 'BSExtraData* BaseExtraList::AddExtra('),
        native[native.index('BSExtraData::BSExtraData('):native.index('void* BaseExtraList::vf00')],
        native[native.index('BSExtraData* BaseExtraList::GetExtraData('):native.index('BSExtraData* ExtraDataList::GetExtraData(')],
        method(world, 'bool TESObjectCELL::IsCellInterior() const'),
        method(extra, 'int FnvCanopy::GetMask('),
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
    a.extraData.AddExtra(&decoy);
    a.extraData.AddExtra(&first);
    a.extraData.AddExtra(&second);
    b.extraData.AddExtra(&noTex);
    c.extraData.AddExtra(&inner);
    c.cCellFlags = 3;
    d.extraData.AddExtra(&last);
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
''']), headers=('include/BaseExtraList.h', 'include/BSExtraData.h'))


if __name__ == '__main__':
    run()
