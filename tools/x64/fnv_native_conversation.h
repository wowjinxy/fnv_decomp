#pragma once

#include "BSSimpleList.h"
#include <cstddef>

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class Character;
class DialogueItem;
class PlayerCharacter;
class TESTopic;

// The current item is a borrowed node in the embedded dialogue list.
class Conversation
{
public:
    BSSimpleList<DialogueItem*> lDialogueItems;
    BSSimpleList<DialogueItem*>* pCurrentItem;

    Conversation(Character*, PlayerCharacter*, TESTopic*);
    ~Conversation();
    void ClearList();
    short GetDialogueItemIndex(DialogueItem*);
    DialogueItem* GetDialogueItemByIndex(unsigned short);
    unsigned short GetSaveSize_0083bb30();
    void SaveConversation();
    void LoadFromSave();
    void InitLoadGameTES_0083c220();
    void SaveGameBGS_0083c270(BGSSaveFormBuffer*);
    void LoadGameBGS_0083c330(BGSLoadFormBuffer*);
    void InitLoadGame_0083c420(BGSLoadFormBuffer*);
    void FUN_0083c8a0(DialogueItem*);
    bool Conversation_NextItem();
    void Conversation_PrecacheSounds();
    bool Conversation_FirstItem();
    DialogueItem* FUN_0083c820();
    bool FirstItem();
    DialogueItem* GetCurrentItem();
    void* Destroy(bool);
    void* FUN_00798450(unsigned int);
};

static_assert(sizeof(Conversation) == 3 * sizeof(void*));
static_assert(offsetof(Conversation, pCurrentItem) == 2 * sizeof(void*));
