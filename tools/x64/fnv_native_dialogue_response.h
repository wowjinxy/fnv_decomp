#pragma once

#include "BSStringT.h"
#include <cstddef>

class BGSLoadGameBuffer;
class TESIdleForm;
class TESObjectREFR;
class TESQuest;
class TESResponse;
class TESSound;
class TESTopic;
class TESTopicInfo;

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
    DialogueResponse(TESQuest*, TESTopic*, TESTopicInfo*, TESObjectREFR*, TESResponse*);
    ~DialogueResponse();
    unsigned short GetSaveSize();
    void SaveToGame();
    void DialogueResponse_LoadGame();
    void DialogueResponse_LoadGame(BGSLoadGameBuffer*);
};

#if defined(_M_IX86)
static_assert(sizeof(DialogueResponse) == 0x2c);
static_assert(offsetof(DialogueResponse, cText) == 0 && offsetof(DialogueResponse, cVoice) == 0x10);
static_assert(offsetof(DialogueResponse, pSpeakerIdle) == 0x18 && offsetof(DialogueResponse, pListenIdle) == 0x1c);
static_assert(offsetof(DialogueResponse, pVoiceSound) == 0x20);
static_assert(offsetof(DialogueResponse, bUseEmotion) == 0x24 && offsetof(DialogueResponse, nResponseID) == 0x28);
#endif
