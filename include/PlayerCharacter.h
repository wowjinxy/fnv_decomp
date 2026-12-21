#pragma once

#include "Character.h"
#include "MagicTarget.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "BSSoundHandle.h"

class ActorCombatEntry;
class ActorRef;
class ArgObj;
class BaseB;
class BSAudio;
class BGSNote;
class BGSQuestObjective;
class BGSEntryPointPerkEntry;
class CollisionFilter;
class Form;
class InventoryDropPoint;
class InventoryStackRecord;
class MagicItem;
class MagicShaderHitEffect;
struct Matrix;
class MusicMarkerReference;
class PerkForm;
class PlayerBase;
class PlayerQuestData;
class QuestObjectiveNode;
class Ref;
class RegionSound;
class ScriptContext;
class SpellItem;
class TelekinesisReference;
class TESQuest;
class TESTopic;
class WeatherCell;

enum ACTION_FLAGS;

// Player action uses the shared global enum; process methods use _AnimationAction::Action.
#include "ANIMATION_ACTION.h"

// pdb: class PlayerCharacter, size 0xe4c (here 0xe50), bases: Character, 203 members
class PlayerCharacter : public Character
{
public:
    void Preload1stPersonAnimsFileList();
    void SetDoorActivationReference(TESObjectREFR* door);
    enum ModifierGroup
    {
        TEMPORARY = 0,
        SCRIPTS = 1,
        DAMAGE = 2
    };

    union
    {
        unsigned int layoutPadding1C8[31];
        struct
        {
            unsigned char unk1C8[0x38];
            unsigned int activationState;                 // 0x200
            unsigned int unk204;
            TESPackage* pCurrentPackage;                   // 0x208
            union
            {
                bool bResting;                             // 0x20C
                bool movingThroughDoor;
            };
            unsigned char unk20D[0x37];
        };
    };
    float ActorValueModifierData[77];                      // 0x244
    float m_afScriptModifiers[77];                         // 0x378
    float ActorValueState;                                 // 0x4AC
    float ActorValueData[77];                              // 0x4B0
    union
    {
        unsigned int layoutPadding5E4[26];
        struct
        {
            BSSimpleList<BGSNote*> notes;                  // 0x5E4
            unsigned char unk5EC[0xD];
            bool regionSoundsEnabled;                     // 0x5F9
            unsigned char unk5FA[0xA];
            TESObjectREFR* lastExteriorDoor;                // 0x604
            unsigned char unk608[0x42];
            bool previousThirdPerson;                     // 0x64A
            unsigned char unk64B;
        };
    };
    union
    {
        bool bThirdPerson;                                // 0x64C
        bool thirdPerson;
    };
    unsigned char layoutPadding64D;
    unsigned short layoutPadding64E;
    unsigned int layoutPadding650[12];
    unsigned char m_ucValueAt680;                          // 0x680
    unsigned char layoutPadding681;
    unsigned short layoutPadding682;
    union
    {
        unsigned int layoutPadding684[13];
        struct
        {
            unsigned int unk684;
            TESObjectREFR* doorActivationReference;        // 0x688
            unsigned int unk68C;
            Animation* p1stPersonAnimation;                // 0x690
            NiPointer<NiNode> firstPersonNode;             // 0x694
            unsigned char unk698[0x20];
        };
    };
    TESQuest* m_pCurrentQuest;                             // 0x6B8
    BSSimpleList<BGSQuestObjective*> m_kObjectiveList;      // 0x6BC
    union
    {
        unsigned int layoutPadding6C4[61];
        struct
        {
            unsigned char unk6C4[0xB0];
            BSSimpleList<RegionSound*> regionSounds;       // 0x774
            unsigned char unk77C[0x1C];
            bool underAIControl;                          // 0x798
            unsigned char unk799[0x1F];
        };
    };
    unsigned char m_ucByteAtOffset7B8;                     // 0x7B8
    unsigned char layoutPadding7B9;
    unsigned short layoutPadding7BA;
    bool m_bHasPerks;                                      // 0x7BC
    unsigned char layoutPadding7BD;
    unsigned short layoutPadding7BE;
    union
    {
        unsigned int layoutPadding7C0[47];
        struct
        {
            unsigned char unk7C0[0x1C];
            unsigned int regionSoundTimer;                // 0x7DC
            unsigned char unk7E0[0x9C];
        };
    };
    BSSimpleList<PerkForm*> Perks;                         // 0x87C
    BSSimpleList<BGSEntryPointPerkEntry*> m_kEntryPointPerks[74]; // 0x884
    BSSimpleList<PerkForm*> m_kCompanionPerks;               // 0xAD4
    union
    {
        unsigned int layoutPaddingADC[221];
        struct
        {
            unsigned char unkADC[0x288];
            ActorCombatGroup* m_pCombatData;               // 0xD64
            unsigned char unkD68[0xB0];
            float fVATSTimer;                             // 0xE18
            unsigned char unkE1C[0x34];
        };
    };

