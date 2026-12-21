#pragma once

#include "MagicTarget.h"
#include "BSSoundHandle.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSTalkingActivator;
class Conversation;
class TESObjectREFR;

extern bool DAT_011dd434;
extern unsigned char DAT_011dd435;
extern unsigned char DAT_011dd436;
extern unsigned char DAT_011dd437;
unsigned char __cdecl FalloutRadio_GetIsDialogueOnlyRadio();

// pdb: class FalloutRadio, size 0x1, 0 members
class FalloutRadio
{
public:
    unsigned char unk00;

    class RadioReceiver
    {
    public:
        // LoadGame stages the numeric ID here until InitLoadGame resolves it.
        union
        {
            TESObjectREFR* form;
            unsigned int savedFormID;
        };
        BSSoundHandle sound;
        BSSoundHandle secondarySound;
        unsigned char active;
        unsigned char playing;
        unsigned char unk1e;
        unsigned char changed;

        RadioReceiver();
        ~RadioReceiver();
        void SaveGame(BGSSaveGameBuffer*);
        void LoadGame(BGSLoadGameBuffer*);
        void InitLoadGame(BGSLoadGameBuffer*);
    };

    class RadioConversation
    {
    public:
        Conversation* conversation;
        Conversation* nextConversation;
        unsigned int nextUpdate;
        int state;
        unsigned char signal, targetSignal;
        unsigned char padding[2];
        unsigned int flags;
        BSSimpleList<RadioReceiver*> receivers;

        RadioConversation();
        ~RadioConversation();
        void SaveGame(BGSSaveGameBuffer*);
        void LoadGame(BGSLoadGameBuffer*);
        void InitLoadGame(BGSLoadGameBuffer*);
        void FinishLoadGame(BGSLoadGameBuffer*);

        bool IsFlag20Set();
        bool FalloutRadio_StationState_IsTransmitting();
        void FalloutRadio_StationState_SetContBroadcast(bool);
        void SetFlag80(bool);
    };

    class RadioStationState
    {
    public:
        union
        {
            TESObjectREFR* form;
            unsigned int savedFormID;
        };
        RadioConversation station;

        RadioStationState();
        ~RadioStationState();
        void SaveGame(BGSSaveGameBuffer*);
        void LoadGame(BGSLoadGameBuffer*);
        void InitLoadGame(BGSLoadGameBuffer*);
        void FinishLoadGame(BGSLoadGameBuffer*);
    };

    static bool __cdecl SetRadioEnabled(bool);
    static bool SetRadioReferenceEnabled(TESObjectREFR*, bool);
    static RadioReceiver* GetActiveReceiver(TESObjectREFR* apRequestedReceiver);
    static void RefreshRadioReceivers(bool);
    static bool __cdecl Update(bool);
    static void UpdateRadioConversations(bool);
    static void InitLoadGame(BGSLoadGameBuffer*);
    static void ApplyLoadBuffer(BGSLoadGameBuffer*);
    static RadioConversation* GetRadioConversation(BGSTalkingActivator*);
    static void __cdecl RadioSynchUnPaused();

    void Revert(BGSLoadGameBuffer*);
    void LoadGame(BGSLoadGameBuffer*);

    static unsigned int ms_uiRadioSyncFlags;
};
