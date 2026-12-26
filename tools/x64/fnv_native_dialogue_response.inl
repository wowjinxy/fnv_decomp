#include "fnv_native_dialogue_response.h"

extern TESSaveLoadGame* g_TESSaveLoadGame;

// 0083D1E0 leaves bUseEmotion untouched. The other constructor and
// the form-buffer reader write that field; the old stream does not.
DialogueResponse::DialogueResponse()
{
    pSpeakerIdle = nullptr;
    pListenIdle = nullptr;
    eEmotion = 0;
    uiEmotion = 0;
    pVoiceSound = nullptr;
    nResponseID = 0;
}

// 0083C750 destroys cVoice before cText.
DialogueResponse::~DialogueResponse() = default;

// The callers of 0083D890 narrow each length separately to one byte.
static unsigned char ResponseLength(const BSStringT<char>& text)
{
    return static_cast<unsigned char>(text.Length());
}

unsigned short DialogueResponse::GetSaveSize()
{
    return 10 + ResponseLength(cText) + ResponseLength(cVoice);
}

// 0083D490 and 0083D550: legacy stream, not the form-buffer format.
void DialogueResponse::SaveToGame()
{
    auto write = [](BSStringT<char>& text) {
        unsigned char length = ResponseLength(text);
        g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(&length, 1);
        if (length)
            g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(text.pString, length);
    };
    write(cText);
    write(cVoice);
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(&eEmotion, 4);
    g_TESSaveLoadGame->TESSaveLoadGame_SaveGameDataOLD(&uiEmotion, 4);
}

void DialogueResponse::DialogueResponse_LoadGame()
{
    auto read = [](BSStringT<char>& text) {
        unsigned char length;
        g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&length, 1);
        if (length)
        {
            char buffer[260] = {};
            g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(buffer, length);
            text.Set(buffer, 0);
        }
        else
            text.Set("", 0);
    };
    read(cText);
    read(cVoice);
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&eEmotion, 4);
    g_TESSaveLoadGame->TESSaveLoadGame_LoadGameDataOLD(&uiEmotion, 4);
}
