#pragma once

#include "BSSimpleList.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class Character;
class DialogueItem;
class PlayerCharacter;
class TESTopic;

// pdb: class Conversation, size 0xc, 2 members
class Conversation
{
public:
    BSSimpleList<DialogueItem*> lDialogueItems; // src: XBOX_RETAIL_PDB +0x0 (old: m_kDialogueItems)
    BSSimpleList<DialogueItem*>* pCurrentItem; // src: XBOX_RETAIL_PDB +0x8 (old: m_pCurrentDialogueNode)

    Conversation();
    Conversation(Character*, PlayerCharacter*, TESTopic*);
    ~Conversation();
    void* FUN_00798450(unsigned int);
    void ClearList();
    bool Conversation_NextItem();
    void Conversation_PrecacheSounds();
    bool Conversation_FirstItem();
    DialogueItem* FUN_0083c820();
    short GetDialogueItemIndex(DialogueItem* apDialogueItem);
    DialogueItem* GetDialogueItemByIndex(unsigned short);
    unsigned short GetSaveSize_0083bb30();
    void SaveConversation();
    void LoadFromSave();
    void InitLoadGameTES_0083c220();
    void SaveGameBGS_0083c270(BGSSaveGameBuffer*);
    void LoadGameBGS_0083c330(BGSLoadGameBuffer*);
    void InitLoadGame_0083c420(BGSLoadGameBuffer*);
    void FUN_0083c8a0(DialogueItem*);
};
