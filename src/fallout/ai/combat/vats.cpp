#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiRefObject_inline.h"
#include "../../../../include/SettingT.h"
// fallout/ai/combat/vats.cpp: VATS, PlayerCharacter, SoundListView, ListHolder and more (26 functions)

#include "../../../../include/BGSCameraShot.h"
#include "../../../../include/BaseProcess.h"
#include "../../../../include/NiMatrix3.h"
#include "../../../../include/GO.h"
#include "../../../../include/InventoryStackRecord.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/VATS.h"
#include "../../../../include/ShadowSceneLight.h"
#include "../../../../include/ImageSpaceModifierInstance.h"
#include "../../../../include/CameraPathState.h"
#include "../../../../include/OSGlobals.h"
#include "../../../../include/GameTimerRecord.h"
#include "../../../../include/NiPoint2.h"

void __cdecl ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance*);
namespace fnv_0052a440
{
    ImageSpaceModifierInstance* __cdecl ImageSpaceModifierInstanceRB_Trigger(
        float, float, float, float, float, const NiPoint2&, float);
}
extern SettingT_GameSettingCollection_ DAT_011ce424, DAT_011ce564, DAT_011ce6d8, DAT_011cf1f8;
class ShadowLightData* GetVATSEffect();
class ShadowLightData
{
  public:
    void FOVATSEffectManager_DisableScan();
};
class InputManager
{
  public:
    void Controls_ClearUserAction();
};
extern OSGlobals* g_osGlobals;
extern int DAT_011f21c8;
extern bool DAT_011f21d2, DAT_011f21e4;
extern float DAT_011f21d4, DAT_011f21d8;
extern const float DAT_01016248;
void BSShaderManager_SetFullScreenMotionBlurVATS(unsigned char);
#include "../../../../include/PlayerCharacter.h"
#include "../../../../include/SettingT_GameSettingCollection_.h"
#include "../../../../include/hkpCharacterContext.h"
#include "../../../../include/Actor.h"
#include "../../../../include/HUDMainMenu.h"
#include "../../../../include/NiAVObject.h"
#include "../../../../include/NiAdditionalGeometryData.h"
#include "../../../../include/ShadowSceneNode.h"
#include "../../../../include/TESIdleForm.h"
#include "../../../../include/TESObjectREFR.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/NiBound.h"
#include "../../../../include/NiPointLight.h"
#include "../../../../include/VATSCommand.h"
class GameSettingCollection;
class VATSCommand;
class Projectile;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class ShadowSceneLight;

// pdb: class Animation, size 0x13c (here 0x1), 33 members
class Animation
{
  public:
    void Animation_SetGlobalTimeMultiplier(float);
};

class TimeGlobal
{
  public:
    void BSTimer_RestoreGlobalTimeMultiplierCache();
};

typedef char VATSPlayerTimerOffsetCheck[offsetof(PlayerCharacter, fVATSTimer) == 0xE18 ? 1 : -1];
typedef char VATSPlayerSizeCheck[sizeof(PlayerCharacter) == 0xE50 ? 1 : -1];

class CameraPathManager
{
  public:
    void SetCameraPathEnabled(bool enabled, unsigned int aeDPC);
};

// BGSCameraShot.h does not yet declare these VATS camera helpers.
struct CameraShotExtra : BGSCameraShot
{
    bool IsInitialized();
    float TESCombatStyle_GetTargetingFOV();
    void __thiscall BGSCameraShot_FreeCamera();
    float __thiscall GetFloatAtOffset58();
    bool __thiscall BGSCameraShot_IsFirstPerson();
    int GetField38();
    void SetByteAt76(unsigned char value);
};

int DAT_011f21b8;
PlayerCharacter* DAT_011f21f0;

// @fnv 0x009c6a30
VATS::VATS() : spVATSLight(nullptr)
{
    eMode = 0;
    DAT_011f21b8 = 0;
    pCameraList = nullptr;
    pCamera = nullptr;
    fCameraTimer = fCameraMinTimer = 0.0f;
    pFirstProjectile = pLastProjectile = nullptr;
    pMeleeAttack = nullptr;
    pImagespaceMod = pTransitionImagespaceMod = nullptr;
    // The PC constructor leaves bAiming alone (zero-initialized in the singleton).
    spVATSLight = nullptr;
    bFirstVatsAttack = true;
    iKillCount = 0;
    pUnEquipWeapon = nullptr;
    pUnEquipExtra = nullptr;
}

// @fnv 0x009c6b30
VATS::~VATS()
{
    ResetCameraShot();
}

// @fnv 0x009c6ba0
void VATS::ResetCameraShot()
{
    ProcessVATSCommands();
    if (pCamera)
        static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_FreeCamera();
    pCameraList = nullptr;
    pCamera = nullptr;
    fCameraTimer = fCameraMinTimer = 0.0f;
    if (pImagespaceMod)
    {
        ImageSpaceModifierInstance_Stop(pImagespaceMod);
        pImagespaceMod = nullptr;
    }
    if (pTransitionImagespaceMod)
    {
        ImageSpaceModifierInstance_Stop(pTransitionImagespaceMod);
        pTransitionImagespaceMod = nullptr;
    }
}

float BSTimer_QGlobalTimeMultiplierTarget();

extern TimeGlobal g_timeGlobal;
extern PlayerCharacter* g_thePlayer;
extern bool DAT_011f21d0;
extern SettingT_GameSettingCollection_ DAT_011cf374;


#include "../../../../include/bhkWorld.h"

// @fnv 0x0093e770
// PC restores the player animation and resets the receiver timer at +0xe18.
void PlayerCharacter::EndSlowMotion(int mode, bool force)
{
    g_timeGlobal.BSTimer_RestoreGlobalTimeMultiplierCache();
    if (GetAnimation(!PlayerCharacter_Is3rdPerson()))
    {
        GetAnimation(!PlayerCharacter_Is3rdPerson())
            ->Animation_SetGlobalTimeMultiplier(1.0f);
    }
    if (mode == 2 && (force || !PlayerCharacter::UpdatePlayerStatus()))
    {
        reinterpret_cast<CameraPathManager*>(g_thePlayer)->SetCameraPathEnabled(false, 3);
        g_011f2250.QuitVATSPlayback(false, true);
        g_011f2250.ResetCameraShot();
        g_011f2250.SetMode(0, true);
        DAT_011f21d0 = true;
    }
    fVATSTimer = 0.0f;
}

