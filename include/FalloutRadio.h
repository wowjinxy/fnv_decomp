#pragma once

#include "MagicTarget.h"
#include "BSSoundHandle.h"

class BGSLoadGameBuffer;
class BGSTalkingActivator;
class Conversation;
class TESObjectREFR;

// pdb: class FalloutRadio, size 0x1, 0 members
class FalloutRadio
{
public:
    unsigned char unk00;

    class RadioReceiver
    {
    public:
        TESObjectREFR* form;
        BSSoundHandle sound;
        BSSoundHandle secondarySound;
        unsigned char active;
        unsigned char playing;
        unsigned char unk1e;
        unsigned char changed;

        RadioReceiver();
        ~RadioReceiver();
        void InitLoadGame(BGSLoadGameBuffer*);
    };

    class RadioConversation
    {
    public:
        Conversation* conversation;
        unsigned int unk04;
        unsigned int nextUpdate;
        int state;
        char padding[8];

        bool IsFlag20Set();
        bool FalloutRadio_StationState_IsTransmitting();
        void FalloutRadio_StationState_SetContBroadcast(bool);
        void SetFlag80(bool);
    };

    class RadioStationState
    {
    public:
        BGSTalkingActivator* form;
        RadioConversation station;
        BSSimpleList<RadioReceiver*> receivers;

        void InitLoadGame(BGSLoadGameBuffer*);
        void* FalloutRadio_FORadioStation_ScalarDtor(bool);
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
