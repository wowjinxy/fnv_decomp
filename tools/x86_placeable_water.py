"""PC placeable water: typed flag setters and owning form, not sound."""
from x86_doors import block, edit

WATER = 'src/fallout_shared/bgsplaceablewater.cpp'
FORM = 'src/fallout_shared/teswaterform.cpp'
STAGE = 'src/staging/blk_00580000_od.cpp'
HEADER = 'include/BGSPlaceableWater.h'

# Flag bits from the immediate arguments to 004FC990. The top bit is
# negative logic (004FC420); the two kinds of reset are not equivalent.
DATA = '''
static_assert(sizeof(BGSPlaceableWater) == 0x50);
static_assert(offsetof(BGSPlaceableWater, Data) == 0x48);
static_assert(sizeof(PlaceableWaterData) == 8);
static_assert(offsetof(PlaceableWaterData, flags) == 0);
static_assert(offsetof(PlaceableWaterData, m_pOwningWater) == 4);

// 00624700: address of the inline data, not a pointer loaded from it.
PlaceableWaterData* BGSPlaceableWater::GetExtraPartList()
{
    return &Data;
}

// 00843170 clears both full words. Not the 004FC790 file record reset.
void PlaceableWaterData::Reinitialize()
{
    flags = 0;
    m_pOwningWater = nullptr;
}

void PlaceableWaterData::FUN_004019f0()
{
    Reinitialize();
}

// 00589F50 also occurs on unrelated types with a field at +4C.
void BGSPlaceableWater::SetOwningWater(TESWaterForm* form)
{
    Data.m_pOwningWater = form;
}
'''


def placeable_water(text, path):
    if path == HEADER:
        anchor = '    void SetFlag80(bool value);'
        return edit(text, anchor, '''    void SetOwningWater(TESWaterForm*);
    void SetRefractsActors(bool);
    void BGSPlaceableWater_SetReflectsLODBuildings(bool);
    void BGSPlaceableWater_SetReflectsLODTrees(bool);
''' + anchor)
    if path == WATER:
        # Keep the mapped masks and bodies, binding them to the actual
        # receiver instead of the translation-unit-local shadow classes.
        for addr in ('004fc380', '004fc450', '004fc420', '004fc360',
                     '004fc3a0', '004fc3c0', '004fc3e0', '004fc400',
                     '004fc470', '004fc490', '005802d0'):
            owner = 'FUN_' + addr + '_shell'
            text = block(text, 'struct ' + owner + ' :', '// @fnv 0x' + addr, '')
            text = edit(text, 'void ' + owner + '::', 'void BGSPlaceableWater::')
        text = edit(text, 'namespace fnv_004fc450 {', '')
        text = edit(text, '}  // namespace fnv_004fc450', '')
        text = edit(text, '::BGSPlaceableWater_SetRefractsLand(', '::SetRefractsLand(')
        text = edit(text, 'void FUN_004fc990_t::', 'void BGSPlaceableWater::')
        text = edit(text, '((BGSPlaceableWater*)this)->GetExtraPartList()', 'GetExtraPartList()', 2)
        text = edit(text, 'reinterpret_cast<FUN_004fc990_t*>(this)->', '')
        return edit(text, '((FUN_004fc990_t*)this)->', '', 9) + DATA
    if path == STAGE:
        # These five setters are the only mapped routines before 00581FB0.
        start = 'struct FUN_004fc990_t\n{\n    void __thiscall'
        end = 'struct FUN_00581fb0_Class'
        if text[text.index(start):text.index(end)].count('// @fnv ') != 5:
            raise ValueError('Recheck 00580310..005805A0 ownership')
        return block(text, start, end, '''#include "../../include/BGSPlaceableWater.h"

// @fnv 0x00580310
void BGSPlaceableWater::SetRefractsActors(bool value)
{
    BGSPlaceableWater_SetFlag(0x400, value);
}

// @fnv 0x00580540
void BGSPlaceableWater::SetValue(bool value)
{
    BGSPlaceableWater_SetFlag(2, value);
}

// @fnv 0x00580560
void BGSPlaceableWater::SetFlag80(bool value)
{
    BGSPlaceableWater_SetFlag(0x80, value);
}

// @fnv 0x00580580
void BGSPlaceableWater::SetFlag100(bool value)
{
    BGSPlaceableWater_SetFlag(0x100, value);
}

// @fnv 0x005805a0
void BGSPlaceableWater::SetFlag8000000(bool value)
{
    BGSPlaceableWater_SetFlag(0x8000000, value);
}

''')
    if path == FORM:
        text = block(text, '// BGSPlaceableWater.h does not yet declare',
                     '// @fnv 0x005802f0', '')
        text = edit(text, 'void FUN_005802f0_shell::', 'void BGSPlaceableWater::')
        text = edit(text, '((BGSPlaceableWater*)this)->BGSPlaceableWater_SetFlag(0x20,',
                    'BGSPlaceableWater_SetFlag(0x20,')
        text = block(text, '// BGSPlaceableWater.h lacks these three',
                     'void* __cdecl operator new(size_t);', '''static_assert(offsetof(TESWaterForm, pPlaceableAutoWater) == 0x180);
static_assert(offsetof(TESWaterForm, pPlaceableLODWater) == 0x184);
''')
        text = block(text, 'void FUN_00580310_t::SetFlag400(bool)',
                     '// Returns the BGSPlaceableWater stored at offset 0x180', '')
        text = edit(text, 'reinterpret_cast<FUN_00580310_t*>(pPlaceableAutoWater)\n            ->SetFlag400(true);',
                    'pPlaceableAutoWater->SetRefractsActors(true);')
        for owner in ('FUN_005802d0_shell', 'FUN_005802f0_shell', 'FUN_00589f50_shell'):
            cast = 'reinterpret_cast<' + owner + '*>('
            text = edit(text, cast + '\n            pPlaceableAutoWater)\n            ->', 'pPlaceableAutoWater->')
            text = edit(text, cast + 'pPlaceableLODWater)->', 'pPlaceableLODWater->')
        return edit(text, '->SetSound(this);', '->SetOwningWater(this);', 2)
    return text