// @fnv 0x009c8cc0
// pdb: VATS::GetPlayerUpdateMult | VATS.obj | retail, call graph (shared callers), high
// pdb locals: fplayerUpdateMult
float VATS::GetModeTimeMultiplier()
{
    float multiplier = 1.0f;
    if (eMode == 4)
    {
        if (pCamera && !static_cast<CameraShotExtra*>(pCamera)->IsInitialized())
            multiplier = 1.0f;
        else if (pCamera && static_cast<CameraShotExtra*>(pCamera)->TESCombatStyle_GetTargetingFOV() > 0.0)
            multiplier = static_cast<CameraShotExtra*>(pCamera)->TESCombatStyle_GetTargetingFOV();
        else
            multiplier = DAT_011cf374.Float()->f;
    }
    multiplier *= BSTimer_QGlobalTimeMultiplierTarget() / hkpCharacterContext::GetReferenceTimeStep();
    return multiplier;
}

class HitData;
typedef char _sizecheck_VATS_COMMAND[sizeof(VATSCommand) == 40 ? 1 : -1];


struct Animation;


struct FUN_00498910_shell
{
    void Animation_SpecialIdleFree(bool, bool);
};

// @fnv 0x009ca410
void VATS::ProcessVATSCommands()
{
    if (pMeleeAttack)
    {
        ((FUN_00498910_shell*)((const Actor*)DAT_011f21f0)->GetAnimation())->Animation_SpecialIdleFree(true, false);
        pMeleeAttack = nullptr;
    }
    while (!commandList.IsEmpty())
    {
        delete commandList.GetItem();
        commandList.RemoveHead();
    }
}

extern float DAT_011afe74;
extern float DAT_011afe78;
extern unsigned char DAT_012677cc;

// Returns DAT_011afe78 when DAT_012677cc is set, otherwise DAT_011afe74.
// @fnv 0x009c8ef0
// src: COMMUNITY 0x009c8ef0
float __cdecl bhkWorld_GetMaxPickTime()
{
    float fResult;
    if (DAT_012677cc)
        fResult = DAT_011afe78;
    else
        fResult = DAT_011afe74;
    return fResult;
}

struct SoundListEntry;

struct SoundListView
{
    void AddTail(SoundListEntry* const&);
    void VATS_QueueAction(SoundListEntry* apCommand);
};

// @fnv 0x009c71a0
// src: XBOX_RETAIL_PDB 0x009c71a0
// pdb: VATS::QueueAction | VATS.obj | retail, call graph, high
// pdb params: apCommand
void SoundListView::VATS_QueueAction(SoundListEntry* apCommand)
{
    AddTail(apCommand);
}

struct ListHolder
{
    bool _ref_008256d0();
    void* _ref_006815c0();
    void* VATS_GetCurrentAction();
};

// @fnv 0x009c71c0
// src: XBOX_PDB 0x009c71c0
// pdb: VATS::GetCurrentAction | VATS.obj | debug, upstream name already matches, high
void* ListHolder::VATS_GetCurrentAction()
{
    if (!_ref_008256d0())
        return *(void**)_ref_006815c0();
    return 0;
}

struct MyList
{
    bool _ref_008256d0();
    MyList* _ref_00726070();
    VATSCommand** _ref_006815c0();
    VATSCommand* VATS_GetLastAction();
};
// @fnv 0x009c71f0
// src: XBOX_PDB 0x009c71f0
// pdb: VATS::GetLastAction | VATS.obj | debug, upstream name already matches, high
// pdb locals: iter
VATSCommand* MyList::VATS_GetLastAction()
{
    MyList* iter;
    iter = this;
    while (iter && !iter->_ref_008256d0())
    {
        if (!iter->_ref_00726070())
            return *iter->_ref_006815c0();
        iter = iter->_ref_00726070();
    }
    return 0;
}

float __cdecl bhkWorld_GetMaxPickTime();
extern float DAT_012677c4;
// Returns true when the pick count override is not active and FUN_009c8ef0() is less than DAT_012677c4; otherwise false.
// @fnv 0x009c8ea0
// src: COMMUNITY 0x009c8ea0
// pdb: bhkWorld::QPickTimeOverMax | VATS.obj | debug, object-file run extension, low
bool __cdecl bhkWorld_GetPickTimeOverMax()
{
    return !bhkWorld::QPickCountOverride() ? bhkWorld_GetMaxPickTime() < DAT_012677c4 : false;
}

// @fnv 0x009c9900
void CameraShotExtra::SetByteAt76(unsigned char param_2)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x76) = param_2;
}

struct FUN_009ca4a0
{
    void VATS_COMMAND_Initialize();
    FUN_009ca4a0();
};

// @fnv 0x009ca4a0
// pdb: VATS_COMMAND::VATS_COMMAND | VATS.obj | retail, call graph, high
FUN_009ca4a0::FUN_009ca4a0()
{
    VATS_COMMAND_Initialize();
}

struct Helper62d0
{
    Helper62d0& operator=(void const*);
};

struct FUN_009d9ec0_shell
{
    void AssignAtOffsetB0(void* p);
};

// @fnv 0x009d9ec0
// pdb: PathingRequestLOS::SetLOSGridMap | CombatProcedureSearch.obj | debug, object-file gap fill, medium
// pdb params: aspLOSGridMap
void FUN_009d9ec0_shell::AssignAtOffsetB0(void* apValue)
{
    ((Helper62d0*)((char*)this + 0xb0))->operator=(apValue);
}

