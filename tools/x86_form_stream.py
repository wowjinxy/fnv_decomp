"""Win32 legacy form transfers. Raw bytes and remapped form IDs are distinct."""
from x86_doors import AI, SHARED, block, edit


def port_form_stream(text, path):
    if path == 'include/TESForm.h':
        return edit(text, '    unsigned char cFormType;', '''    void SaveGameDataOLD(void* data, unsigned int size);
    void LoadGameDataOLD(void* data, unsigned int size);
    unsigned char cFormType;''')
    if path == SHARED + 'tessaveloadgame.cpp':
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
        text = edit(text, '    void ReadData(void* dst, unsigned int size);          // 0x484d00\n', '')
        text = edit(text, '    void ReadData(void* apData, unsigned int aiSize);  // 0x8579e0\n', '')
        text = edit(text, '((SaveLoadGame*)DAT_011de45c)->ReadData(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(', 6)
        return edit(text, '    ReadData(', '    reinterpret_cast<::TESForm*>(this)->LoadGameDataOLD(', 73)
    if path == AI + 'playercharacter_rtti2_variant.cpp':
        text = edit(text, '    void TESForm_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, '    void TESSaveLoadGame_SaveGameDataOLD(void*, int);\n', '')
        text = edit(text, 'reinterpret_cast<SaveStream*>(g_TESSaveLoadGame)->TESSaveLoadGame_SaveGameDataOLD(',
                    '::g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(', 6)
        return edit(text, '    TESForm_SaveGameDataOLD(', '    reinterpret_cast<::TESForm*>(this)->SaveGameDataOLD(', 70)
    return text
