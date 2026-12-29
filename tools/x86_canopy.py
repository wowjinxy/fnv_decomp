"""Win32 canopy-shadow mask lookup, placement and pre-reset invalidation."""
from x86_doors import block, edit

EXTRAS = 'src/fallout_shared/extradatalist.cpp'
CELL = 'src/fallout_shared/tesobjectcell.cpp'
GRID = 'src/fallout_shared/gridcell.cpp'
MAIN = 'src/fallout/misc/main.cpp'


def canopy(text, path):
    if path == 'include/TESObjectCELL.h':
        text = edit(text, '    int GetCanopyShadowMask(int, int);',
                    '    int GetCanopyShadowMask(NiCanopyTexture**, FnvCanopy::LockedRect**);')
        return 'namespace FnvCanopy { struct LockedRect; }\n' + text
    if path == EXTRAS:
        text = block(text, 'struct Str580\n', 'struct FUN_0041c5e0_base_cls', '''
// @fnv 0x0041c580
int FnvCanopy::GetMask(ExtraDataList& list, NiCanopyTexture** texture, LockedRect** rect)
{
    auto* mask = static_cast<MaskView*>(list.BaseExtraList::GetExtraData(10));
    *texture = nullptr;
    *rect = nullptr;
    if (!mask)
        return 0;
    *texture = mask->texture;
    *rect = &mask->rect;
    return mask->state;
}

''')
    elif path == CELL:
        text = block(text, 'struct FUN_0041c580_Class\n', 'namespace fnv_00548740 {', '''
// @fnv 0x005477f0
int TESObjectCELL::GetCanopyShadowMask(NiCanopyTexture** texture, FnvCanopy::LockedRect** rect)
{
    if (IsCellInterior())
        return 0; // No output writes in the PC interior branch.
    return FnvCanopy::GetMask(extraData, texture, rect);
}

''')
        # 00547A18/00547B87 access cell+28 directly. Do not introduce
        # the extra interior test in front of the adjacent-cell lookup.
        text = block(text, 'class C5479C0List\n', 'class C5479C0DataHandler\n',
                     'class C5479C0Cell : public TESObjectCELL {};\n')
        text = edit(text, '            pkTargetCell->GetLandList()->FindLand(&pkL, reinterpret_cast<C5479C0Grid**>(apRect));', '''
            NiCanopyTexture* texture;
            FnvCanopy::LockedRect* rect;
            FnvCanopy::GetMask(pkTargetCell->extraData, &texture, &rect);
            pkL = reinterpret_cast<C5479C0Land*>(texture);
            *apRect = reinterpret_cast<MaskTexture*>(rect);''')
        text = block(text, 'struct CellLand\n{\n    void GetExtraDataNameAndPtr', 'struct CellName\n', '')
        text = edit(text, '    CellLand* GetExtraDataList();\n', '')
        text = edit(text, '    GetExtraDataList()->GetExtraDataNameAndPtr(&pTexture, &pPixels);', '''
    NiCanopyTexture* texture;
    FnvCanopy::LockedRect* rect;
    FnvCanopy::GetMask(extraData, &texture, &rect);
    pTexture = reinterpret_cast<MaskTexture*>(texture);
    pPixels = reinterpret_cast<MaskPixels*>(rect);''')
        text = edit(text, '    bool FUN_00425fd0();\n    CellName* FUN_0054ddd0();', '    CellName* FUN_0054ddd0();')
        text = edit(text, 'if (FUN_00425fd0() || !*FUN_0054ddd0()', 'if (IsCellInterior() || !*FUN_0054ddd0()')
    elif path == GRID:
        text = block(text, 'struct LoadInfo\n{\n    int a;\n    int iFlag;', 'NiTexturingProperty* TESRegionDataLandscape_', '')
        text = edit(text, '    LoadInfo* pInfo9;', '    FnvCanopy::LockedRect* pInfo9 = nullptr;')
        text = edit(text, '    Obj* pTexVal;', '    NiCanopyTexture* pTexVal = nullptr;')
        text = edit(text, '    Cell* pCam9;', '    TESObjectCELL* pCam9;')
        text = edit(text, 'reinterpret_cast<Cell*>(Get(i, julietz59_2)->pCell)', 'Get(i, julietz59_2)->pCell')
        text = edit(text, 'pCam9->GetTexInfo(', 'pCam9->GetCanopyShadowMask(')
        text = edit(text, 'pInfo9->iFlag', 'pInfo9->pixels', 2)
        text = edit(text, 'pTexVal->GetTex()', 'reinterpret_cast<Obj*>(pTexVal)->GetTex()')
    elif path == MAIN:
        text = edit(text, 'void InvalidateCanopyShadowMasksForDeviceReset();', '''
// 008725F5..0087268F: the exterior grid owns its slots, not their cells.
void InvalidateCanopyShadowMasksForDeviceReset()
{
    const int side = static_cast<int>(::g_TES->pGridCellA->GetGridDimension());
    for (int x = 0; x < side; ++x)
        for (int y = 0; y < side; ++y)
            if (auto* cell = ::g_TES->GetGridCell_00457050(x, y)->pCell) {
                NiCanopyTexture* texture = nullptr;
                FnvCanopy::LockedRect* rect = nullptr;
                cell->GetCanopyShadowMask(&texture, &rect);
                if (texture && rect && rect->pixels)
                    rect->pixels = nullptr;
            }
}
''')
    else:
        return text
    return '#include "fnv_win32_canopy.h"\n' + text