struct FUN_0063cfe0_Inner
{
    virtual ~FUN_0063cfe0_Inner();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

struct FUN_0063cfe0_shell
{
    char _pad_00[0x18];
    FUN_0063cfe0_Inner m_inner;
    void TESClimate_GetNightSkyModel();
};

// @fnv 0x0063cfe0
// src: COMMUNITY 0x0063cfe0
// pdb: TESClimate::GetNightSkyModel | Sky.obj | debug, upstream name already matches, high
void FUN_0063cfe0_shell::TESClimate_GetNightSkyModel()
{
    m_inner.v5();
}

struct VATS_COMMAND_LIST
{
    VATS_COMMAND_LIST();
    int iType;
    bool bFlag;
    char _pad_6[2];
    char _pad_8[4];
    PlayerCharacter* pOwner;
    char _pad_10[24];
    void __thiscall VATS_InitPlayerDeath();
};
// @fnv 0x009ca1f0
// src: XBOX_RETAIL_PDB 0x009ca1f0
// pdb: VATS::InitPlayerDeath | VATS.obj | retail, object-file run extension, high
// pdb locals: pcommand
void __thiscall VATS_COMMAND_LIST::VATS_InitPlayerDeath()
{
    ((VATS*)this)->QuitVATSPlayback(false, false);
    VATS_COMMAND_LIST* pCommand = new VATS_COMMAND_LIST;
    pCommand->iType = 15;
    pCommand->bFlag = true;
    pCommand->pOwner = g_thePlayer;
    ((SoundListView*)this)->VATS_QueueAction((SoundListEntry*)pCommand);
    ((VATS*)this)->SetMode(4, false);
    HUDMainMenu::UpdateVisibilityState(4);
}

bool __cdecl ActionPoints_IsAttackAction(int);


// No include/HitData.h exists yet; constructor/reset at 0x009b4d90/0x009b4dc0 use this 0x64-byte layout.
// pdb: class HitData, size 0x64, 21 members
class HitData
{
  public:
    Actor* pAggressor; // src: XBOX_RETAIL_PDB +0x0 (old: m_pAggressor)
    TESObjectREFR* pTarget;
    TESObjectREFR* pSourceRef; // src: XBOX_RETAIL_PDB +0x8 (old: m_pSourceReference)
    unsigned int eAttackSkill; // src: XBOX_RETAIL_PDB +0xc (old: m_uiHitLocation)
    unsigned int eDamageLimb; // src: XBOX_RETAIL_PDB +0x10 (old: m_uiHitFlags)
    float fHealthDamage; // src: XBOX_RETAIL_PDB +0x14 (old: m_fDamage)
    float fTotalDamage; // src: XBOX_RETAIL_PDB +0x18 (old: m_fArmorDamage)
    float fFatigueDamage; // src: XBOX_RETAIL_PDB +0x1c (old: m_fHealthDamage)
    float fTargetedLimbDamage; // src: XBOX_RETAIL_PDB +0x20 (old: m_fLimbDamage)
    float fPercentBlocked; // src: XBOX_RETAIL_PDB +0x24 (old: m_fFatigueDamage)
    float fArmorDamage; // src: XBOX_RETAIL_PDB +0x28 (old: m_fSneakAttackMultiplier)
    float fDamageToWeapon; // src: XBOX_RETAIL_PDB +0x2c (old: m_fCriticalHitMultiplier)
    TESObjectWEAP* pWeapon;
    float fWeaponHealth; // src: XBOX_RETAIL_PDB +0x34 (old: m_fWeaponDamage)
    NiPoint3 kHitLocation; // src: XBOX_RETAIL_PDB +0x38 (old: vOffset1)
    NiPoint3 kHitDirection; // src: XBOX_RETAIL_PDB +0x44 (old: vOffset2)
    void* pCriticalEffect; // src: XBOX_RETAIL_PDB +0x50 (old: m_pHitDataObjectAtOffset50)
    void* pVATSCommand; // src: XBOX_RETAIL_PDB +0x54 (old: m_pHitDataObjectAtOffset54)
    unsigned int uiFlags;
    float fBonusMult; // src: XBOX_RETAIL_PDB +0x5c (old: m_fHitValueAtOffset5C)
    int iRefCount; // src: XBOX_RETAIL_PDB +0x60 (old: BackgroundTask)

    HitData();
    void ClearData_009b4dc0();
    void SetFlag(int flag, bool val);
};
typedef char HitDataSizeCheck[sizeof(HitData) == 0x64 ? 1 : -1];

void __cdecl SetContextInfo(HitData*, VATSCommand*);


// @fnv 0x009c8e00
// src: COMMUNITY 0x009c8e00
// pdb: VATS::EvaluateCommand | VATS.obj | retail, upstream name already matches, high
// pdb params: apCommand
void VATS::EvaluateCommand(VATSCommand* apCommand)
{
    if (apCommand && ActionPoints_IsAttackAction(apCommand->eAction))
    {
        if (apCommand->bSuccess && apCommand->pTarget && !bhkWorld_GetPickTimeOverMax())
        {
            if (!DAT_011f21f0->Actor_LineOfSight(1, (Actor*)apCommand->pTarget, 1, 0, 0))
            {
                apCommand->bSuccess = false;
            }
        }

        if (apCommand->m_pActionObject)
        {
            apCommand->m_pActionObject->ClearData_009b4dc0();
        }

        SetContextInfo(apCommand->m_pActionObject, apCommand);
    }
}

// @fnv 0x009c9a50
void VATS::SetVATSLight(NiLight* apLight, bool abRemoveOld)
{
    if (abRemoveOld && spVATSLight.m_pObject)
        spVATSLight = nullptr;
    if (apLight)
    {
        spVATSLight = NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0)->AddLight(apLight, true);
        NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0)->AttachChildInAvailableSlot(apLight, true);
    }
}

void* __cdecl operator new(size_t);


struct FUN_009ca500_shell : public VATSCommand
{
    void VATS_COMMAND_Initialize();
};

