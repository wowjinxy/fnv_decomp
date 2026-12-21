#pragma once

#include "BSStringT.h"
#include "NiLayoutCheck.h"
#include <stddef.h>

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESIdleForm;
class TESSound;

// The runtime response is distinct from the TESResponse record in the topic.
class DialogueResponse
{
public:
    BSStringT<char> cText;
    unsigned int eEmotion;
    unsigned int uiEmotion;
    BSStringT<char> cVoice;
    TESIdleForm* pSpeakerIdle;
    TESIdleForm* pListenIdle;
    TESSound* pVoiceSound;
    unsigned char bUseEmotion;
    unsigned int nResponseID;

    DialogueResponse();
    ~DialogueResponse();
    void SaveGame(BGSSaveGameBuffer*);
    void LoadGame(BGSLoadGameBuffer*);
    void DialogueResponse_LoadGame(); // Legacy stream, 0083D550.
};

FNV_NI_LAYOUT_CHECK(DialogueResponseSize, sizeof(DialogueResponse), 0x2c, 0x48);
FNV_NI_LAYOUT_CHECK(DialogueResponseEmotion, offsetof(DialogueResponse, eEmotion), 0x08, 0x10);
FNV_NI_LAYOUT_CHECK(DialogueResponseValue, offsetof(DialogueResponse, uiEmotion), 0x0c, 0x14);
FNV_NI_LAYOUT_CHECK(DialogueResponseVoice, offsetof(DialogueResponse, cVoice), 0x10, 0x18);
FNV_NI_LAYOUT_CHECK(DialogueResponseSpeakerIdle, offsetof(DialogueResponse, pSpeakerIdle), 0x18, 0x28);
FNV_NI_LAYOUT_CHECK(DialogueResponseListenIdle, offsetof(DialogueResponse, pListenIdle), 0x1c, 0x30);
FNV_NI_LAYOUT_CHECK(DialogueResponseSound, offsetof(DialogueResponse, pVoiceSound), 0x20, 0x38);
FNV_NI_LAYOUT_CHECK(DialogueResponseUseEmotion, offsetof(DialogueResponse, bUseEmotion), 0x24, 0x40);
FNV_NI_LAYOUT_CHECK(DialogueResponseID, offsetof(DialogueResponse, nResponseID), 0x28, 0x44);