    virtual void Unk_139();
    virtual BSSimpleList<PerkForm*>* GetPerks(bool teammate);

    virtual ~PlayerCharacter();
    virtual int GetActorValue(ActorValue::Index aiWhich);
    // PC player vtable +0x428 (00acbb70), unlike the ordinary actor's package lookup.
    CombatController* GetCombatController() override { return nullptr; }
    virtual ActorCombatGroup* GetCombatGroup();
    virtual unsigned char GetPerkRank(BGSPerk* perk, bool teammate);

    float GetActorValueModifierAmount(ModifierGroup modifier, ActorValue::Index actorValue);
    bool IsSleepingOrResting();
    bool IsSleepingOrResting() const;
    bool HasCombatState();
    bool GetUnderAIControl();
    void SetUnderAIControl(bool enabled);
    void UpdateCameraMode();
    void Show1stPerson(bool abFirstPerson);
    bool IsPlayerFollower(Actor* actor);
    int GetCharacterLevel();
    Animation* GetAnimation(bool firstPerson);
    Animation* GetAnimation(bool firstPerson) const;
    static bool __cdecl UpdatePlayerStatus();
    BipedAnim* GetBipedAnim(bool abFirstPerson);
    BipedAnim* GetBipedAnimation(bool abFirstPerson);
    NiNode* GetNode(bool firstPerson);
    int GetPlayerLevel();
    void UpdateRadiationEffects();
    MagicShaderHitEffect* GetField6A4();
    int GetField230();
    MusicMarkerReference* GetMusicMarkerReference();
    void ExportProgressData(int aeEvent);
    void UpdatePlayerState();
    float GetScale();
    bool Actor_GetKnockedDownMovementDelta(NiPoint3& aMovementDelta);
    bhkCharacterController* GetPhysicsCharacterController();
    ANIMATION_ACTION GetAnimAction();
    bool IsAlert();
    unsigned short GetAnimGroup(ANIM_GROUP_ENUM aeGroup, InventoryStackRecord* apWeaponItem,
                               bool abCheckHandToHand, Animation* apAnim);
    void SetActionGroupFlags(unsigned short group, ACTION_FLAGS flags);
    void ResetActorValueModifiers();
    TESObjectCELL* GetTarget();
    BSSimpleList<RegionSound*>* GetRegionSounds();
    void ResetRegionSoundTimer();
    bool IsRegionSoundsEnabled();
    void Refresh();
    void UpdateAnimationMovement(Animation* apAnim, float delta);
    NiPoint3* GetFieldAtOffsetDD4();
    NiPoint3 GetPosition();
    float GetLooking();
    CollisionFilter GetVectorElement();
    TESObjectCELL* GetParentCell();
    void PlayerCharacter_Sneak(); // 0x0093dd20
    int PlayerCharacter_GetNumberOfFollowers(); // 0x00962620
    int GetSitSleepState();
    void SetAnimGroup(unsigned short group, int flags);
    BaseProcess* GetLogDate();
    BaseProcess* GetCurrentAIProcess();
    BaseProcess* GetCurrentAIProcess() const;
    void UpdatePlayerControls();
    void FocusOnActor(MobileObject* apActor, float afZoomPercent, bool abOnlyZoom);
    void SetAimingWeapon(bool abIronSights, bool abPostAnim, bool abCheckAnimBlendOut);
    void UpdatePlayerInventory();
    void UpdateCamera(bool first, const bool second);
    float GetLookingZAngle(int flags);
    BSSoundHandle PlayHUDSound(const char* sound, int arg2, int arg3, int arg4);
    int FindAudioEntry();
    unsigned short GetLevel();
    bool IsFastTravelAllowed();
    void SetDateTimeText(BSStringT<char>& text);
    float GetAngleZ(int flags);
    MagicCaster* GetFloatAsUInt();
    void GetCameraPosAndDir(NiPoint3* aOrigin, NiPoint3* aDirection, bool abIncludeCameraOffset);
    void SetField644(float value);
    bool V8B(int flags);
    void ModifyKarmaForTheft(int aiAmount);
    void ModifyKarmaForStolenItem(TESForm* object, int count);
    bool HasNote(BGSNote* apNote);
    bool IsPlayerBipedAnimation(BipedAnim* animation);
    void ApplyHitShaderToReference(TESObjectREFR* apRef);
    BSSimpleList<ActorCombatEntry*>* GetListofPerceivedActors();
    bool HasAction(void* action);
    BSSimpleList<TESTopic*>* GetSelfOffset6A8();
    int GetTerminalAccessResult(TESObjectREFR* apTerminalRef);
    TESActorBase* GetActorBase();
    void ProcessAllActions();
    void* GetPlayerNode();
    bool CompleteQuestObjective(PlayerQuestData* apNewItem);
    bool AddEatDrinkItem(MagicItem* item);
    void OnSpellRemoved(SpellItem* apSpellIn);
    void AddTopics(BSSimpleList<TESTopic*>* topics);
    bool IsSneaking();
    bool MovingCheck();
    Matrix TESObjectREFR_MultipleMatrixByRace(const Matrix&);
    bool PlayerCharacter_Is3rdPerson();
    bool FUN_0050d4a0();
    void FUN_005c1a00(bool, int);
    void PlayerCharacter_SetFirstPerson(bool);
    void PlayerCharacter_ClearSitHeadingDelta();
    bool PlayerCharacter_IsPlayerCharacterInCombat(bool*);
    int PlayerCharacter_GetInventory3D();
    void SetInventoryWeaponEffect(MagicShaderHitEffect*);
    void PlayerCharacter_Force3rdPerson(bool);
    void PlayerCharacter_Force3rdPerson(unsigned char);
    void PlayerCharacter_SetAIControlledPackage(bool);   // 0x005cc7a0: stores the flag at +0x79b
    int GetBiped(bool abFirstPerson);
    void* PlayerCharacter_Get3D_00950bb0(int i);
    void ApplyAutoAimActor(int apProjectile, void* apReleaseObj, float* apHeading, float* apLooking, int apOrigin,
                   float afStartHeading, float afStartLooking);
    int PlayerCharacter_GetAutoAimActor();
    bool Actor_LineOfSight(int abRunFormula, Actor* pTarget, int abUseEyeLevel, int aeInView, int abfull360);
    TESQuest* PlayerCharacter_GetActiveQuest();
    void SetActiveQuest(int apActiveQuest);
    void SetActiveQuest(TESQuest* apActiveQuest);
    ScriptContext* BSFile_GetDevice(bool first, bool second);
    void PlayerCharacter_DestroyMouseSpring();
    void PlayerCharacter_CreateMouseSpring(TelekinesisReference*, int, float);
    TESObjectREFR* QPlayerMapMarker();
    int __fastcall GameSettingCollection_File();
    PlayerBase* GetCharacterProgressionInfo();
    void PlayerCharacter_UpdatePlayer3d();
    unsigned int QCameraRigidBody();
    int GetKillCamMode();
    void EndSlowMotion(int mode, bool force);
    bool GetAllowEGMCacheClear();
    WeatherCell* PlayerCharacter_GetCurrentRegion();
    void SetLastAntiCheatTime();