// @fnv 0x009ca500
// src: XBOX_PDB 0x009ca500
// pdb: VATS_COMMAND::Initialize | VATS.obj | retail, upstream name already matches, high
void FUN_009ca500_shell::VATS_COMMAND_Initialize()
{
    eAction = 0x16;
    bSuccess = false;
    m_kFieldAfterWeaponFlags = false;
    m_bFirstActionFlag = false;
    m_bSecondActionFlag = false;
    m_ucFirstActionCode = 0;
    m_ucSecondActionCode = 0;
    pTarget = 0;
    m_iActionValue = 0x4d;
    m_pActionObject = new HitData();
    m_fArmorDamage = 0.0f;
    m_fOverrideActionPoints = 0.0f;
    m_fHealthDamage = 0.0f;
    m_bFinalActionFlag = false;
}



// @fnv 0x009c8c40
// pdb: VATS::SetLastProjectile | VATS.obj | debug, call graph (shared callers), high
// pdb params: apProjectile
// pdb locals: bnewCamera
void VATS::SetValue(int apProjectile)
{
    pLastProjectile = reinterpret_cast<Projectile*>(apProjectile);
    if (pCamera != 0)
    {
        HandleCommand(VATS_GetCurrentAction());
        if (fCameraMinTimer == 0.0)
        {
            bool ok = true;
            while (pCamera != 0 && ok && DAT_011f21b8 > static_cast<CameraShotExtra*>(pCamera)->GetField38())
                ok = UseNextCamera();
        }
    }
}

extern TESObjectREFR* DAT_011f21cc;


// Clears DAT_011f21cc if it equals target, then walks the command list removing every command whose pTarget is target.
// @fnv 0x009c9e90
// pdb: VATS::ClearTarget | VATS.obj | debug, object-file gap fill, medium
// pdb params: apRef
// pdb locals: plist, plastlist, pcommand
void VATS::RemoveCommandsForTarget(TESObjectREFR* target)
{
    if (target == DAT_011f21cc)
        DAT_011f21cc = 0;

    BSSimpleList<VATSCommand*>* current = &commandList;
    BSSimpleList<VATSCommand*>* previous = 0;
    while (current != 0 && !current->IsEmpty())
    {
        VATSCommand* command = current->GetItem();
        if (command->pTarget == target)
        {
            delete command;

            if (previous)
            {
                previous->Remove(command);
                current = previous->GetNext();
            }
            else
            {
                current->RemoveHead();
            }
        }
        else
        {
            previous = current;
            current = current->GetNext();
        }
    }
}

struct VatsCmd9c9
{
    int m_eRequestType;
};
struct VatsList9c9
{
    VatsCmd9c9** FUN_006815c0();
    bool VATS_IsMeleeCommand(VatsCmd9c9* apCommand);
};

// @fnv 0x009c9f60
// src: XBOX_DEBUG_PDB 0x009c9f60
// pdb: VATS::IsMeleeCommand | VATS.obj | debug, call graph, high
// pdb params: apCommand
// pdb locals: pcommand
bool VatsList9c9::VATS_IsMeleeCommand(VatsCmd9c9* apCommand)
{
    VatsCmd9c9* pkCommand = apCommand;
    if (!pkCommand)
        pkCommand = *FUN_006815c0();
    if (pkCommand)
    {
        switch (pkCommand->m_eRequestType)
        {
        case 0:
        case 1:
        case 2:
        case 16:
        case 17:
        case 20:
        case 21:
            return true;
        }
    }
    return false;
}


struct ThisStub
{
    void Animation_UpdateSceneGraphNoController();
};


class TemporaryEffect
{
  public:
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void vfn_c();
    virtual ~TemporaryEffect();
    float GetAlphaMult();
    void SetProcessValue(float);
    void FUN_008c4640();
};
extern TemporaryEffect* DAT_011f21e8;
extern TemporaryEffect* DAT_011f21ec;

struct TIM_008b2010
{
    TESIdleForm* FUN_00600950(PlayerCharacter*, TESObjectREFR*);
};
extern TIM_008b2010* DAT_011cb6a0;

using ::SettingT;
extern SettingT<GameSettingCollection> originalRuntimeFloatSetting548;
extern SettingT<GameSettingCollection> originalRuntimeFloatSetting554;
extern SettingT<GameSettingCollection> originalRuntimeFloatSetting555;

struct TESObjectWEAP;

void FalloutAudio_MysteriousStrangerAppears();
float __cdecl CombatUtilities_GetWeaponReach(Actor*, int);
bool __fastcall TESObjectWEAP_IsMeleeWeapon(TESObjectWEAP*);
bool __cdecl BuildPathingRequest(PlayerCharacter*, TESObjectREFR*, float, NiPoint3*);
void FNV_Warning(const char*, ...);


