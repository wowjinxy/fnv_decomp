// Legacy player class record. These calls have no form-buffer argument.
#include "TESSaveLoadGame.h"
#include <cstring>

extern TESSaveLoadGame* g_TESSaveLoadGame;

namespace {
unsigned classTextLength(const BSStringT<char>& text)
{
    return text.pString ? static_cast<unsigned>(std::strlen(text.pString)) : 0;
}

void saveClassText(const BSStringT<char>& text)
{
    // Only the write narrows the length, not the size calculation.
    unsigned char length = static_cast<unsigned char>(classTextLength(text));
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(&length, 1u);
    if (length)
        g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(text.pString, static_cast<unsigned>(length));
}

void loadClassText(BSStringT<char>& text)
{
    unsigned char length;
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&length, 1u);
    if (length) // No saved text: keep the existing component.
    {
        char buffer[260] = {};
        g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(buffer, length);
        text.Set(buffer, 0);
    }
}
}

// @fnv 0x005f6ed0
unsigned short TESClass::LegacyClassSize() const
{
    return static_cast<unsigned short>(sizeof(data) + 2 + classTextLength(m_kName)
                                       + classTextLength(FullNameComponent));
}

// @fnv 0x005f6f70
void TESClass::SaveLegacyClass()
{
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(&data, sizeof(data));
    saveClassText(m_kName);
    saveClassText(FullNameComponent);
}

// @fnv 0x005f7050
void TESClass::LoadLegacyClass()
{
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&data, sizeof(data));
    loadClassText(m_kName);
    loadClassText(FullNameComponent);
}
