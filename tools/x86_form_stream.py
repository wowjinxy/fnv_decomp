"""Win32 legacy form transfers. Raw bytes and remapped form IDs are distinct."""
import re

from x86_doors import AI, SHARED, block, edit


# 009F9570/660, 00814870, 0081E8C0/980, 005FB1E0, 00608E00/E80,
# 00609D60/F60. These local views all pass the original receiver.
ID_CALLERS = {
    AI + 'trespasspackage.cpp': (2, 2),
    'src/fallout/magic/magicboltprojectile.cpp': (0, 2),
    'src/fallout/magic/magicprojectile.cpp': (2, 2),
    SHARED + 'tescreature.cpp': (1, 0),
    SHARED + 'tesnpc.cpp': (4, 1),
    SHARED + 'tesnpc_ctx_variant.cpp': (0, 3),
}


def form_id_callers(text, path):
    for (host, old, new), expected in zip((
            ('FUN_00484d20_Class', 'ForwardToSaveLoadGame', 'SaveNumericID'),
            ('FUN_00484d40_Host', 'TESForm_LoadNumericID', 'LoadNumericID')), ID_CALLERS[path]):
        if not expected:
            continue
        receiver = rf'(?:\(\({host}\*\)this\)|reinterpret_cast<{host}\*>\(this\))'
        text, hits = re.subn(receiver + '->' + old + r'\(', 'reinterpret_cast<::TESForm*>(this)->' + new + '(', text)
        if hits != expected:
            raise ValueError(f'{path}: expected {expected} {old} calls, got {hits}')
        text, decls = re.subn(r'(?:class|struct) ' + host + r'\n\{[^{}]*\n\};\n', '', text)
        if decls != 1 or host in text:
            raise ValueError(f'{path}: unexpected {host} declaration')
    return re.sub(r'->SaveNumericID\(reinterpret_cast<int>\((&\w+)\), 4\)', r'->SaveNumericID(\1, 4)', text)


def numeric_ids(text):
    # World-space records carry a 16-bit index into the other array.
    text = block(text, 'struct Collection_00861c60\n', 'extern "C" char DAT_01081cf0[];', '')
    text = edit(text, '    unsigned int GetArrayValueChecked(unsigned short);\n', '')
    text = edit(text, 'GetArrayValueChecked(cell.world)',
                'reinterpret_cast<::TESSaveLoadGame*>(this)->GetWorldSpaceIDFromArray(cell.world)', 2)
    text = edit(text, '    unsigned short ProcessEntries_00861c60(unsigned int);\n', '')
    text = edit(text, 'ProcessEntries_00861c60(',
                'reinterpret_cast<::TESSaveLoadGame*>(this)->AddWorldSpaceIDToArray(', 2)
    # Replace the disconnected storage views in the Win32 port only.
    for begin, end in (
            ('struct S00863d90\n', 'extern "C" __declspec(dllimport) void __stdcall Sleep'),
            ('extern int DAT_01081ef0;', 'namespace fnv_008637a0 {'),
            ('struct FUN_00857aa0 : FUN_00857bd0', 'namespace fnv_00858570 {'),
            ('struct FUN_00861c00\n', 'void __cdecl memset(void*, int, size_t);'),
            ('class C857A10Buffer\n', 'namespace ChangeValidation {'),
            ('struct NumericArray\n', 'struct FUN_004fd380_shell')):
        text = block(text, begin, end, '')
    text = edit(text, '    unsigned int FindOrAddValue(unsigned int);\n', '')
    text = edit(text, 'FindOrAddValue(', 'reinterpret_cast<::TESSaveLoadGame*>(this)->AddNumericIDToArray(', 11)
    return text


def manager_tables(text):
    # 00856380 and 00856870: only these two fields are large scalar arrays.
    text = block(text, 'struct Array\n', 'struct Scope\n',
                 'using Array = ::NiTLargePrimitiveArray<unsigned>;\n')
    text = edit(text, 'extern FUN_00856380* DAT_011de45c;\n', '')
    text = edit(text, '    DAT_011de45c = this;',
                '    ::g_TESSaveLoadGame = reinterpret_cast<::TESSaveLoadGame*>(this);')
    text = edit(text, '->FUN_00864240(0, 0);', '->SetAtGrow(0, 0);', 2)
    text = edit(text, '    void ClearItems();\n', '')
    for offset in ('78', '7c'):
        text = edit(text, f'OwnedObject856870* field{offset};',
                    f'::NiTLargePrimitiveArray<unsigned>* field{offset};')
        text = edit(text, f'field{offset}->ClearItems();', f'field{offset}->ClearSaveIDs();')
    return text + '''
static_assert(offsetof(SaveManager::FUN_00856380, a78) == 0x78);
static_assert(offsetof(SaveManager::FUN_00856380, a7c) == 0x7c);
static_assert(offsetof(SaveManager::FUN_00856380, b81) == 0x81);
static_assert(offsetof(fnv_00856870::FUN_00856870, field78) == 0x78);
static_assert(offsetof(fnv_00856870::FUN_00856870, field7c) == 0x7c);
'''