// @fnv 0x009c9280
// src: XBOX_RETAIL_PDB 0x009c9280
// pdb: VATS::UpdateMeleeAttack | VATS.obj | retail, string-set bridge, high
// pdb params: apCommand
// pdb locals: newPos, fdesiredDistance
void VATS::UpdateMeleeAttack(VATSCommand* apCommand)
{
    if (apCommand->m_ucFirstActionCode)
    {
        if ((TemporaryEffect*)DAT_011f21f0 == DAT_011f21e8 || (TemporaryEffect*)DAT_011f21f0 == DAT_011f21ec ||
            this->IsMeleeCommand(apCommand))
        {
            if (apCommand->pTarget)
            {
                float fDistance = 0.0f;
                if (apCommand->m_bFirstActionFlag)
                {
                    fDistance = *originalRuntimeFloatSetting548.Float();
                    if (DAT_011f21e8->GetAlphaMult() != 1.0)
                    {
                        DAT_011f21e8->SetProcessValue(1.0f);
                        DAT_011f21e8->FUN_008c4640();
                        FalloutAudio_MysteriousStrangerAppears();
                    }
                }
                else if (apCommand->m_bFinalActionFlag)
                {
                    fDistance = *originalRuntimeFloatSetting548.Float();
                    if (DAT_011f21ec->GetAlphaMult() != 1.0)
                    {
                        DAT_011f21ec->SetProcessValue(1.0f);
                        DAT_011f21ec->FUN_008c4640();
                        FalloutAudio_MysteriousStrangerAppears();
                    }
                }
                else
                {
                    fDistance =
                        CombatUtilities_GetWeaponReach((Actor*)DAT_011f21f0, (int)((Actor*)DAT_011f21f0)->Actor_GetCurrentWeapon());
                    if (!((Actor*)DAT_011f21f0)->Actor_GetCurrentWeapon())
                    {
                        fDistance *= *originalRuntimeFloatSetting554.Float();
                    }
                    else if (TESObjectWEAP_IsMeleeWeapon((TESObjectWEAP*)((Actor*)DAT_011f21f0)->Actor_GetCurrentWeapon()))
                    {
                        fDistance *= *originalRuntimeFloatSetting555.Float();
                    }
                }

                NiPoint3 targetPos;
                if ((TemporaryEffect*)DAT_011f21f0 == DAT_011f21e8 || (TemporaryEffect*)DAT_011f21f0 == DAT_011f21ec)
                {
                    ((TESObjectREFR*)DAT_011f21f0)->SetLocationOnReference(*((const TESObjectREFR*)g_thePlayer)->GetPos());
                }

                if (BuildPathingRequest(DAT_011f21f0, apCommand->pTarget, fDistance, &targetPos))
                {
                    ((Actor*)DAT_011f21f0)->SetPos(&targetPos);
                    reinterpret_cast<void (__thiscall*)(Actor*, TESObjectREFR*)>((*reinterpret_cast<void***>(DAT_011f21f0))[0xB0])((Actor*)DAT_011f21f0, apCommand->pTarget);
                    if (g_thePlayer == DAT_011f21f0 && !this->VATS_GetLineOfSight(apCommand))
                    {
                        ((Actor*)DAT_011f21f0)->SetPos(((const TESObjectREFR*)apCommand->pTarget)->GetPos());
                        reinterpret_cast<void (__thiscall*)(Actor*, TESObjectREFR*)>((*reinterpret_cast<void***>(DAT_011f21f0))[0xB0])((Actor*)DAT_011f21f0, apCommand->pTarget);
                    }
                }
                else
                {
                    ((Actor*)DAT_011f21f0)->SetPos(((const TESObjectREFR*)apCommand->pTarget)->GetPos());
                    reinterpret_cast<void (__thiscall*)(Actor*, TESObjectREFR*)>((*reinterpret_cast<void***>(DAT_011f21f0))[0xB0])((Actor*)DAT_011f21f0, apCommand->pTarget);
                }

                ((ThisStub*)((TESObjectREFR*)DAT_011f21f0)->GetAnimData())->Animation_UpdateSceneGraphNoController();
            }
        }

        this->pMeleeAttack = DAT_011cb6a0->FUN_00600950(DAT_011f21f0, apCommand->pTarget);
        if (this->pMeleeAttack)
        {
            if (this->pMeleeAttack->GetFlagsMasked() != 4)
            {
                FNV_Warning(
                    "COMBAT: Bad VATS Melee Attack '%s' in the idle manager. Attacks should be tagged for 'Weapon' anim group section.",
                    this->pMeleeAttack->GetName());
                this->pMeleeAttack = 0;
            }
        }
    }
}

namespace fnv_009c9ae0 {
// 0x009c9ae0  unit_21e1906d19b4.cpp  /MT /Od /Oy- /GS /EHsc /Gy
// thiscall, 1 stack arg (ret 4) - VATS point-light update.



struct FloatGlobal9c9
{
    float FUN_00450410();
};


NiPoint3 NiPoint3_TransformByMatrix3(NiPoint3 const& krValue, float const* pafMatrix);
float LinearInterpolate(float a, float b, float c, float d, float e);
float BSMAX_00404010(float a, float b);
float BSMIN(float a, float b);

extern Actor* g_pkPlayer9c9;
extern FloatGlobal9c9 DAT_011f2304;
extern FloatGlobal9c9 DAT_011f222c;
extern FloatGlobal9c9 DAT_011f220c;
extern FloatGlobal9c9 DAT_011f2200;
extern FloatGlobal9c9 DAT_011f2298;
extern SettingT_GameSettingCollection_ DAT_011f22cc;
extern SettingT_GameSettingCollection_ DAT_011f22a8;
extern SettingT_GameSettingCollection_ DAT_011f21f4;

}  // namespace fnv_009c9ae0

