"""Separate the placed form's display name from its editor ID on Win32."""
from x86_doors import edit

TILE = 'src/bsmenu/tile.cpp'
EDITOR = 'src/fallout_shared/bgsdehydration.cpp'
REF = 'src/fallout_shared/tesobjectrefr.cpp'
CONDITION = 'src/fallout_shared/tesconditionfunctions.cpp'
PLAYER = 'src/fallout/ai/playercharacter.cpp'


def reference_name(text, path):
    if path == 'include/TESObjectREFR.h':
        return edit(text, '    const char* GetFullName();', '''    const char* GetFormEditorID_0055d480();
    const char* GetFullName();''')
    if path == EDITOR:
        # The 0055D480 logic consults the editor ID virtual (+130) and
        # leveled actor fallback. It is not the direct 0055D520 name.
        return edit(text, 'const char* TESObjectREFR::GetFullName()',
                    'const char* TESObjectREFR::GetFormEditorID_0055d480()')
    if path == REF:
        text = edit(text, '''struct FUN_0055d520_shell : public TESObjectREFR
{
    char* TESObjectREFR_GetFullName();
};''', '''static_assert(offsetof(TESObjectREFR, data) == 0x20);
static_assert(offsetof(PlacedObjectInfo, m_pPlacedObject) == 0);''')
        # 00891170 returns this+20. The caller loads one pointer there
        # before the cross-cast at 00482720. No TESFile in this path.
        return edit(text, '''char* FUN_0055d520_shell::TESObjectREFR_GetFullName()
{
    return (char*)TESFullName::GetFullName(*(TESForm**)((TESFile*)this)->GetName());
}''', '''const char* TESObjectREFR::GetFullName()
{
    return TESFullName::GetFullName(data.m_pPlacedObject);
}''')
    if path == TILE:
        text = edit(text, 'struct FUN_0055d520_shell { char* TESObjectREFR_GetFullName(); };',
                    '#include "../../include/TESObjectREFR.h"')
        text = edit(text, 'FUN_0055d520_shell* selectedObject;', 'TESObjectREFR* selectedObject;')
        text = edit(text, 'selectedObject->TESObjectREFR_GetFullName()', 'selectedObject->GetFullName()')
        anchor = '// @fnv 0x007301f0'
        return edit(text, anchor, 'static_assert(offsetof(BarterCategoryLabelView, selectedObject) == 0x80);\n' + anchor)
    if path == CONDITION:
        text = edit(text, '''struct FUN_0055d520_shell
{
    char* TESObjectREFR_GetFullName();
};
''', '', 2)
        text = edit(text, '''// src: XBOX_PDB 0x0055d520
char* FUN_0055d520_shell::TESObjectREFR_GetFullName()
{
    return 0;
}
''', '')
        for value, count in [('pActor', 1), ('pTarget', 1), ('apRefObject', 2)]:
            text = edit(text, f'reinterpret_cast<FUN_0055d520_shell*>({value})->TESObjectREFR_GetFullName()',
                        f'reinterpret_cast<::TESObjectREFR*>({value})->GetFullName()', count)
    if path == PLAYER:
        text = edit(text, '''struct FUN_0055d520_shell
{
    char* __thiscall TESObjectREFR_GetFullName();
};
''', '')
        text = edit(text, 'idx = ((FUN_0055d520_shell*)this)->TESObjectREFR_GetFullName();',
                    'idx = reinterpret_cast<::TESObjectREFR*>(this)->GetFullName();')
    return text