def port_form_stream(text, path):
    if path == 'include/NiTLargePrimitiveArray.h':
        return edit(text, '    virtual ~NiTLargePrimitiveArray();',
                    '    virtual ~NiTLargePrimitiveArray();\n    void ClearSaveIDs();')
    if path in ID_CALLERS:
        return form_id_callers(text, path)
    if path == 'src/fallout/misc/saveload/bgssavegamebuffer.cpp':
        return edit(text, '#include "fnv_native_legacy_stream.inl"', '''#include "fnv_native_legacy_stream.inl"
#include "../../../../include/TESDataHandler.h"
#include "fnv_numeric_stream.inl"''')
    if path == 'src/gamebryo2.2/corelibs/nimain/nitlargearray.inl':
        return block(text, '// @fnv 0x00864240', '// @fnv 0x0061bd20', '#include "fnv_numeric_array.inl"\n\n')
    if path == 'include/TESSaveLoadGame.h':
        return edit(text, '    unsigned int GetNumericIDFromArray(unsigned int);',
                    '''    unsigned int GetNumericIDFromArray(unsigned int);
    unsigned int AddNumericIDToArray(unsigned int);
    bool LoadNumericID(void*, unsigned int);''')
    if path == SHARED + 'tesform.cpp':
        return block(text, 'struct FUN_00484d40_Host\n', 'struct FakeForm\n', '''// @fnv 0x00484d40
bool TESForm::LoadNumericID(void* data, unsigned int size)
{
    return g_TESSaveLoadGame->LoadNumericID(data, size);
}

''')
    if path == 'src/staging/blk_00480000_od.cpp':
        text = '#include "../../include/TESForm.h"\n' + text
        return block(text, 'struct FUN_00484d20_Class\n', 'extern int DAT_00ffffff;', '''// @fnv 0x00484d20
void TESForm::SaveNumericID(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_SaveNumericID(data, size);
}

''')
    if path == 'include/TESForm.h':
        return edit(text, '    unsigned char cFormType;', '''    void SaveGameDataOLD(void* data, unsigned int size);
    void LoadGameDataOLD(void* data, unsigned int size);
    void SaveNumericID(void* data, unsigned int size);
    bool LoadNumericID(void* data, unsigned int size);
    unsigned char cFormType;''')
    if path == SHARED + 'tessaveloadgame.cpp':
        text = manager_tables(numeric_ids(text))
        text = edit(text, 'struct FUN_00857bd0\n',
                    'void* __cdecl __memcpy(void*, const void*, unsigned int);\nstruct FUN_00857bd0\n')
        # Both wrappers leave the form alone and use the global cursor.
        return block(text, 'namespace fnv_00484ce0 {', 'struct FUN_008586a0_class', '''extern TESSaveLoadGame* g_TESSaveLoadGame;

// @fnv 0x00484ce0
void TESForm::SaveGameDataOLD(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(data, size);
}

// @fnv 0x00484d00
void TESForm::LoadGameDataOLD(void* data, unsigned int size)
{
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(data, size);
}

''')
    if path == AI + 'playercharacter.cpp':
        text = edit(text, '    void ReadRef(void* dst, unsigned int size);           // 0x484d40\n', '')
        text = edit(text, '    ReadRef(', '    reinterpret_cast<::TESForm*>(this)->LoadNumericID(', 25)
        text = edit(text, '    void ReadData(void* dst, unsigned int size);          // 0x484d00\n', '')
        text = edit(text, '    void ReadData(void* apData, unsigned int aiSize);  // 0x8579e0\n', '')
        text = edit(text, '((SaveLoadGame*)DAT_011de45c)->ReadData(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(', 6)
        return edit(text, '    ReadData(', '    reinterpret_cast<::TESForm*>(this)->LoadGameDataOLD(', 73)
    if path == AI + 'playercharacter_rtti2_variant.cpp':
        text = edit(text, '    void ForwardToSaveLoadGame(void*, int);\n', '')
        text = edit(text, '    ForwardToSaveLoadGame(', '    reinterpret_cast<::TESForm*>(this)->SaveNumericID(', 25)
        text = edit(text, '    void TESForm_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, '    void TESSaveLoadGame_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, 'reinterpret_cast<SaveStream*>(g_TESSaveLoadGame)->TESSaveLoadGame_SaveGameDataOLD(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(', 6)
        return edit(text, '    TESForm_SaveGameDataOLD(', '    reinterpret_cast<::TESForm*>(this)->SaveGameDataOLD(', 70)
    return text