// @fnv 0x009c9ae0
// src: XBOX_PDB 0x009c9ae0
// pdb: VATS::UpdateVATSLight | VATS.obj | retail, upstream name already matches, high
// pdb params: apVictim
// pdb locals: pactor, pos, ftargetluminance, lightcolor, ktarget, radius, intensity, fdirect, vec, ilights, rotmat, fambient
void VATS::UpdateVATSLight(Actor* apVictim)
{
    using namespace fnv_009c9ae0;
    if (apVictim->IsActor())
    {
        if (apVictim->GetNiNode())
        {
            if (spVATSLight.m_pObject)
            {
                Actor* pOwner = apVictim;
                if (pOwner->GetProcess())
                {
                    NiPoint3 kCenter5 = (const NiPoint3&)((const NiAVObject*)apVictim->GetNiNode())->NiAVObject_GetWorldBound().GetNavMeshData();
                    NiPoint3 aKDir = *(const NiPoint3*)((const Actor*)g_pkPlayer9c9)->GetPos() - *(const NiPoint3*)((const Actor*)apVictim)->GetPos();

                    // The 36-byte rotation uses the shared matrix; 0x004a0c90 is its Z rotation helper.
                    NiMatrix3 kRotX;
                    kRotX.MakeZRotation(DAT_011f2304.FUN_00450410());

                    aKDir.Unitize_004a0c10();
                    aKDir = NiPoint3_TransformByMatrix3(aKDir, (float const*)&kRotX);
                    aKDir *= DAT_011f222c.FUN_00450410();

                    kCenter5 = kCenter5 + aKDir;
                    kCenter5.z += DAT_011f220c.FUN_00450410();

                    NiPoint3 kOffset5(DAT_011f21f4.Float()->f, DAT_011f22a8.Float()->f,
                                      DAT_011f22cc.Float()->f);

                    int iOutVal = 0;
                    float fA9 = 0.0f;
                    float fB_ = 0.0f;

                    NiPoint3 _kSpawn = *(const NiPoint3*)((const Actor*)pOwner)->GetPos() + NiPoint3(0.0f, 0.0f, ((const Actor*)pOwner)->GetActorHeight());

                    float fScaleTmp =
                        ((ShadowSceneNode*)NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0U))->GetViewLuminanceAtPoint(_kSpawn, &iOutVal, &fA9, &fB_, *(const NiPoint3*)((const Actor*)g_pkPlayer9c9)->GetPos(),
                                                      spVATSLight.m_pObject->spLight.m_pObject) *
                        100.0;

                    float fRadiusTmp;
                    float _fRange = BSMIN(
                        1.0f, BSMAX_00404010(0.0f, LinearInterpolate(1.0f, 0.0f, DAT_011f2298.FUN_00450410(),
                                                                   DAT_011f2200.FUN_00450410(), fScaleTmp)));

                    kOffset5 *= _fRange;

                    fRadiusTmp = (kCenter5 - (const NiPoint3&)((const NiAVObject*)apVictim->GetNiNode())->NiAVObject_GetWorldBound().GetNavMeshData()).Length() * 2.0f;

                    spVATSLight.m_pObject->spLight.m_pObject->NiAVObject_SetWorldTranslate(&kCenter5);
                    spVATSLight.m_pObject->spLight.m_pObject->FUN_0050dd50((const ::NiPoint3&)NiPoint3(fRadiusTmp, 0.0f, 0.0f));
                    ((NiPointLight*)spVATSLight.m_pObject->spLight.m_pObject)->SetEffectColor((const ::NiPoint3&)kOffset5);
                    spVATSLight.m_pObject->spLight.m_pObject->SetAppCulled(false);
                }
            }
        }
    }
}

namespace fnv_009c9fe0 {


struct Cmd9c9
{
    int m_kNextStreamField[3];
    TESObjectREFR* m_pkTarget;
};

struct CmdList9c9
{
    Cmd9c9** FUN_006815c0();
    NiPoint3 VATS_GetTargetPercentagePos(float afPercentage);
};

// @fnv 0x009c9fe0
// src: COMMUNITY 0x009c9fe0
// pdb: VATS::GetTargetPercentagePos | VATS.obj | retail, upstream name already matches, high
// pdb params: afPercentage
// pdb locals: startingPos, pcommand, endingPos, delta, flength
NiPoint3 CmdList9c9::VATS_GetTargetPercentagePos(float afPercentage)
{
    NiPoint3 kPlayerPos = (const NiPoint3&)((TESObjectREFR*)DAT_011f21f0)->Get3D()->NiAVObject_GetWorldBound().GetNavMeshData();
    Cmd9c9* pkCmd = *FUN_006815c0();
    if ((pkCmd && pkCmd->m_pkTarget) || DAT_011f21cc)
    {
        NiPoint3 kTarget = NiPoint3::ZERO;
        if (pkCmd && pkCmd->m_pkTarget)
        {
            if (pkCmd->m_pkTarget->GetNiNode())
                kTarget = (const NiPoint3&)((const NiAVObject*)pkCmd->m_pkTarget->GetNiNode())->NiAVObject_GetWorldBound().GetNavMeshData();
            else
                kTarget = *(const NiPoint3*)((const TESObjectREFR*)pkCmd->m_pkTarget)->GetPos();
        }
        else if (DAT_011f21cc)
        {
            if (((TESObjectREFR*)DAT_011f21cc)->GetNiNode())
                kTarget = (const NiPoint3&)((const NiAVObject*)((TESObjectREFR*)DAT_011f21cc)->GetNiNode())->NiAVObject_GetWorldBound().GetNavMeshData();
            else
                kTarget = *(const NiPoint3*)((const TESObjectREFR*)DAT_011f21cc)->GetPos();
        }
        NiPoint3 kDirection = kTarget.SubtractIntoVector(kPlayerPos);
        float fScaleMultiplier = kDirection.UnitizeGetLength();
        kPlayerPos.ComputeValue_0063c8a0(kDirection.ApplyScaled(fScaleMultiplier).ApplyScaled(afPercentage).ProcessAndReturnValue_0053d280(100.0f));
    }
    return kPlayerPos;
}
}  // namespace fnv_009c9fe0

struct FUN_009c95e0_AnimGroup
{
    bool FUN_004937c0();
    bool FUN_004937e0();
};
struct FUN_009c95e0_Seq
{
    FUN_009c95e0_AnimGroup* GetAnimGroup();
};
struct FUN_009c95e0_Anim
{
    FUN_009c95e0_Seq* Animation_GetCurrentSequence(int a);
    int GetSlotValue(int a);
};
extern SettingT_GameSettingCollection_ DAT_011cf81c;