    bool IsFlagSet() const;
    void PlayerCharacter_SetTimeSinceLastAmmoRegenTick(float value);
    float TESNPC_GetHeight();
    unsigned int GetField688();
    char GetByteAtOffset681();
    unsigned char __thiscall GetByteAt66E();
    void __thiscall SetFieldE28(float value);
    float GetFieldE28();
    bool TESMain_IsInMenuMode();
    bool HasFlag400();
    bool HasFlag20000();
    void __thiscall CameraCaster_Remove();
    void __thiscall CameraCaster_Add(int value);
    unsigned int __thiscall GetField6EC();
    void PlayerCharacter_ForcePhysicsGrabDrop();
    NiPoint3& PlayerCharacter_GetLastBorderRegionPos(NiPoint3& destination);
    QuestObjectiveNode* GetOffset6BC();
    void PlayerCharacter_AddQuestObjective(BGSQuestObjective* objective);
    bool PlayerCharacter_AddTopic(BSAudio* topic, unsigned int sort, unsigned int flags);
    bool PlayerCharacter_AddTopic(int value, unsigned char sort, int flags);
    void PlayerCharacter_SetSelectedSpell(BaseB* node);
    void SetSelectedScroll(ArgObj* apScroll);
    void __thiscall ClearHelper();
    void RestorePlayerLocation(bool travel);
    bool IsPlayerTargeted(Ref* actor, bool mode);
    unsigned char PlayerCharacter_IsPipboyActive();
    unsigned char Actor_GetIronSights();
    void SetActiveState(int first, int second, int third);
    float PlayerCharacter_SetFOV(float value);
    void UpdateScopeZoom(float elapsed);
    void PlayerCharacter_UpdateMouseSpring(float afTimeDelta);
    void PlayerCharacter_CreateMouseSpring(ActorRef* actor, int mode, float distance);
    void PlayerCharacter_HandlePhysicsGrab(float delta);
    void ApplyFormPayload(Form* form, int unused);
    void RemoveEnchantment(TESBoundObject* form, int unused);
    bool __thiscall PlayerCharacter_GetDropPoint(TESBoundObject* apObject, InventoryDropPoint* aPoint, int abAllowBackupPoint, int abAdvanceExtraRotate);
    bool PlayerCharacter_CanEquipOrUseObject(InventoryStackRecord* apItem);
    void TESForm_SaveGameDataOLD(unsigned int, int);
    void TESForm_LoadGameDataOLD(unsigned int, int);
    bool PlayerCharacter_IsImportantConversationRunning();                        // 0x00969860
    bool FUN_008defe0();                        // 0x008defe0
};