// Processes a VATS command, updating the camera state flag DAT_011f21b8 based on validity, animation, and target distance checks.
// @fnv 0x009c95e0
// pdb: VATS::UpdateCurrentCameraAction | VATS.obj | debug, object-file run extension, low
// pdb params: apCommand
// pdb locals: panim, pseq, bnewCamera, deltaPos
void VATS::HandleCommand(VATSCommand* command)
{
    if (IsMeleeCommand(command))
    {
        FUN_009c95e0_Anim* animation = (FUN_009c95e0_Anim*)((const Actor*)DAT_011f21f0)->GetAnimation();
        if (DAT_011f21b8 == 0)
        {
            FUN_009c95e0_Seq* sequence = animation->Animation_GetCurrentSequence(4);
            if (!sequence || (sequence->GetAnimGroup()->FUN_004937c0() && command->m_ucFirstActionCode == 0) ||
                (sequence->GetAnimGroup()->FUN_004937e0() && animation->GetSlotValue(4) >= 1))
            {
                DAT_011f21b8 = 2;
            }
            else if (command->pTarget)
            {
                if (command->pTarget->HasHealth(false))
                    DAT_011f21b8 = 2;
            }
            if (DAT_011f21b8 == 2)
            {
                if (fCameraMinTimer == 0.0)
                {
                    bool flag = true;
                    while (flag && DAT_011f21b8 > static_cast<CameraShotExtra*>(pCamera)->GetField38())
                        flag = UseNextCamera();
                }
            }
        }
        return;
    }
    if (command && command->eAction == 0x12)
    {
        DAT_011f21b8 = 2;
        static_cast<CameraShotExtra*>(pCamera)->SetByteAt76(1);
        return;
    }
    if (pFirstProjectile && DAT_011f21b8 == 0)
        DAT_011f21b8 = 1;
    if (pFirstProjectile || pLastProjectile)
    {
        if (!pFirstProjectile)
            DAT_011f21b8 = 2;
        else if (pFirstProjectile && pLastProjectile && (!pCamera || static_cast<CameraShotExtra*>(pCamera)->GetField38() == 2))
            DAT_011f21b8 = 2;
        else
        {
            NiPoint3 ptOffset = *static_cast<const TESObjectREFR*>(command->pTarget)->GetPos() - *reinterpret_cast<const TESObjectREFR*>(pFirstProjectile)->GetPos();
            if (ptOffset.Length() < *DAT_011cf81c.Setting_Int() + command->pTarget->GetMaximum().y)
                DAT_011f21b8 = 2;
            else if (pLastProjectile)
            {
                ptOffset = *static_cast<const TESObjectREFR*>(command->pTarget)->GetPos() - *reinterpret_cast<const TESObjectREFR*>(pLastProjectile)->GetPos();
                if (ptOffset.Length() < *DAT_011cf81c.Setting_Int() + command->pTarget->GetMaximum().y)
                    DAT_011f21b8 = 2;
            }
        }
    }
    else if (DAT_011f21b8 == 1)
        DAT_011f21b8 = 2;
}


struct VatsCmd_ca2c0 : public VATSCommand
{
    VatsCmd_ca2c0();
};


// Creates a VATS command targeting a1, sets its action, success, and hit data, then queues it and updates the VATS state.
// @fnv 0x009ca2c0
// src: COMMUNITY 0x009ca2c0
// pdb: VATS::ForceTargetKillShot | VATS.obj | retail, upstream name already matches, high
// pdb params: pTarget, eDamageLimb
// pdb locals: pcommand, pWeap
void VATS::ForceTargetKillShot(TESObjectREFR* apTarget, int eDamageLimb)
{
    QuitVATSPlayback(false, false);
    VATSCommand* cmd = new VatsCmd_ca2c0();
    cmd->eAction = 0x12;
    cmd->bSuccess = true;
    cmd->pTarget = apTarget;
    if (eDamageLimb == -1)
    {
        eDamageLimb = 0;
    }
    cmd->m_pActionObject->eDamageLimb = eDamageLimb;
    if (g_thePlayer->GetCurrentProcess() && g_thePlayer->GetCurrentProcess()->GetActiveWeapon())
    {
        TESObjectWEAP* weapon = g_thePlayer->GetCurrentProcess()->GetActiveWeapon()->GetFlags();
        cmd->m_pActionObject->pWeapon = weapon;
    }
    cmd->m_pActionObject->SetFlag(0x10, true);
    DAT_011f21f0 = g_thePlayer;
    QueueAction(cmd);
    SetMode(4, false);
}

extern SettingT_GameSettingCollection_ g_011ce7e4;

class TemporaryEffect;
extern TemporaryEffect* DAT_011f21e8;
extern TemporaryEffect* DAT_011f21ec;
void __cdecl FUN_004d5c60(int);



// Deletes the current command, removes commands meeting the target checks, then sets player state and triggers action callbacks.
// @fnv 0x009c86b0
// src: XBOX_PDB 0x009c86b0
// pdb: VATS::FreeHeadAction | VATS.obj | retail, upstream name already matches, high
// pdb locals: pcommand, bkillNextCommandToo
void VATS::FreeHeadAction()
{
    if (commandList.IsEmpty())
    {
        return;
    }
    VATSCommand* pCmd = commandList.GetItem();
    if (pCmd)
    {
        delete pCmd;
        pCmd = 0;
        commandList.RemoveHead();
        if (pMeleeAttack)
        {
            ((FUN_00498910_shell*)((const Actor*)DAT_011f21f0)->GetAnimation())->Animation_SpecialIdleFree(true, false);
            pMeleeAttack = 0;
        }
        while (!commandList.IsEmpty())
        {
            pCmd = commandList.GetItem();
            bool bRemove = false;
            if (pCmd && pCmd->pTarget)
            {
                if (((TESObjectREFR*)pCmd->pTarget)->HasHealth(false))
                {
                    bRemove = true;
                }
                else if (pCmd->m_bFirstActionFlag)
                {
                    if (((TESObjectREFR*)pCmd->pTarget)->GetHealth() > *g_011ce7e4.Setting_Int())
                    {
                        bRemove = true;
                    }
                }
            }
            if (bRemove)
            {
                delete pCmd;
                pCmd = 0;
                commandList.RemoveHead();
            }
            else
            {
                break;
            }
        }
        if (pCmd && pCmd->m_bFirstActionFlag)
        {
            DAT_011f21f0 = (PlayerCharacter*)DAT_011f21e8;
            FUN_004d5c60(25);
        }
        if (pCmd && pCmd->m_bFinalActionFlag)
        {
            DAT_011f21f0 = (PlayerCharacter*)DAT_011f21ec;
            FUN_004d5c60(28);
        }
    }
}

struct CameraDisplayManager
{
    void __thiscall PlayerCharacter_SetFirstPerson(bool);
};
extern CameraDisplayManager* DAT_011dea3c;
extern unsigned char DAT_011f21d3;

// Advances the camera shot list past the current shot, updates m_fCameraDuration, and notifies the display manager or sets DAT_011f21d3.
// @fnv 0x009c9920
// src: XBOX_PDB 0x009c9920
// pdb: VATS::UseNextCamera | VATS.obj | retail, upstream name already matches, high
// pdb locals: plist, bretVal
bool __thiscall VATS::UseNextCamera()
{
    ::BSSimpleList< ::BGSCameraShot*>* nextCamera = pCameraList;
    bool found = false;
    while (nextCamera && nextCamera->GetItem() != pCamera)
    {
        nextCamera = nextCamera->GetNext();
    }
    if (nextCamera)
    {
        nextCamera = nextCamera->GetNext();
    }
    if (nextCamera)
    {
        if (pCamera)
        {
            static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_FreeCamera();
            pCamera = 0;
        }
        pCamera = nextCamera->GetItem();
        if (pCamera && fCameraMinTimer < static_cast<CameraShotExtra*>(pCamera)->GetFloatAtOffset58())
        {
            fCameraMinTimer = static_cast<CameraShotExtra*>(pCamera)->GetFloatAtOffset58();
        }
        if (pCamera && static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_IsFirstPerson())
        {
            DAT_011dea3c->PlayerCharacter_SetFirstPerson(true);
        }
        else
        {
            DAT_011f21d3 = 1;
        }
        found = true;
    }
    else if (!nextCamera && pCamera && !static_cast<CameraShotExtra*>(pCamera)->IsInitialized())
    {
        static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_FreeCamera();
        pCamera = 0;
    }
    return found;
}

// The transition runs on the receiver. The two light paths explicitly use
// the global instance, even if the mode was unchanged and force was false.
// @fnv 0x009c6c30
void VATS::SetMode(int state, bool force)
{
    if (state != eMode || force)
    {
        DAT_011f21f0 = g_thePlayer;
        switch (state)
        {
        case 3:
            pUnEquipWeapon = 0;
            pUnEquipExtra = 0;
            if (!g_011f2250.spVATSLight.m_pObject)
            {
                NiPointLight* pPointLight = new NiPointLight;
                g_011f2250.SetVATSLight(pPointLight, true);
            }
            break;
        case 2:
            pUnEquipWeapon = 0;
            pUnEquipExtra = 0;
            GetVATSEffect()->FOVATSEffectManager_DisableScan();
            if (!g_011f2250.spVATSLight.m_pObject)
            {
                NiPointLight* pPointLight = new NiPointLight;
                g_011f2250.SetVATSLight(pPointLight, true);
            }
            break;
        case 4:
            pUnEquipWeapon = 0;
            pUnEquipExtra = 0;
            iKillCount = 0;
            DAT_011f21d4 = 0.0f;
            DAT_011f21d8 = 0.0f;
            DAT_011f21d2 = false;
            DAT_011f21e4 = false;
            if (pImagespaceMod)
            {
                ImageSpaceModifierInstance_Stop(pImagespaceMod);
                pImagespaceMod = 0;
            }
            if (pTransitionImagespaceMod)
            {
                ImageSpaceModifierInstance_Stop(pTransitionImagespaceMod);
                pTransitionImagespaceMod = 0;
            }
            pTransitionImagespaceMod = fnv_0052a440::ImageSpaceModifierInstanceRB_Trigger(0.0f, DAT_011ce564.Float()->f, DAT_011ce424.Float()->f, DAT_011cf1f8.Float()->f,
                                   DAT_011ce6d8.Float()->f, NiPoint2(DAT_01016248, DAT_01016248), 0.0f);
            if (pTransitionImagespaceMod)
                pTransitionImagespaceMod->iFlags |= 1; // 005BBD60(true)
            break;
        case 0:
            if (DAT_011f21e8)
            {
                delete DAT_011f21e8;
                DAT_011f21e8 = 0;
            }
            if (DAT_011f21ec)
            {
                delete DAT_011f21ec;
                DAT_011f21ec = 0;
            }
            reinterpret_cast<GameTimerRecord*>(&g_timeGlobal)->SetGlobalTimeMultiplier(1.0f, true);
            g_forcedCameraPath = 0;
            g_queuedCameraPath = 0;
            DAT_011f21c8 = 0;
            if (pCamera)
                static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_FreeCamera();
            DAT_011f21b8 = 0;
            pCameraList = 0;
            pCamera = 0;
            fCameraTimer = 0.0f;
            fCameraMinTimer = 0.0f;
            pFirstProjectile = 0;
            pLastProjectile = 0;
            g_currentCameraPath = 0;
            DAT_011f21d3 = false;
            if (pImagespaceMod)
            {
                ImageSpaceModifierInstance_Stop(pImagespaceMod);
                pImagespaceMod = 0;
            }
            if (pTransitionImagespaceMod)
            {
                ImageSpaceModifierInstance_Stop(pTransitionImagespaceMod);
                pTransitionImagespaceMod = 0;
            }
            bFirstVatsAttack = true;
            g_thePlayer->SetAimingWeapon(false, false, false);
            g_thePlayer->CanStartCombat(false);
            g_osGlobals->Main_GetControls(6)->Controls_ClearUserAction();
            if (pUnEquipWeapon)
            {
                g_thePlayer->UnEquipObject(pUnEquipWeapon, 1, pUnEquipExtra, false, true, true);
                pUnEquipWeapon = 0;
                pUnEquipExtra = 0;
            }
            break;
        }
        BSShaderManager_SetFullScreenMotionBlurVATS(state == 2);
        eMode = state;
        if (eMode == 0)
        {
            HUDMainMenu::UpdateVisibilityState(1);
            DAT_011f21d0 = true;
        }
    }
    switch (state)
    {
    case 2:
    case 3:
        if (DAT_011f21cc)
            g_011f2250.UpdateVATSLight(static_cast<Actor*>(DAT_011f21cc));
        break;
    case 0:
        if (g_011f2250.spVATSLight.m_pObject)
        {
            NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0)->RemoveLight(
                g_011f2250.spVATSLight.m_pObject->spLight.m_pObject);
            NiAdditionalGeometryData::GetShadowSceneNodeForIndex(0)->RemoveObject(
                g_011f2250.spVATSLight.m_pObject->spLight.m_pObject);
            g_011f2250.SetVATSLight(0, true);
        }
        break;
    }
}
