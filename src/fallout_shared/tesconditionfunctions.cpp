#include "../../include/ProcessLists.h"
// Load the common templates before the Windows declarations from TESFile.
#include "../../include/MagicTarget.h"
#include "../../include/TESFullName.h"
#define PCH WindowsPCH
#include "../../include/TESFile.h"
#undef PCH
#include "../../include/NiNode.h"
// Older NiNode headers define a separate NiTArray. Newer headers already
#include "../../include/NiTexturingProperty.h"
#include "../../include/NiMemObject.h"
#include "../../include/NiPoint3.h"
#include "../../include/BGSOpenCloseForm.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/BSXFlags.h"
// ProcessAnimationAction names the process enum separately from the shared global action enum.
#include "../../include/BaseProcess.h"
#include "../../include/ANIMATION_ACTION.h"
#include "../../include/Actor.h"
#include "../../include/Character.h"
#include "../../include/EffectSetting.h"
#include "../../include/ExtraDataList.h"
#include "../../include/InventoryChanges.h"
#include "../../include/InventoryStackRecord.h"
#include "../../include/MagicTarget.h"
#include "../../include/MiddleHighProcess.h"
#include "../../include/NiAVObject.h"
#include "../../include/PlayerCharacter.h"

#include "../../include/SettingT_GameSettingCollection_.h"
#include "../../include/Sky.h"
#include "../../include/TESActorBaseData.h"
#include "../../include/TESBipedModelForm.h"
#include "../../include/TESChallenge.h"
#include "../../include/TESClass.h"
#include "../../include/TESFaction.h"
#include "../../include/TESFullName.h"
#include "../../include/TESObject.h"
#include "../../include/TESObjectCELL.h"
#include "../../include/TESPackage.h"
#include "../../include/TESQuest.h"
#include "../../include/TESRegion.h"
#include "../../include/TESWaterForm.h"


#include "../../include/BGSCameraPath.h"
#include "../../include/BGSDestructibleObjectForm.h"
#include "../../include/GameTimerRecord.h"
#include "../../include/NiExtraData.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiPoint3.h"
#define __vecDelDtor DeclaredVectorDeletingDestructor
#include "../../include/ScriptLocals.h"
#undef __vecDelDtor
#include "../../include/TES.h"
#include "../../include/TESMagicTargetForm.h"
#include "../../include/TESRace.h"
#include "../../include/TESRecipe.h"
#include "../../include/TESReputation.h"
#include "../../include/TESWeather.h"
#include "../../include/V4.h"

#include "../../include/BGSTalkingActivator.h"
#include "../../include/MagicItem.h"
#include "../../include/TESActorBase.h"
#include "../../include/TESCreature.h"
#include "../../include/TESNPC.h"
#include "../../include/TESObjectWEAP.h"
// ActorValueUtility_tesconditionfunctions: local type (was include/ActorValueUtility.h, which had no evidence of one real class); its methods are 0x00648b50 GamePlayFormulas::GetRequiredExperiencePoints
class ActorValueUtility_tesconditionfunctions
{
public:
    static int __cdecl GamePlayFormulas_GetRequiredExperiencePoints(int);
};
#include "../../include/BGSQuestObjective.h"
#include "../../include/BaseExtraList.h"
#include "../../include/BaseFormComponent.h"
#include "../../include/MapEntryCount.h"
#include "../../include/MobileObject.h"
#include "../../include/PerkEntryConditionSet.h"
#include "../../include/PlacedObjectInfo.h"
#include "../../include/QuestData.h"
#include "../../include/Script.h"
#include "../../include/ScriptHeaderData.h"
#include "../../include/TESChildCell.h"
#include "../../include/TESDataHandler.h"
#include "../../include/TESDescription.h"
#include "../../include/TESForm.h"
#include "../../include/TESIcon.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/TESScriptableForm.h"
#include "../../include/TESTexture.h"



// Condition-only declarations absent from the shared interfaces; no additional object data.
struct ConditionActorVATSVisibility : Actor
{
    double Actor_GetVATSTargetVisible(TESObjectREFR* target, float afAngle);
};
struct ConditionSky : Sky
{
    float GetCurrentWeatherPercent();
    bool IsSnowing();
};
struct ConditionCharacter : Character
{
    double GetClothingValue();
};
struct ConditionPlayerCharacter : PlayerCharacter
{
    bool IsMurderer();
    int GetField6dc();
    bool CheckCombatState(bool* searching);
    bool IsDisabledForConditions();
    bool TestConditionFlags(unsigned int mask);
    unsigned char GetConditionFlags();
    unsigned int GetFieldD68() const;
    unsigned char GetField();
    int GetActionObjectItemId();
};
struct ConditionQuest : TESQuest
{
    QuestData* GetQuestData();
};
struct ConditionFaction : TESFaction
{
    bool IsFlag20Set() const;
    bool IsFlag40Set();
    bool HasFactionFlag8() const;
};
struct ConditionBipedModelForm : TESBipedModelForm
{
    bool IsLoading();
};

// Support still needed by the legacy condition-function declarations.
#ifndef TESCONDITIONFUNCTIONS_CONDITIONFN_DEP_LAYOUT_SUPPORT_H
#define TESCONDITIONFUNCTIONS_CONDITIONFN_DEP_LAYOUT_SUPPORT_H

#include <stddef.h>
#define FNV_JOIN_IMPL(a, b) a##b
#define FNV_JOIN(a, b) FNV_JOIN_IMPL(a, b)
#define FNV_STATIC_ASSERT(condition) typedef char FNV_JOIN(fnv_static_assert_, __LINE__)[(condition) ? 1 : -1]
#ifdef _MSC_VER
#define FNV_ALIGN(n) __declspec(align(n))
#define FNV_FORCEINLINE __forceinline
typedef __int64 FNVInt64;
typedef unsigned __int64 FNVUInt64;
#else
#define FNV_ALIGN(n) __attribute__((aligned(n)))
#define FNV_FORCEINLINE inline __attribute__((always_inline))
typedef long long FNVInt64;
typedef unsigned long long FNVUInt64;
#endif
template <class Collection> class SettingT;
class FormFlagRecord;
class ActiveEffect;
class ActorMover;
class ActorPackageContext;
class ActorPackageData;
class ActorValueInfo;
class AlchemyItem;
class AnimData;
class AutoMemContext;
class BGSEntryPointFunctionData;
class BGSEntryPointFunctionDataActivateChoice;
class BGSEntryPointFunctionDataLeveledList;
class BGSEntryPointFunctionDataOneValue;
class BGSEntryPointFunctionDataTwoValue;
class BGSEntryPointPerkEntry;
class BGSListForm;
class BGSPerk;
class BGSPerkEntry;
class BSAudioListener;
class BSAudioSyncTimer;
class BSCacheDriveSystemUtility;
class RecursiveLock;
class BSDiscBootSystemUtility;
class BSExtraData;
class BSFaceGenKeyframe;
class BSFile;
class BSGameDataSystemUtility;
class BSSaveDataSystemUtility;
class BSSaveDataSystemUtility__SaveDataEntry;
class BSSaveDataOperationEntry;
class RecursiveSpinLock;
class BSSysInfoSystemUtility;
class BSThread;
class BipedAnim;
class ExpressionEvaluator;
class CachedValues;
class CachedValuesOwner;
class CombatGroupCollection;

class CombatController;
class CombatProcedure;
class TimeoutTimer;
class ContinuousBeamProjectile;
class DialogueTopicData;
class DialogueItem;
class DialogueResponse;
class ActorListEntry;

class PerkEntryPointData;
class ExpressionValue;
class ExtraContainerChanges;

class TESFileHeader;
class FormRecordHeader;
class TESFileGroup;
class ModifierPointerList;
class ReactionInfo;
class GameSettingCollection;
class GarbageCollector;
class HUDMainMenu;
class HUDMainMenu__MessageData;
class HUDMainMenu__QuestObjective;
class HUDMainMenu__RadiationUpdate;
class HUDMainMenu__SubtitleData;
class HUDMainMenu__XPUpdate;
class MemoryHeapStats;
class HotkeyWheelDisplay;
class IMemoryHeap;
class IMemoryManagerFile;
class INFO_LINK_ELEMENT;

class InventoryMenu;
class InventoryMenu__sPageState;

class ItemModMenu;
class CellDataNode;
class ListBox_ItemChange___;
class ListBox_PerkRankData___;
class ListBox_StatsMenu__StatusEffect___;
class ListBox_TESReputation___;
class ListBox_enum_ActorValue__Index_;
class ListBox_enum_MiscStatManager__MiscStatID_;
class ListBox_int_;
class ListBoxBase;
class ListBoxItem_ItemChange___;
class ListBoxItem_PerkRankData___;
class ListBoxItem_StatsMenu__StatusEffect___;
class ListBoxItem_TESReputation___;
class ListBoxItem_enum_ActorValue__Index_;
class ListBoxItem_enum_MiscStatManager__MiscStatID_;
class ListBoxItem_int_;
class LowProcess;
class MagicCaster;
class MagicEffectCollection;

class MemoryManager;
class MemoryPool;
class MemoryPool__FreePoolBlock;
class Menu;
class MessageMenu;
class MiddleLowProcess;
class Modifier;
class ActorValueModifierList;
class NavMeshInfo;
class NavMeshInfo_const;
class NiControllerSequence;
class NiMemObject;
class NiObject;
class NiObjectNET;
class NiProperty;
class NiRefObject;
class NiTimeController;
class OSGlobals;
class OSInputGlobals;
class OSSoundGlobals;
class TargetDoorController;
class PathingLocation;
class PerkData;
class PerkForm;

class QuestDialogueInfo;
class RepairMenu;
class TESResponseList;
class ScriptDefinition;
class ScriptFunctionInfo;
class ScriptLocalVariable;
class ScriptParameter;
class ScriptReferencedObject;

class ScriptRunner;
class ScriptVariableInfo;
class Setting;
class MagicEffectContext;
class SpellItem;
class StatsMenu;
class StatsMenu__HealingOption;
class StatsMenu__NamedEffectsList;
class StatsMenu__StatusEffect;
class StatsMenu__StatusEffectList;
class TESBitArrayFile;
class TESBoundObject;
class TESConditionItem;
class TESTopicInfoData;
class TESFile;
class TESGlobal;
class TESGrass;
class TESLandTexture;
class TESLevItem;


class QuestStage;
class RegionObjectEntry;
class TESReactionForm;
class TESRegionGrassObject;
class TESRegionObjectBase;
class TESResponse;
class TESSound;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
class TopicInfoData;
class Tile;
class Tile__Action;
class Tile__FloatAction;
class Tile__TileTemplate;
class TileMenu;
class TopicInfoArray;
class ValidBip01Names;
class ZeroOverheadHeap;
class _FILETIME;
class _RTL_CRITICAL_SECTION;
class _RTL_CRITICAL_SECTION___unnamed_type_Synchronization_;

class _WIN32_FIND_DATAA;
class bhkRagdollController;
class bhkRagdollPenetrationUtil;
class bool___cdecl__StatsMenu__HealingOption__;
class bool___cdecl__char__;
class bool___cdecl__const_char___char___unsigned_int___void___;
class bool___cdecl__unsigned_int__char___unsigned_int___void___;
class unsigned_int___cdecl__BSSoundHandle___void___unsigned_int__;
class void___cdecl___;
class void___cdecl__BSDiscBootSystemUtility__NOTIFICATION_TYPE_;
class void___cdecl__BSSaveDataSystemUtility__RESULT_;
class ScriptParameter;
class ScriptCallbackContext;
class CStringArgument;
#ifdef _MSC_VER
#define FNV_CDECL __cdecl
#else
#define FNV_CDECL
#endif
typedef bool(FNV_CDECL* FNVScriptExecuteFunction)(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*,
                                                  Script*, ScriptLocals*, double&, unsigned int&);
typedef bool(FNV_CDECL* FNVScriptCompileFunction)(const unsigned short, const ScriptParameter*, ScriptCallbackContext*,
                                                  CStringArgument*);
typedef bool(FNV_CDECL* FNVScriptConditionFunction)(TESObjectREFR*, void*, void*, double&);

  // API only; no allocation or layout claim.

typedef NiTPointerMap<unsigned int, TESFile*> TESFileThreadMap;
#ifdef _MSC_VER
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long* value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long* value);
#else
FNV_FORCEINLINE long InterlockedDecrement(volatile long* value)
{
    return __sync_sub_and_fetch(value, 1);
}
FNV_FORCEINLINE long InterlockedIncrement(volatile long* value)
{
    return __sync_add_and_fetch(value, 1);
}
#endif

typedef NiTListItem<void*> FNVPointerListItem;
typedef NiTListBase<NiTPointerAllocator<unsigned int>, void*> FNVPointerListBase;

#include "../../include/ActorValue.h"
typedef ActorValue::Index ActorValue__Index;

#endif

// fallout_shared/tesconditionfunctions.cpp: BGSQuestObjective, Script, IdleAnimationManager, TESQuest and more (272 functions)

#include "tesconditionfunctions_conditionfn_dep_ExtraDataList.h"
#include "tesconditionfunctions_conditionfn_MobileObject.h"
#include "tesconditionfunctions_conditionfn_low_Script.h"
// fallout_shared/tesconditionfunctions_conditionfn_class_faction.h: declares Node, TESAttributes, TESClass, TESReactionForm, Reaction and more
#ifndef CONDITIONFN_CLASS_FACTION_DECLARATIONS_H
#define CONDITIONFN_CLASS_FACTION_DECLARATIONS_H
// Separate, uncompiled candidates. Do not replace any accepted source body.
// Concrete component/member layouts use JIP PC facts; genuine method
// declarations and binding facts are independently established by JohnnyGuitar.
#include "tesconditionfunctions_conditionfn_dep_TESForm.h"
#include "tesconditionfunctions_conditionfn_dep_TESFullName.h"
#include "tesconditionfunctions_conditionfn_dep_TESDescription.h"
#include "tesconditionfunctions_conditionfn_dep_TESTexture.h"

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 396
FNV_STATIC_ASSERT(sizeof(BSSimpleList<TESForm*>) == 8);
#endif
#line 397


#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 399
FNV_STATIC_ASSERT(sizeof(TESAttributes) == 12);
#endif
#line 400


#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 402
FNV_STATIC_ASSERT(sizeof(TESClass) == 96);
#endif
#line 403
FNV_STATIC_ASSERT(offsetof(TESClass, data) == 68);


#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 406
FNV_STATIC_ASSERT(sizeof(TESReactionForm) == 16);
#endif
#line 407

class TESReputation;

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 410
FNV_STATIC_ASSERT(sizeof(TESFaction) == 76);
#endif
#line 411
FNV_STATIC_ASSERT(offsetof(TESFaction, data) == 52);

#endif

#include "tesconditionfunctions_conditionfn_dep_TESQuest.h"
#include "tesconditionfunctions_conditionfn_BGSQuestObjective.h"
#include "tesconditionfunctions_packet.h"
#include "tesconditionfunctions_conditionfn_dep_TESObjectREFR.h"

extern PlayerCharacter* g_thePlayer;

struct PlayerCharacterMovingStateView
{
    unsigned char padding[0x20c];
    unsigned char movingIntoNewSpace;
};


// Sets result to 1.0 when the reference is an actor that is essential, otherwise leaves it at 0.0, and returns true.
// @fnv 0x005a3980
// src: XBOX_RETAIL_PDB 0x005a3980
// pdb: Script::IsEssentialConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_IsEssentialConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference->IsActor())
    {
        Actor* actor = (Actor*)reference;
        if (actor->IsEssentialActor())
            afReturnValue = 1.0;
    }
    return true;
}

// Sets result to 1.0 if the player is moving into a new space, otherwise leaves it at 0.0, and returns true.
// @fnv 0x005a3a00
bool __cdecl IsPlayerEnteringSpaceConditionFunction(TESObjectREFR* reference, void* apUnused1, void* apUnused2,
                                                    double& result)
{
    result = 0.0;
    if (((PlayerCharacterMovingStateView*)g_thePlayer)->movingIntoNewSpace)
        result = 1.0;
    return true;
}

// @fnv 0x005a3c30
// src: XBOX_RETAIL_PDB 0x005a3c30
// pdb: Script::GetHitLocationConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_GetHitLocationConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* actor = (Actor*)apRefObject;
        if (reinterpret_cast<Actor*>(actor)->RefreshActorRuntimeData())
            afReturnValue = reinterpret_cast<Actor*>(actor)->RefreshActorRuntimeData()->location;
    }
    return true;
}

// @fnv 0x0059e300
ScriptLocals* TESQuest::GetScriptLocalData()
{
    return m_pScriptLocals;
}

// @fnv 0x005a5dc0
bool BGSQuestObjective::GetCompleted() const
{
    return (eState > _State::DISPLAYED) ? true : false;
}

// @fnv 0x005a5e70
bool BGSQuestObjective::GetDisplayed() const
{
    return eState & _State::DISPLAYED;
}

// @fnv 0x0059f770
// pdb: Script::GetPCIsSexConditionFunction | TESConditionFunctions.obj | debug, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script::GetPCIsSexConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    return IsSexConditionFunction((TESObjectREFR*)g_thePlayer, apParam1, apParam2, afReturnValue);
}

// @fnv 0x005a2270
bool TESFaction::GetPCAnEnemy() const
{
    return (data.iFlags & 16) ? true : false;
}

// Returns true if aeSkill equals any of the four tagSkills entries.
// @fnv 0x005a5f40
bool TESClass::IsTagSkill(ActorValue::Index aeSkill) const
{
    return data.m_aeTaggedSkills[0] == aeSkill || data.m_aeTaggedSkills[1] == aeSkill || data.m_aeTaggedSkills[2] == aeSkill || data.m_aeTaggedSkills[3] == aeSkill;
}

// @fnv 0x005a40d0
// pdb: Script::GetIsMovingConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: imode
bool __cdecl Script::GetActorSexConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        unsigned int mode = ((Actor*)apRefObject)->GetActorStateFlags() & 15;
        if (mode & 1)
            afReturnValue = 1.0;
        else if (mode & 2)
            afReturnValue = 2.0;
        else if (mode & 4)
            afReturnValue = 3.0;
        else if (mode & 8)
            afReturnValue = 4.0;
    }
    return true;
}

// @fnv 0x005a4520
bool MobileObject::GetShouldUseEmotionAnimation() const
{
    return bUseEmotion;
}


// @fnv 0x004fd380
// src: XBOX_PDB 0x004fd380
TESObjectREFR* Actor::EffectSetting_GetLight()
{
    return reinterpret_cast<TESObjectREFR*>(pDialogueItemTarget);
}

void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
struct Pos3
{
    float x, y, z;
};
struct VtblRef
{
    void* pad[0x1f4 / 4];
    Pos3*(__thiscall* GetPos)(void*);
};
struct ObjRef
{
    VtblRef* vtbl;
};
}

__declspec(thread) unsigned char g_bConsoleOutput[0x269];

// Reads the reference's position via its vtable and writes the X, Y or Z component into afReturnValue, logging it when console output is enabled.
// @fnv 0x0059c0c0
// src: XBOX_RETAIL_PDB 0x0059c0c0
// pdb: Script::GetPosConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iAxis, pos
bool __cdecl Script_GetPosConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iAxis = (int)apParam1;
    if (apRefObject)
    {
        Pos3 pos = *((ObjRef*)apRefObject)->vtbl->GetPos(apRefObject);
        switch (iAxis)
        {
        case 'X':
            afReturnValue = pos.x;
            break;
        case 'Y':
            afReturnValue = pos.y;
            break;
        case 'Z':
            afReturnValue = pos.z;
            break;
        }
        if (g_bConsoleOutput[0x268])
        {
            DebugLog("GetPos: %c >> %0.2f", iAxis, afReturnValue);
        }
    }
    return true;
}

void __cdecl DebugLog(char const*, ...);
extern const double DAT_0102f248;

struct AngleVec3
{
    float x;
    float y;
    float z;
};



__declspec(thread) extern unsigned char tls_pad_0059c170[0x268];
__declspec(thread) extern bool bConsoleOutput_0059c170;

// @fnv 0x0059c170
// src: XBOX_PDB 0x0059c170
// pdb: Script::GetAngleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iAxis, pos
bool __cdecl Script_GetAngleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iAxis = (int)apParam1;
    if (apRefObject)
    {
        AngleVec3 pos = *(AngleVec3*)((TESRecipe*)apRefObject)->GetData();
        switch (iAxis)
        {
        case 'X':
            afReturnValue = pos.x * DAT_0102f248;
            break;
        case 'Y':
            afReturnValue = pos.y * DAT_0102f248;
            break;
        case 'Z':
            afReturnValue = pos.z * DAT_0102f248;
            break;
        }
        if (bConsoleOutput_0059c170)
        {
            DebugLog("GetAngle: %c >> %0.2f", iAxis, afReturnValue);
        }
    }
    return true;
}

struct Twin_0084d030
{
    float GetStoredFloatValue();
};


void __cdecl DebugLog(const char*, ...);
extern Twin_0084d030 g_timeGlobal;
extern __declspec(thread) bool bEchoConsole;

// @fnv 0x0059c430
// src: XBOX_PDB 0x0059c430
// pdb: Script::GetSecondsPassedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pscript
bool __cdecl Script_GetSecondsPassedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Script* pscript = static_cast<Script*>(apParam1);
    if (pscript && pscript->GetHeader()->m_bQuest &&
        reinterpret_cast<TESObjectREFR*>(pscript)->GetScale() > 0.0)
    {
        afReturnValue = reinterpret_cast<TESObjectREFR*>(pscript)->GetScale();
    }
    else
    {
        afReturnValue = g_timeGlobal.GetStoredFloatValue();
    }
    if (bEchoConsole)
    {
        DebugLog("GetSecondsPassed >> %0.2f", afReturnValue);
    }
    return true;
}

const char* __cdecl ActorValue_GetActorValueScriptName(unsigned int);
void __cdecl DebugLog(const char*, ...);

struct ActorValueOwner_vtable
{
    virtual void vfn_0();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual float GetActorValueF(unsigned int);
};


__declspec(thread) extern unsigned char tls_pad[0x269];

// Reads an actor value from the reference (or its actor base if disabled) into result and logs it when the TLS flag is set; returns true.
// @fnv 0x0059c4f0
// src: XBOX_PDB 0x0059c4f0
// pdb: Script::GetActorValueConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor, iActorValueIndex
bool __cdecl Script_GetActorValueConditionFunction(TESObjectREFR* reference, void* uiAvCode, void* apParam2, double& afReturnValue)
{
    unsigned int avCode = (unsigned int)uiAvCode;
    Actor* actor = 0;
    if (reference && reference->IsActor())
    {
        actor = (Actor*)reference;
    }
    if (actor)
    {
        if (!actor->GetDisabled())
        {
            afReturnValue = ((ActorValueOwner_vtable*)((char*)actor + 0xa4))->GetActorValueF(avCode);
        }
        else
        {
            ActorValueOwner_vtable* pActorValueOwner = (ActorValueOwner_vtable*)((char*)actor->GetActorBase() + 0x100);
            afReturnValue = pActorValueOwner->GetActorValueF(avCode);
        }
        if (tls_pad[0x268])
        {
            DebugLog("GetActorValue: %s >> %0.2f", ActorValue_GetActorValueScriptName(avCode), afReturnValue);
        }
    }
    return true;
}

float __fastcall GetHealthPercentage(Actor* pActor);
void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
__declspec(thread) unsigned char tls_padding[0x268];
__declspec(thread) bool bVerboseMode;
}

// If the reference is an Actor, stores its health percentage in afReturnValue and logs it when verbose mode is on; always returns true.
// @fnv 0x0059c7e0
// src: XBOX_PDB 0x0059c7e0
// pdb: Script::GetHealthPercentageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor
bool __cdecl Script_GetHealthPercentageConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pActor = (Actor*)apRefObject;
    }
    if (pActor)
    {
        afReturnValue = GetHealthPercentage(pActor);
        if (bVerboseMode)
        {
            DebugLog("GetHealthPercentage >> %0.2f", afReturnValue);
        }
    }
    return true;
}

// pdb: class Calendar, size 0x1c (here 0x1), 7 members
class Calendar
{
  public:
    float GetGameTime();
};
extern Calendar g_calendar;
void __cdecl DebugLog(char const*, ...);

struct TLSData_0059c8e0
{
    unsigned char pad[0x268];
    bool consoleEcho;
};

__declspec(thread) TLSData_0059c8e0 g_tlsData_0059c8e0;

// Stores the calendar's current time into afReturnValue, logs it when console echo is enabled, and returns true.
// @fnv 0x0059c8e0
// src: XBOX_PDB 0x0059c8e0
// pdb: Script::GetCurrentTimeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetCurrentTimeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = g_calendar.GetGameTime();
    if (g_tlsData_0059c8e0.consoleEcho)
    {
        DebugLog("GetCurrentTime >> %0.2f", afReturnValue);
    }
    return true;
}

// pdb: class CFilter, size 0x4, 1 members
struct CFilter
{
    bool QLinkedGroup();
    void SetLinkedGroup(bool);
    bool QNoCollision();
    void SetCollisionDisabled(bool);
    bool QMoppScaled();
    void SetMoppScaled(bool);
    bool QBipLayer();
    int GetLayer();
    void SetLayer(int);
    int GetBipedPart();
    unsigned int GetPart();
    void SetPart(unsigned int);
    unsigned int GetGroup();
    void SetGroup(unsigned int);
    void Init(int, unsigned int, int);
    void MakeSubShapeFilter();
    void GetViewerStrings(void*);
    void __dflt_ctor_closure();
    unsigned int iFilter;
};
typedef char _sizecheck_CFilter[sizeof(CFilter) == 4 ? 1 : -1];
struct FUN_0059ce80_shell : public CFilter
{
    void CFilter_SetGroup(unsigned int);
};

// Clears the high 16 bits of iFilter and stores aiGroup shifted into them.
// @fnv 0x0059ce80
// src: XBOX_PDB 0x0059ce80
void FUN_0059ce80_shell::CFilter_SetGroup(unsigned int aiGroup)
{
    iFilter &= 0xFFFF;
    iFilter |= (aiGroup << 16);
}

struct hkVector4;
struct hkpAllRayHitCollector;
struct hkpClosestRayHitCollector;
struct hkpPhantom;
struct hkpRigidBody;
struct blob1
{
    char b[1];
};
struct blob4
{
    char b[4];
};
struct WorldRayCastInput
{
    char m_vFrom[16];
    char m_vTo[16];
    char m_bEnableShapeCollectionFilter[1];
    char _pad_21[3];
    unsigned int m_uiFilterInfo;
    char _pad_28[8];
};
typedef char _sizecheck_hkpWorldRayCastInput[sizeof(WorldRayCastInput) == 48 ? 1 : -1];
struct RayCastHitResult
{
    struct blob1 DidHit();
    void reset();
    char m_vHitNormal[16];
    float m_fHitFraction;
    int m_iExtraInfo;
    char m_auiShapeKeys[8];
};
typedef char _sizecheck_hkpShapeRayCastCollectorOutput[sizeof(RayCastHitResult) == 32 ? 1 : -1];
struct ShapeRayCastOutput : public RayCastHitResult
{
    void changeLevel(int);
    void setKey(unsigned int);
    void reset();
    void _reset();
    char m_uiShapeKeys[32];
    int m_uiShapeKeyIndex;
    char _pad_44[12];
};
typedef char _sizecheck_hkpShapeRayCastOutput[sizeof(ShapeRayCastOutput) == 80 ? 1 : -1];
struct WorldRayCastOutput : public ShapeRayCastOutput
{
    struct blob1 DidHit();
    void reset();
    void* m_pRootCollidable;
    char _pad_54[12];
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 886
typedef char _sizecheck_hkpWorldRayCastOutput[sizeof(WorldRayCastOutput) == 96 ? 1 : -1];
#endif
#line 887
struct BhkPickData : public WorldRayCastInput, public WorldRayCastOutput
{
    hkpRigidBody* GethkRigidBody();
    hkpPhantom* GethkPhantom();
    void CalcHitPoint(hkVector4*);
    void CalcHitPoint(NiPoint3*);
    NiAVObject* GetNiAVObject();
    void GetFrom(NiPoint3*);
    void GetTo(NiPoint3*);
    void* GethkFrom();
    void* GethkTo();
    void SetFrom(void*);
    void SetTo(void*);
    void SetFilter(struct blob4);
    struct blob4 GetFilter();
    void GetLength(NiPoint3*);
    void* GethkLength();
    void SetLength(void*);
    bool QLength();
    void SetClosestCollector(hkpClosestRayHitCollector*);
    hkpClosestRayHitCollector* GetClosestCollector();
    void SetAllCollector(hkpAllRayHitCollector*);
    hkpAllRayHitCollector* GetAllCollector();
    void SetAabbCache(char*);
    char* GetAabbCache();
    bool GetPickFailed();
    void CalcTo();
    char m_kCollisionFilter[16];
    char* m_pAabbCache;
    hkpClosestRayHitCollector* m_pClosestCollector;
    hkpAllRayHitCollector* m_pAllCollector;
    bool m_bPickFailed;
    char _pad_ad[3];
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 921
typedef char _sizecheck_bhkPickData[sizeof(BhkPickData) == 176 ? 1 : -1];
#endif
#line 922
struct FUN_0059ceb0_shell : public BhkPickData
{
    void bhkPickData_SetClosestCollector(hkpClosestRayHitCollector*);
};

// Stores apCollector as the closest-hit collector and clears the all-hit collector pointer.
// @fnv 0x0059ceb0
// src: XBOX_PDB 0x0059ceb0
void FUN_0059ceb0_shell::bhkPickData_SetClosestCollector(hkpClosestRayHitCollector* apCollector)
{
    m_pClosestCollector = apCollector;
    m_pAllCollector = 0;
}

void __fastcall hkpClosestRayHitCollector_dtor(void* this_ptr);

// @fnv 0x0059cee0
// src: XBOX_DEBUG_PDB 0x0059cee0
// pdb: SpecificItemCollector::~SpecificItemCollector | TESConditionFunctions.obj | debug, call graph, high
void __fastcall SpecificItemCollector_dtor(void* this_ptr)
{
    hkpClosestRayHitCollector_dtor(this_ptr);
}

extern int DAT_01034ec4;
void __fastcall SetVirtualTable_004a3ae0(void*);

// @fnv 0x0059cf00
// src: XBOX_DEBUG_PDB 0x0059cf00
// pdb: hkpClosestRayHitCollector::~hkpClosestRayHitCollector | TESConditionFunctions.obj | debug, call graph (shared callers), high
void __fastcall hkpClosestRayHitCollector_dtor(void** pThis)
{
    *pThis = &DAT_01034ec4;
    SetVirtualTable_004a3ae0(pThis);
}

void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
struct VCallRef
{
    bool(__thiscall** vtable)(void*);
};
struct VCallActor
{
    bool(__thiscall** vtable)(void*, bool);
};
__declspec(thread) char tls_pad[0x268];
__declspec(thread) bool bConsoleEcho;
}

// Sets afReturnValue to 1.0 if apRefObject is an Actor whose vtable call at 0x22c returns true, else 0.0, and logs it when console echo is on.
// @fnv 0x0059d840
// src: XBOX_PDB 0x0059d840
// pdb: Script::GetDeadConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetDeadConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && ((VCallRef*)apRefObject)->vtable[0x100 / 4](apRefObject))
    {
        pactor = (Actor*)apRefObject;
    }
    if (pactor)
    {
        if (((VCallActor*)pactor)->vtable[0x22c / 4](pactor, true))
        {
            afReturnValue = 1.0;
        }
    }
    if (bConsoleEcho)
    {
        DebugLog("GetDead >> %0.2f", afReturnValue);
    }
    return true;
}

void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern unsigned char g_bConditionTlsPad[0x268];
__declspec(thread) extern bool g_bConditionConsoleEcho;

// Accumulates a score from the actor's state via a virtual call and logs it when console echo is enabled; always returns true.
// @fnv 0x0059dc90
// src: XBOX_PDB 0x0059dc90
// pdb: Script::GetSleepingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetSleepingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    if (pactor)
    {
        switch ((*(unsigned int(__thiscall**)(Actor*))(*(unsigned int*)pactor + 0x214))(pactor))
        {
        case 10:
            afReturnValue += 1.0;
        case 9:
            afReturnValue += 1.0;
        case 7:
        case 8:
            afReturnValue += 1.0;
        case 6:
            afReturnValue += 1.0;
        }
    }
    if (g_bConditionConsoleEcho)
        DebugLog("GetSleeping >> %0.2f", afReturnValue);
    return true;
}

void __cdecl DebugLog(const char*, ...);
struct SitTls
{
    char pad[0x268];
    unsigned char flag;
};
__declspec(thread) SitTls g_sitTls;
struct SitRef
{
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void a61();
    virtual void a62();
    virtual void a63();
    virtual bool IsActor();
};
struct SitActor
{
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void b44();
    virtual void b45();
    virtual void b46();
    virtual void b47();
    virtual void b48();
    virtual void b49();
    virtual void b50();
    virtual void b51();
    virtual void b52();
    virtual void b53();
    virtual void b54();
    virtual void b55();
    virtual void b56();
    virtual void b57();
    virtual void b58();
    virtual void b59();
    virtual void b60();
    virtual void b61();
    virtual void b62();
    virtual void b63();
    virtual void b64();
    virtual void b65();
    virtual void b66();
    virtual void b67();
    virtual void b68();
    virtual void b69();
    virtual void b70();
    virtual void b71();
    virtual void b72();
    virtual void b73();
    virtual void b74();
    virtual void b75();
    virtual void b76();
    virtual void b77();
    virtual void b78();
    virtual void b79();
    virtual void b80();
    virtual void b81();
    virtual void b82();
    virtual void b83();
    virtual void b84();
    virtual void b85();
    virtual void b86();
    virtual void b87();
    virtual void b88();
    virtual void b89();
    virtual void b90();
    virtual void b91();
    virtual void b92();
    virtual void b93();
    virtual void b94();
    virtual void b95();
    virtual void b96();
    virtual void b97();
    virtual void b98();
    virtual void b99();
    virtual void b100();
    virtual void b101();
    virtual void b102();
    virtual void b103();
    virtual void b104();
    virtual void b105();
    virtual void b106();
    virtual void b107();
    virtual void b108();
    virtual void b109();
    virtual void b110();
    virtual void b111();
    virtual void b112();
    virtual void b113();
    virtual void b114();
    virtual void b115();
    virtual void b116();
    virtual void b117();
    virtual void b118();
    virtual void b119();
    virtual void b120();
    virtual void b121();
    virtual void b122();
    virtual void b123();
    virtual void b124();
    virtual void b125();
    virtual void b126();
    virtual void b127();
    virtual void b128();
    virtual void b129();
    virtual void b130();
    virtual void b131();
    virtual void b132();
    virtual unsigned int GetActorStateFlags();
};
// @fnv 0x0059dd90
// src: XBOX_PDB 0x0059dd90
// pdb: Script::GetSittingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetSittingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    SitActor* pactor = 0;
    if (apRefObject && ((SitRef*)apRefObject)->IsActor())
        pactor = (SitActor*)apRefObject;
    if (pactor)
    {
        switch (pactor->GetActorStateFlags())
        {
        case 5:
            afReturnValue += 1.0;
        case 4:
            afReturnValue += 1.0;
        case 2:
        case 3:
            afReturnValue += 1.0;
        case 1:
            afReturnValue += 1.0;
        }
    }
    if (g_sitTls.flag)
        DebugLog("GetSitting >> %0.2f", afReturnValue);
    return true;
}

void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern bool bEcho;



struct VTable_100
{
    virtual void vfn_000();
    virtual void vfn_001();
    virtual void vfn_002();
    virtual void vfn_003();
    virtual void vfn_004();
    virtual void vfn_005();
    virtual void vfn_006();
    virtual void vfn_007();
    virtual void vfn_008();
    virtual void vfn_009();
    virtual void vfn_010();
    virtual void vfn_011();
    virtual void vfn_012();
    virtual void vfn_013();
    virtual void vfn_014();
    virtual void vfn_015();
    virtual void vfn_016();
    virtual void vfn_017();
    virtual void vfn_018();
    virtual void vfn_019();
    virtual void vfn_020();
    virtual void vfn_021();
    virtual void vfn_022();
    virtual void vfn_023();
    virtual void vfn_024();
    virtual void vfn_025();
    virtual void vfn_026();
    virtual void vfn_027();
    virtual void vfn_028();
    virtual void vfn_029();
    virtual void vfn_030();
    virtual void vfn_031();
    virtual void vfn_032();
    virtual void vfn_033();
    virtual void vfn_034();
    virtual void vfn_035();
    virtual void vfn_036();
    virtual void vfn_037();
    virtual void vfn_038();
    virtual void vfn_039();
    virtual void vfn_040();
    virtual void vfn_041();
    virtual void vfn_042();
    virtual void vfn_043();
    virtual void vfn_044();
    virtual void vfn_045();
    virtual void vfn_046();
    virtual void vfn_047();
    virtual void vfn_048();
    virtual void vfn_049();
    virtual void vfn_050();
    virtual void vfn_051();
    virtual void vfn_052();
    virtual void vfn_053();
    virtual void vfn_054();
    virtual void vfn_055();
    virtual void vfn_056();
    virtual void vfn_057();
    virtual void vfn_058();
    virtual void vfn_059();
    virtual void vfn_060();
    virtual void vfn_061();
    virtual void vfn_062();
    virtual void vfn_063();
    virtual bool IsActor();
};

struct VTable_4C4
{
    virtual void vfn_000();
    virtual void vfn_001();
    virtual void vfn_002();
    virtual void vfn_003();
    virtual void vfn_004();
    virtual void vfn_005();
    virtual void vfn_006();
    virtual void vfn_007();
    virtual void vfn_008();
    virtual void vfn_009();
    virtual void vfn_010();
    virtual void vfn_011();
    virtual void vfn_012();
    virtual void vfn_013();
    virtual void vfn_014();
    virtual void vfn_015();
    virtual void vfn_016();
    virtual void vfn_017();
    virtual void vfn_018();
    virtual void vfn_019();
    virtual void vfn_020();
    virtual void vfn_021();
    virtual void vfn_022();
    virtual void vfn_023();
    virtual void vfn_024();
    virtual void vfn_025();
    virtual void vfn_026();
    virtual void vfn_027();
    virtual void vfn_028();
    virtual void vfn_029();
    virtual void vfn_030();
    virtual void vfn_031();
    virtual void vfn_032();
    virtual void vfn_033();
    virtual void vfn_034();
    virtual void vfn_035();
    virtual void vfn_036();
    virtual void vfn_037();
    virtual void vfn_038();
    virtual void vfn_039();
    virtual void vfn_040();
    virtual void vfn_041();
    virtual void vfn_042();
    virtual void vfn_043();
    virtual void vfn_044();
    virtual void vfn_045();
    virtual void vfn_046();
    virtual void vfn_047();
    virtual void vfn_048();
    virtual void vfn_049();
    virtual void vfn_050();
    virtual void vfn_051();
    virtual void vfn_052();
    virtual void vfn_053();
    virtual void vfn_054();
    virtual void vfn_055();
    virtual void vfn_056();
    virtual void vfn_057();
    virtual void vfn_058();
    virtual void vfn_059();
    virtual void vfn_060();
    virtual void vfn_061();
    virtual void vfn_062();
    virtual void vfn_063();
    virtual void vfn_064();
    virtual void vfn_065();
    virtual void vfn_066();
    virtual void vfn_067();
    virtual void vfn_068();
    virtual void vfn_069();
    virtual void vfn_070();
    virtual void vfn_071();
    virtual void vfn_072();
    virtual void vfn_073();
    virtual void vfn_074();
    virtual void vfn_075();
    virtual void vfn_076();
    virtual void vfn_077();
    virtual void vfn_078();
    virtual void vfn_079();
    virtual void vfn_080();
    virtual void vfn_081();
    virtual void vfn_082();
    virtual void vfn_083();
    virtual void vfn_084();
    virtual void vfn_085();
    virtual void vfn_086();
    virtual void vfn_087();
    virtual void vfn_088();
    virtual void vfn_089();
    virtual void vfn_090();
    virtual void vfn_091();
    virtual void vfn_092();
    virtual void vfn_093();
    virtual void vfn_094();
    virtual void vfn_095();
    virtual void vfn_096();
    virtual void vfn_097();
    virtual void vfn_098();
    virtual void vfn_099();
    virtual void vfn_100();
    virtual void vfn_101();
    virtual void vfn_102();
    virtual void vfn_103();
    virtual void vfn_104();
    virtual void vfn_105();
    virtual void vfn_106();
    virtual void vfn_107();
    virtual void vfn_108();
    virtual void vfn_109();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119();
    virtual void vfn_120();
    virtual void vfn_121();
    virtual void vfn_122();
    virtual void vfn_123();
    virtual void vfn_124();
    virtual void vfn_125();
    virtual void vfn_126();
    virtual void vfn_127();
    virtual void vfn_128();
    virtual void vfn_129();
    virtual void vfn_130();
    virtual void vfn_131();
    virtual void vfn_132();
    virtual void vfn_133();
    virtual void vfn_134();
    virtual void vfn_135();
    virtual void vfn_136();
    virtual void vfn_137();
    virtual void vfn_138();
    virtual void vfn_139();
    virtual void vfn_140();
    virtual void vfn_141();
    virtual void vfn_142();
    virtual void vfn_143();
    virtual void vfn_144();
    virtual void vfn_145();
    virtual void vfn_146();
    virtual void vfn_147();
    virtual void vfn_148();
    virtual void vfn_149();
    virtual void vfn_150();
    virtual void vfn_151();
    virtual void vfn_152();
    virtual void vfn_153();
    virtual void vfn_154();
    virtual void vfn_155();
    virtual void vfn_156();
    virtual void vfn_157();
    virtual void vfn_158();
    virtual void vfn_159();
    virtual void vfn_160();
    virtual void vfn_161();
    virtual void vfn_162();
    virtual void vfn_163();
    virtual void vfn_164();
    virtual void vfn_165();
    virtual void vfn_166();
    virtual void vfn_167();
    virtual void vfn_168();
    virtual void vfn_169();
    virtual void vfn_170();
    virtual void vfn_171();
    virtual void vfn_172();
    virtual void vfn_173();
    virtual void vfn_174();
    virtual void vfn_175();
    virtual void vfn_176();
    virtual void vfn_177();
    virtual void vfn_178();
    virtual void vfn_179();
    virtual void vfn_180();
    virtual void vfn_181();
    virtual void vfn_182();
    virtual void vfn_183();
    virtual void vfn_184();
    virtual void vfn_185();
    virtual void vfn_186();
    virtual void vfn_187();
    virtual void vfn_188();
    virtual void vfn_189();
    virtual void vfn_190();
    virtual void vfn_191();
    virtual void vfn_192();
    virtual void vfn_193();
    virtual void vfn_194();
    virtual void vfn_195();
    virtual void vfn_196();
    virtual void vfn_197();
    virtual void vfn_198();
    virtual void vfn_199();
    virtual void vfn_200();
    virtual void vfn_201();
    virtual void vfn_202();
    virtual void vfn_203();
    virtual void vfn_204();
    virtual void vfn_205();
    virtual void vfn_206();
    virtual void vfn_207();
    virtual void vfn_208();
    virtual void vfn_209();
    virtual void vfn_210();
    virtual void vfn_211();
    virtual void vfn_212();
    virtual void vfn_213();
    virtual void vfn_214();
    virtual void vfn_215();
    virtual void vfn_216();
    virtual void vfn_217();
    virtual void vfn_218();
    virtual void vfn_219();
    virtual void vfn_220();
    virtual void vfn_221();
    virtual void vfn_222();
    virtual void vfn_223();
    virtual void vfn_224();
    virtual void vfn_225();
    virtual void vfn_226();
    virtual void vfn_227();
    virtual void vfn_228();
    virtual void vfn_229();
    virtual void vfn_230();
    virtual void vfn_231();
    virtual void vfn_232();
    virtual void vfn_233();
    virtual void vfn_234();
    virtual void vfn_235();
    virtual void vfn_236();
    virtual void vfn_237();
    virtual void vfn_238();
    virtual void vfn_239();
    virtual void vfn_240();
    virtual void vfn_241();
    virtual void vfn_242();
    virtual void vfn_243();
    virtual void vfn_244();
    virtual void vfn_245();
    virtual void vfn_246();
    virtual void vfn_247();
    virtual void vfn_248();
    virtual void vfn_249();
    virtual void vfn_250();
    virtual void vfn_251();
    virtual void vfn_252();
    virtual void vfn_253();
    virtual void vfn_254();
    virtual void vfn_255();
    virtual void vfn_256();
    virtual void vfn_257();
    virtual void vfn_258();
    virtual void vfn_259();
    virtual void vfn_260();
    virtual void vfn_261();
    virtual void vfn_262();
    virtual void vfn_263();
    virtual void vfn_264();
    virtual void vfn_265();
    virtual void vfn_266();
    virtual void vfn_267();
    virtual void vfn_268();
    virtual void vfn_269();
    virtual void vfn_270();
    virtual void vfn_271();
    virtual void vfn_272();
    virtual void vfn_273();
    virtual void vfn_274();
    virtual void vfn_275();
    virtual void vfn_276();
    virtual void vfn_277();
    virtual void vfn_278();
    virtual void vfn_279();
    virtual void vfn_280();
    virtual void vfn_281();
    virtual void vfn_282();
    virtual void vfn_283();
    virtual void vfn_284();
    virtual void vfn_285();
    virtual void vfn_286();
    virtual void vfn_287();
    virtual void vfn_288();
    virtual void vfn_289();
    virtual void vfn_290();
    virtual void vfn_291();
    virtual void vfn_292();
    virtual void vfn_293();
    virtual void vfn_294();
    virtual void vfn_295();
    virtual void vfn_296();
    virtual void vfn_297();
    virtual void vfn_298();
    virtual void vfn_299();
    virtual void vfn_300();
    virtual void vfn_301();
    virtual void vfn_302();
    virtual void vfn_303();
    virtual void vfn_304();
    virtual unsigned int GetFurnitureMarkerID();
};

// If apRefObject is an actor, stores its furniture marker ID into afReturnValue, logs it when bEcho is set, and returns true.
// @fnv 0x0059de90
// src: XBOX_PDB 0x0059de90
// pdb: Script::GetFurnitureMarkerIDConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetFurnitureMarkerIDConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TES* pactor = 0;
    if (apRefObject && ((VTable_100*)apRefObject)->IsActor())
        pactor = (TES*)apRefObject;
    if (pactor)
        afReturnValue = ((VTable_4C4*)pactor->GetLogDate())->GetFurnitureMarkerID();
    if (bEcho)
        DebugLog("GetFurnitureMarkerID >> %0.2f", afReturnValue);
    return true;
}

namespace fnv_0059df40 {
void __cdecl DebugLog(char const*, ...);



struct VTable0x4c8
{
    void* pad[0x4c8 / 4];
    void*(__thiscall* fn4c8)(void*);
};

__declspec(thread) unsigned char tls_pad[0x268];
__declspec(thread) bool tls_bEcho;

// @fnv 0x0059df40
// src: XBOX_PDB 0x0059df40
// pdb: Script::IsCurrentFurnitureRefConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsCurrentFurnitureRefConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = (Actor*)apRefObject;
    }
    if (pactor)
    {
        Sky* p = reinterpret_cast<Sky*>(((TES*)pactor)->GetLogDate());
        if ((*(VTable0x4c8**)p)->fn4c8(p) == apParam1)
        {
            afReturnValue = 1.0;
        }
    }
    if (tls_bEcho)
    {
        DebugLog("IsCurrentFurnitureRef>> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059df40

namespace fnv_0059dfe0 {





#include "../../include/BSSimpleList.h"

int __fastcall _FNV_GetFormType(TESForm*);
void __cdecl DebugLog(char const*, ...);

__declspec(thread) extern char g_bConsoleOutput_pad[0x268];
__declspec(thread) extern bool g_bConsoleOutput_flag;



// @fnv 0x0059dfe0
// src: XBOX_PDB 0x0059dfe0
// pdb: Script::IsCurrentFurnitureObjConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pform, pref, plistform
bool __cdecl Script_IsCurrentFurnitureObjConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESForm* pform;
    Actor* pactor;

    afReturnValue = 0.0;
    pactor = 0;
    if (apRefObject && ((TESForm*)apRefObject)->IsActor())
    {
        pactor = (Actor*)apRefObject;
    }
    pform = (TESForm*)apParam1;
    if (pactor && pform)
    {
        TESObject* pref = reinterpret_cast<TESObject*>(reinterpret_cast<const BaseProcess*>(((TES*)pactor)->GetLogDate())->GetFurnitureReference());
        if (pref)
        {
            if (_FNV_GetFormType(pform) == 0x27)
            {
                if (pref->GetNext() == apParam1)
                {
                    afReturnValue = 1.0;
                }
            }
            else if (_FNV_GetFormType(pform) == 0x55)
            {
                Script* plistform = (Script*)pform;
                if (((BSSimpleList<Actor*>*)plistform->GetHeader())->IsInList((Actor*)pref->GetNext()))
                {
                    afReturnValue = 1.0;
                }
            }
        }
    }
    if (g_bConsoleOutput_flag)
    {
        DebugLog("IsCurrentFurnitureObj>> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059dfe0

void __cdecl DebugLog(char const*, ...);



struct TLSData_0059e0f0
{
    char pad[0x268];
    bool bConsoleOutput;
};

__declspec(thread) TLSData_0059e0f0 g_tlsData_0059e0f0;

// @fnv 0x0059e0f0
// src: EXE 0x0059e0f0
// pdb: Script::GetTalkedToPCConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor
bool __cdecl Cmd_Shared_Eval_59e0f0(TESObjectREFR* apRefObject, TESObjectREFR* apParam1, void* apParam2,
                          double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* pActor = 0;
    if (apRefObject)
    {
        if (apRefObject->IsActor())
            pActor = apRefObject;
        else
            pActor = 0;
    }
    else
    {
        pActor = apParam1;
    }

    if (pActor && pActor->Unk_26())
    {
        afReturnValue = 1.0;
    }

    if (g_tlsData_0059e0f0.bConsoleOutput)
    {
        DebugLog("GetTalkedToPC >> %0.2f", afReturnValue);
    }

    return true;
}

namespace fnv_0059e390 {
void __cdecl DebugLog(const char*, ...);



__declspec(thread) extern char tls_pad[0x268];
__declspec(thread) extern bool bConsoleEcho;

// Sets afReturnValue to 1.0 if apParam1 is a completed TESQuest, otherwise 0.0, logs it when console echo is on, and returns true.
// @fnv 0x0059e390
// src: XBOX_PDB 0x0059e390
// pdb: Script::GetQuestCompletedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pQuest
bool __cdecl Script_GetQuestCompletedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESQuest* pQuest = apParam1 ? static_cast<TESQuest*>(apParam1) : 0;
    if (pQuest && pQuest->GetCompleted())
    {
        afReturnValue = 1.0;
    }
    if ((&bConsoleEcho)[0])
    {
        DebugLog("GetQuestCompleted >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059e390





// @fnv 0x0059e400
// pdb: TESQuest::GetCompleted | TESConditionFunctions.obj | debug, upstream name already matches, high
bool TESQuest::GetCompleted()
{
    return (static_cast<ConditionQuest*>(this)->GetQuestData()->m_ucEntryType & 2) != 0;
}

void __cdecl DebugLog(const char*, ...);

namespace TESQuestNamespace {

}

struct TLSData
{
    unsigned char pad[0x268];
    bool bConsoleEcho;
};

extern __declspec(thread) TLSData g_tlsData;

// Sets afReturnValue to the quest's stage (or 0 if no quest), logs it when console echo is on, and returns true.
// @fnv 0x0059e420
// src: XBOX_RETAIL_PDB 0x0059e420
// pdb: Script::GetStageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pQuest
bool __cdecl Script_GetStageConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (TESQuest* pQuest = apParam1 ? static_cast<TESQuest*>(apParam1) : 0)
    {
        afReturnValue = reinterpret_cast<TESQuest*>(pQuest)->GetStageMask();
    }
    if (g_tlsData.bConsoleEcho)
    {
        DebugLog("GetStage >> %0.2f", afReturnValue);
    }
    return true;
}

namespace fnv_0059e8e0 {


void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern char g_tlspad[0x268];
__declspec(thread) extern bool g_consoleEcho;

// Writes 1.0 or 0.0 to result depending on whether Sky::GetInstance()->IsRaining() is true, logs it when console echo is on, and returns true.
// @fnv 0x0059e8e0
// src: XBOX_RETAIL_PDB 0x0059e8e0 (was EXE)
// pdb: Script::GetIsRainingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pSky
bool __cdecl Script_GetIsRainingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Sky* pWeatherSky = Sky::GetInstance();
    afReturnValue = pWeatherSky->IsRaining() ? 1.0f : 0.0f;
    if (g_consoleEcho)
        DebugLog("GetIsRaining >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059e8e0

int __fastcall _FNV_GetFormType(void*);
void __cdecl DebugLog(const char*, ...);



__declspec(thread) extern char tls_pad_0059f0c0[0x268];
__declspec(thread) extern bool tls_bEchoConsole;

// Sets the return value to 1.0 if the reference (or apParam2 if it is a reference) is in the world space given by apParam1, and logs the result.
// @fnv 0x0059f0c0
// src: XBOX_PDB 0x0059f0c0
// pdb: Script::GetInWorldspaceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pworld, pref
bool __cdecl Script_GetInWorldspaceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;

    TESWorldSpace* pworld = 0;
    if (apParam1 != 0 && _FNV_GetFormType(apParam1) == 0x41)
    {
        pworld = static_cast<TESWorldSpace*>(apParam1);
    }

    TESObjectREFR* pref = 0;
    if (apParam2 != 0)
    {
        switch (_FNV_GetFormType(apParam2))
        {
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x69:
            pref = static_cast<TESObjectREFR*>(apParam2);
            break;
        }
    }

    if (pref == 0)
    {
        pref = apRefObject;
    }

    if (pworld != 0 && static_cast<TESObjectREFR*>(pref)->GetParentWorldSpace() == pworld)
    {
        *afReturnValue = 1.0;
    }

    if (tls_bEchoConsole)
    {
        DebugLog("GetInWorldspace >> %0.2f", *afReturnValue);
    }

    return true;
}

namespace fnv_0059f3c0 {
int __fastcall _FNV_GetFormType(void* form);
void __cdecl DebugLog(char const* format, ...);
__declspec(thread) extern bool bConsoleOutput;



// Sets afReturnValue to 1.0 when apRefObject's next form is an actor base whose sex matches apParam1, logs the result, and returns true.
// @fnv 0x0059f3c0
// src: XBOX_PDB 0x0059f3c0
// pdb: Script::GetIsSexConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc
bool __cdecl Script_GetIsSexConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESActorBase* pnpc = 0;
    if (apRefObject && (_FNV_GetFormType)(reinterpret_cast<TESObject*>(apRefObject)->GetNext()) == 0x2a)
    {
        pnpc = reinterpret_cast<TESActorBase*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());
    }
    if (pnpc && pnpc->GetSex() == reinterpret_cast<int>(apParam1))
    {
        afReturnValue = 1.0;
    }
    if ((&bConsoleOutput)[0x268])
    {
        DebugLog("GetIsSex >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059f3c0

extern TESObjectREFR* DAT_011cab10;
extern TESBoundObject* DAT_011cab0c;
TESBoundObject* __fastcall ExtraDataList_GetLevCreaOriginalBase(ExtraDataList*);
void __cdecl DebugLog(char const*, ...);



struct TLSData_0059f7b0
{
    char pad[0x268];
    bool bConsoleOutput;
};
__declspec(thread) extern TLSData_0059f7b0 tls_0059f7b0;

// Sets afReturnValue to 1.0 if the reference's bound object matches apParam1, otherwise 0.0, and logs the result when console output is enabled.
// @fnv 0x0059f7b0
// src: XBOX_PDB 0x0059f7b0
// pdb: Script::GetIsIDConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pobject, pcompobj
bool __cdecl Script_GetIsIDConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESBoundObject* pobject = 0;
    if (apParam1 && static_cast<TESForm*>(apParam1)->IsActor_InEditor())
    {
        pobject = static_cast<TESBoundObject*>(apParam1);
    }
    if (apRefObject && pobject)
    {
        TESBoundObject* pcompobj = 0;
        if (apRefObject == DAT_011cab10)
        {
            pcompobj = DAT_011cab0c;
        }
        else
        {
            pcompobj = ExtraDataList_GetLevCreaOriginalBase(apRefObject->GetExtraData());
            if (!pcompobj)
            {
                pcompobj = reinterpret_cast<TESBoundObject*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());
            }
            DAT_011cab10 = apRefObject;
            DAT_011cab0c = pcompobj;
        }
        if (pcompobj == pobject)
        {
            afReturnValue = 1.0;
        }
    }
    if (tls_0059f7b0.bConsoleOutput)
    {
        DebugLog("GetIsID >> %0.2f", afReturnValue);
    }
    return true;
}

void __cdecl DebugLog(const char* fmt, ...);

struct TESObjectREFR_VTable_0059f940
{
    void* pad[0x1a0 / 4];
    bool(__thiscall* IsChild)(void*, bool);
};

struct TESObjectREFR_View_0059f940
{
    TESObjectREFR_VTable_0059f940* vtable;
};

__declspec(thread) extern unsigned char tls_pad_0059f940[0x269];

// Sets afReturnValue to 1.0 if apRefObject's vtable IsChild returns true, otherwise 0.0, logs it when TLS flag is set, and returns true.
// @fnv 0x0059f940
// src: XBOX_RETAIL_PDB 0x0059f940 (was EXE)
// pdb: Script::GetIsChildConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetIsChildConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject != 0)
    {
        if (((TESObjectREFR_View_0059f940*)apRefObject)->vtable->IsChild(apRefObject, false))
        {
            afReturnValue = 1.0;
        }
    }
    if (tls_pad_0059f940[0x268])
    {
        DebugLog("IsChild >> %0.2f", afReturnValue);
    }
    return true;
}

class IdleAnimationManager
{
  public:
    static TESObject* __cdecl GetCurrentUsedItem(void);
};

void __cdecl DebugLog(char const*, ...);
int __fastcall _FNV_GetFormType(TESObject*);

struct ConsoleEchoTLS
{
    char pad[0x268];
    bool bConsoleEcho;
};

__declspec(thread) extern ConsoleEchoTLS tls_consoleEcho;

// @fnv 0x0059fa90
// src: XBOX_PDB 0x0059fa90
// pdb: Script::GetIsUsedItemTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: formtype
bool __cdecl Script_GetIsUsedItemTypeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    int formtype = (int)apParam1;
    if (formtype && IdleAnimationManager::GetCurrentUsedItem() &&
        _FNV_GetFormType(IdleAnimationManager::GetCurrentUsedItem()) == formtype)
    {
        afReturnValue = 1.0;
    }
    if (tls_consoleEcho.bConsoleEcho)
    {
        DebugLog("GetIsUsedItemType >> %0.2f", afReturnValue);
    }
    return true;
}

namespace fnv_0059fb50 {
class IdleAnimationManager
{
  public:
    static bool __cdecl GetUsedItemActivate();
};

void __cdecl DebugLog(char const*, ...);

struct TLSData268
{
    char pad[0x268];
    bool trace;
};

__declspec(thread) TLSData268 g_tlsData268;

// Sets afReturnValue to 1.0 when GetUsedItemActivate is true (else 0.0), logs it if tracing, and returns true.
// @fnv 0x0059fb50
// src: XBOX_PDB 0x0059fb50
// pdb: Script::GetUsedItemActivateConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetUsedItemActivateConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (IdleAnimationManager::GetUsedItemActivate())
    {
        afReturnValue = 1.0;
    }
    if (g_tlsData268.trace)
    {
        DebugLog("GetIsUsedItemActivate >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059fb50

int __fastcall _FNV_GetFormType(void* form);
void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) bool bVerboseMode_tls[0x269];

// @fnv 0x0059fbb0
// src: XBOX_RETAIL_PDB 0x0059fbb0 (was EXE)
// pdb: Script::GetIsRefConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pobjRef
bool __cdecl Script_GetIsRefConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* pobjRef = 0;
    if (apParam1)
    {
        switch (_FNV_GetFormType(apParam1))
        {
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x69:
            pobjRef = (TESObjectREFR*)apParam1;
            break;
        }
    }
    if (apRefObject && pobjRef && apRefObject == pobjRef)
    {
        afReturnValue = 1.0;
    }
    if (bVerboseMode_tls[0x268])
    {
        DebugLog("GetIsRef >> %0.2f", afReturnValue);
    }
    return true;
}

struct TESGlobalValueReader
{
    float GetValue();
};

int __fastcall _FNV_GetFormType(void* form);
void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern unsigned char g_bConditionTrace[0x269];

// @fnv 0x0059fd30
// src: XBOX_PDB 0x0059fd30
// pdb: Script::GetGlobalValueConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pglobal
bool __cdecl Script_GetGlobalValueConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    TESGlobalValueReader* pglobal = 0;
    if (apParam1 && _FNV_GetFormType(apParam1) == 6)
        pglobal = (TESGlobalValueReader*)apParam1;
    if (pglobal)
        afReturnValue = pglobal->GetValue();
    if (g_bConditionTrace[0x268])
        DebugLog("GetGlobalValue >> %0.2f", afReturnValue);
    return true;
}

void __cdecl DebugLog(char const*, ...);




extern __declspec(thread) char g_tlspad[0x268];
extern __declspec(thread) bool g_bEchoConsole;

// Sets result to 1.0 if the reference is an actor that is unconscious, logs the state when console echo is on, and returns true.
// @fnv 0x0059fee0
// src: XBOX_PDB 0x0059fee0
// pdb: Script::GetUnconsciousConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetUnconsciousConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    if (pactor)
    {
        if (reinterpret_cast<Actor*>(pactor)->Actor_IsUnConscious())
        {
            afReturnValue = 1.0;
        }

        if (g_bEchoConsole)
        {
            if (afReturnValue != 0.0)
            {
                DebugLog("%s is unconscious", reinterpret_cast<MobileObject*>(pactor)->GetFullName());
            }
            else
            {
                DebugLog("%s is not unconscious", reinterpret_cast<MobileObject*>(pactor)->GetFullName());
            }
        }
    }

    return true;
}

unsigned int __cdecl RandomUnsignedInt(unsigned int);
void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) struct
{
    char pad[0x268];
    unsigned char dbg;
} tlsData;
// Stores a random percentage from FUN_005a00a0(100) into result, logs it when tlsData.dbg is set, and returns true.
// @fnv 0x005a0040
// src: XBOX_PDB 0x005a0040
// pdb: Script::GetRandomPercentConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetRandomPercentConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = (double)RandomUnsignedInt(100);
    if (tlsData.dbg)
        DebugLog("GetRandomPercent >> %0.2f", afReturnValue);
    return true;
}

class MersenneTwister
{
  public:
    static MersenneTwister* __cdecl GetRandomGenerator(void);
    unsigned int GetRandomUInt(unsigned int);
};

// @fnv 0x005a00a0
// src: XBOX_PDB 0x005a00a0
// pdb: RandomUnsignedInt | TESConditionFunctions.obj | debug, call graph, medium
// pdb params: aiMax
unsigned int RandomUnsignedInt(unsigned int aiMax)
{
    return MersenneTwister::GetRandomGenerator()->GetRandomUInt(aiMax);
}

void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern bool tls_conditionEcho;


// Sets result to the reference's actor level (0 if not an actor) and logs it when tls_conditionEcho is set; returns true.
// @fnv 0x005a00c0
// src: XBOX_PDB 0x005a00c0
// pdb: Script::GetLevelConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetLevelConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = (Actor*)apRefObject;
    }
    if (pactor)
    {
        afReturnValue = (double)pactor->GetLevel();
    }
    if (tls_conditionEcho)
    {
        DebugLog("GetLevel >> %0.2f", afReturnValue);
    }
    return true;
}

struct TES;
extern TES* g_TES;
short __fastcall FindActorBaseValue(TES*, int, TESActorBase*);
void __cdecl DebugLog(char const*, ...);

struct TLSDataView
{
    char pad[0x268];
    bool bShowConditionTrace;
};
__declspec(thread) extern TLSDataView g_tlsView;

// Sets afReturnValue to 0, then if apParam1 is non-null stores the result of FindActorBaseValue on g_TES and logs it when condition tracing is on; returns true.
// @fnv 0x005a01f0
// src: XBOX_PDB 0x005a01f0
// pdb: Script::GetDeadCountConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarget
bool __cdecl Script_GetDeadCountConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESActorBase* ptarget = static_cast<TESActorBase*>(apParam1);
    if (ptarget)
    {
        afReturnValue = ((short(__thiscall*)(TES*, TESActorBase*))FindActorBaseValue)(g_TES, ptarget);
        if (g_tlsView.bShowConditionTrace)
        {
            DebugLog("Dead Count: %0.2f", afReturnValue);
        }
    }
    return true;
}


// @fnv 0x005a03f0
bool ConditionPlayerCharacter::TestConditionFlags(unsigned int mask)
{
    return m_ucValueAt680 & mask;
}

void __cdecl DebugLog(char const*, ...);
bool __fastcall IsWeaponDrawn(Actor*);
__declspec(thread) extern unsigned char g_bConditionTrace[0x269];

// Sets afReturnValue to 1.0 when apRefObject is an actor for which FUN_008a16d0 is true, otherwise 0.0, and logs the result when g_bConditionTrace[0x268] is set.
// @fnv 0x005a0550
// src: XBOX_PDB 0x005a0550
// pdb: Script::IsWeaponOutConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsWeaponOutConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    if (pactor && IsWeaponDrawn(pactor))
        afReturnValue = 1.0;
    if (g_bConditionTrace[0x268])
        DebugLog("Is Weapon Out >> %0.2f", afReturnValue);
    return true;
}

struct BGSLoadFormBuffer;
struct BGSSaveFormBuffer;
struct BSAnimGroupSequence;
struct FindData;
struct KFModel;

struct NiControllerManager;
struct NiControllerSequence;
struct TESAnimGroup;
struct TESIdleForm;
// pdb: class Animation, size 0x13c, 33 members
struct Animation
{
    void SetField(unsigned char, unsigned char, unsigned char);
    unsigned char GetField(unsigned char, unsigned char);
    void SetBit(bool, unsigned char);
    bool GetBit(unsigned char);
    NiNode* GetAnimNode();
    NiNode* GetAccumRoot();
    void* GetAnimSequenceMap();
    float GetSmallestHavokBlendValue(NiNode*);
    NiControllerManager* GetControllerManager();
    void RemoveObject(NiAVObject*);
    float GetTime();
    float GetTime(NiControllerSequence*);
    void SetTime(float);
    static void SetLipTime(float, NiControllerManager*, NiControllerSequence*);
    void SetLipTime(float);
    bool Init(void*, NiNode*, TESObjectREFR*, bool);
    void SetAnimationName(void*, char*);
    void SetAnimationOwner(void*);
    void QueueReloadAnim(unsigned short);
    bool ReloadAnimQueued();
    bool AddAnimation(KFModel*, bool);
    bool IsAnimationLoaded();
    void SetReloadState(bool);
    void BlendOut(int, bool);
    static float GetDuration(NiControllerSequence*);
    static float GetDuration(NiNode*, float*, float*);
    float GetDuration();
    void SetLookingDir(float);
    void SkipUpdate(int);
    void Update(TESObjectREFR*, float, float);
    void UpdateMovement(TESObjectREFR*);
    void UpdateActorAnimation(TESObjectREFR*);
    bool UpdateQueuedScenegraph();
    bool GetMovementDelta(NiPoint3*, TESObjectREFR*, bool, bool);
    void ClearDelta();
    bool IsGroupQueued(unsigned short);
    void ClearGroup(int, float);
    unsigned short GetQueuedGroup(int);
    void ClearBlendInterps();
    static void ClearBlendInterpsCallback(NiAVObject*);
    void SetAnimationGroup(TESAnimGroup*);
    short GetGroupSection(unsigned short);
    void UpdateBipOnly(float, NiPoint3*, bool);
    void RefreshAnimation();
    void SetMoveSpeed(float);
    float GetMoveSpeed();
    void SetAttackSpeed(float);
    float GetAttackSpeedModifier();
    void AddGroup(TESAnimGroup*);
    BSAnimGroupSequence* PlayGroup(BSAnimGroupSequence*, int, int, int);
    BSAnimGroupSequence* PlayGroup(unsigned short, int, int, int);
    BSAnimGroupSequence* SyncSequences(BSAnimGroupSequence*, unsigned short);
    unsigned short PickBestAnimation(unsigned short, bool);
    bool ShouldBeMoving();
    BSAnimGroupSequence* GetCurrentSequence(int);
    unsigned short GetGroup(int);
    int GetGroupAction(int);
    BSAnimGroupSequence* GetFirstActiveSequence();
    BSAnimGroupSequence* GetNextActiveSequence(BSAnimGroupSequence*);
    void SetCurrentSequence(int, BSAnimGroupSequence*);
    void VerifyUniqueControllerPriorities(NiNode*);
    static bool StripAllBSKeyframeControllers(NiAVObject*);
    bool SwapSequences(int);
    char GetNextNoteKey(float*);
    int FindNoteKey(int, char*, float*);
    char FindNextNoteKey(int, char*, float*);
    void ForceSection(int, unsigned short, int, float, char);
    void ClearForcedSection();
    TESAnimGroup* GetAnimGroupByID(unsigned short);
    bool AreAnimationsLoaded();
    unsigned int GetAnimsLoadingCount();
    void QueueReplacementAnimation(KFModel*);
    void SetLoopCount(int, int);
    void SpecialIdleQueue(TESIdleForm*, int);
    void PlaySpecialIdle(TESIdleForm*, Actor*, int, int);
    bool SpecialIdleReplace();
    void SpecialIdleReplace(TESIdleForm*, Actor*, int);
    bool CanReplaceSpecialIdle();
    bool CanReplaceSpecialIdle(Actor*);
    bool IsSpecialIdlePlaying();
    bool IsSpecialIdlePlaying(TESIdleForm*);
    bool IsSpecialIdlePlaying(BSAnimGroupSequence*);
    bool SpecialIdleLoaded();
    bool IsSpecialIdleReady();
    bool IsSequenceActive();
    void SpecialIdleFree(bool, bool);
    BSAnimGroupSequence* GetPlayingSequence();
    void ShutdownAllAnimIdles();
    static NiNode* FindKeyframeNode(NiNode*);
    static bool RemoveKeyframeControllers(NiAVObject*);
    char GetSkipNextBlend();
    void SkipNextBlend();
    void SetHavokChaseBone(NiAVObject*);
    TESIdleForm* GetSpecialIdleForm();
    BSAnimGroupSequence* GetSpecialIdleSequence();
    unsigned short GetSaveSize(TESObjectREFR*);
    void SaveGame(BGSSaveFormBuffer*);
    void SaveGame(TESObjectREFR*);
    void LoadGame(BGSLoadFormBuffer*);
    void LoadGame(TESObjectREFR*);
    void Revert(BGSLoadFormBuffer*);
    void Revert(TESObjectREFR*);
    static unsigned short GetAnimationID(TESObjectREFR*, Animation*);
    static void SaveAnimation(TESObjectREFR*, Animation*);
    static void RestoreAnimation(TESObjectREFR*, Animation*);
    static void ResetCloneCount();
    void ClearAccumRootTranslate();
    void SetGlobalTimeMultiplier(float);
    float GetGlobalTimeMultiplier();
    void SetReloadModifier(float);
    void SetEquipModifier(float);
    float GetReloadModifier();
    float GetEquipModifier();
    BSAnimGroupSequence* GetAnimationSequence(BSAnimGroupSequence*, unsigned short, int);
    BSAnimGroupSequence* GetAnimationSequence(unsigned short, int);
    void AssignControllerManager(void*);
    static void FindHighestPriorityCallback(NiAVObject*, FindData*);
    BSAnimGroupSequence* GetHighestPriority(NiAVObject*);
    bool GetMoved();
    void SetMoved(bool);
    bool GetDelayUpdateScenegraph();
    void SetDelayUpdateScenegraph(bool);
    void* __vecDelDtor(unsigned int);
    unsigned char m_uFlags; // src: XBOX_RETAIL_PDB +0x0 (old: m_uiObjectFlags)
    char _pad_1[3];
    TESObjectREFR* pActorRef; // src: XBOX_RETAIL_PDB +0x4 (old: m_pAttachedReference)
    char pAnimRoot[4]; // src: XBOX_RETAIL_PDB +0x8 (old: m_acHeaderData)
    NiNode* pAccumRoot; // src: XBOX_RETAIL_PDB +0xc (old: m_pObjectNode)
    NiPoint3 movementDelta; // src: XBOX_RETAIL_PDB +0x10 (old: m_kNodeTranslation)
    NiPoint3 AccumRootTranslate; // src: XBOX_RETAIL_PDB +0x1c (old: m_kRootTranslation)
    char pSoundPriorityBone[32]; // src: XBOX_RETAIL_PDB +0x28 (old: m_acNodeName)
    float m_fLooking; // src: XBOX_RETAIL_PDB +0x48 (old: m_fAnimationAmount)
    char group[16];
    char action[32];
    char loopCount[32]; // src: XBOX_RETAIL_PDB +0x7c (old: m_acTargetName)
    char nextGroup[16]; // src: XBOX_RETAIL_PDB +0x9c (old: usReloadGroup)
    char nextLoops[32]; // src: XBOX_RETAIL_PDB +0xac (old: m_acAnimationName)
    char cSkipUpdate; // src: XBOX_RETAIL_PDB +0xcc (old: m_cState)
    bool bShutDown; // src: XBOX_RETAIL_PDB +0xcd (old: m_bIsPlaying)
    char _pad_ce[2];
    float time;
    float fLipTime; // src: XBOX_RETAIL_PDB +0xd4 (old: m_fTimeOffset)
    char spManager[4]; // src: XBOX_RETAIL_PDB +0xd8 (old: m_acReservedBytes)
    void* pAnimSequenceMap; // src: XBOX_RETAIL_PDB +0xdc (old: m_pOwnerReference)
    char pCurrentSequence[32]; // src: XBOX_RETAIL_PDB +0xe0 (old: m_pChildTile)
    BSAnimGroupSequence* pLastMovementSequence; // src: XBOX_RETAIL_PDB +0x100 (old: m_pCurrentSequence)
    char kfModelList[8];
    float m_fMoveSpeed; // src: XBOX_RETAIL_PDB +0x10c (old: m_fMovementRate)
    float m_fAttackSpeed; // src: XBOX_RETAIL_PDB +0x110 (old: m_fCombatAnimationRate)
    float m_fGlobalTimeMultiplier; // src: XBOX_RETAIL_PDB +0x114 (old: m_fEquipAnimationRate)
    float m_fReloadModifier; // src: XBOX_RETAIL_PDB +0x118 (old: m_fReloadAnimationRate)
    float m_fEquipModifier; // src: XBOX_RETAIL_PDB +0x11c (old: m_fAnimationTimeScale)
    char cSkipNextBlend; // src: XBOX_RETAIL_PDB +0x120 (old: m_cSkipNextBlend)
    char _pad_121[1];
    unsigned short sQueuedReloadGroup; // src: XBOX_RETAIL_PDB +0x122 (old: m_usQueuedGroup)
    char spAnimIdle[4]; // src: XBOX_RETAIL_PDB +0x124 (old: LocalInput)
    char spAnimIdleQueued[4]; // src: XBOX_RETAIL_PDB +0x128 (old: LocalStateValue)
    char spAnimIdleFreeWhenInactiveA[8]; // src: XBOX_RETAIL_PDB +0x12c (old: LocalOutput)
    char replayDelayList[8]; // src: XBOX_RETAIL_PDB +0x134 (old: m_acTrailingData)
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 2612
typedef char _sizecheck_Animation[sizeof(Animation) == 316 ? 1 : -1];
#endif
#line 2613

void __cdecl DebugLog(char const*, ...);

struct TLSData_005a0f10
{
    unsigned char pad[0x268];
    bool bEcho;
};
__declspec(thread) TLSData_005a0f10 g_tlsData_005a0f10;



// @fnv 0x005a0f10
// src: XBOX_PDB 0x005a0f10
// pdb: Script::IsIdlePlayingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: panim
bool __cdecl Script_IsIdlePlayingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject)
    {
        Animation* panim = reinterpret_cast<Animation*>(apRefObject->GetAnimData());
        if (panim)
        {
            if (!panim->IsSequenceActive())
            {
                *afReturnValue = 1.0;
            }
        }
    }
    if (g_tlsData_005a0f10.bEcho)
    {
        DebugLog("Is Idle Playing >> %0.2f", *afReturnValue);
    }
    return true;
}

void __cdecl DebugLog(char const*, ...);
bool __fastcall Actor_IsTalking(Actor*);
MobileObject* __fastcall TESObjectREFR_GetMobileObjectExtra(TESObjectREFR*);
bool __fastcall MobileObject_IsTalking(MobileObject*);

struct TLSData_005a1150
{
    char pad[0x268];
    bool bConsoleEcho;
};
__declspec(thread) TLSData_005a1150 g_tls_005a1150;

// @fnv 0x005a1150
// src: XBOX_RETAIL_PDB 0x005a1150
// pdb: Script::IsTalkingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pmob
bool __cdecl Script_IsTalkingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    if (pactor)
    {
        if (Actor_IsTalking(pactor))
            afReturnValue = 1.0;
    }
    else
    {
        MobileObject* pmob = TESObjectREFR_GetMobileObjectExtra(apRefObject);
        if (pmob && MobileObject_IsTalking(pmob))
            afReturnValue = 1.0;
    }
    if (g_tls_005a1150.bConsoleEcho)
        DebugLog("Talking >> %0.2f", afReturnValue);
    return true;
}

namespace fnv_005a1c90 {
int __fastcall _FNV_GetFormType(void* form);
void __cdecl DebugLog(const char*, ...);




__declspec(thread) extern char tls_pad[0x268];
__declspec(thread) extern bool tls_bEcho;

// Returns 1.0 in afReturnValue when the actor's current package matches the given package form, else 0.0; logs the result if tls_bEcho is set.
// @fnv 0x005a1c90
// src: XBOX_PDB 0x005a1c90
// pdb: Script::GetIsCurrentPackageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ppackage, pactor, pactorpack
bool __cdecl Script_GetIsCurrentPackageConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    TESPackage* ppackage = 0;
    if (apParam1 && _FNV_GetFormType(apParam1) == 0x49)
    {
        ppackage = reinterpret_cast<TESPackage*>(apParam1);
    }

    if (pactor && ppackage)
    {
        TESPackage* pActorPackage = reinterpret_cast<Actor*>(pactor)->GetCurrentAIPackage();
        if (pActorPackage && pActorPackage->IsMustComplete() &&
            reinterpret_cast<ExtraDataList*>(reinterpret_cast<TESObjectREFR*>(pactor)->GetExtraData())
                ->GetPackageOverride())
        {
            pActorPackage =
                reinterpret_cast<ExtraDataList*>(reinterpret_cast<TESObjectREFR*>(pactor)->GetExtraData())
                    ->GetPackageOverride();
        }
        if (pActorPackage == ppackage)
        {
            afReturnValue = 1.0;
        }
    }

    if (tls_bEcho)
    {
        DebugLog("GetIsCurrentPackage >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a1c90

namespace fnv_005a1d80 {
class Calendar
{
  public:
    int GetGameDayOfWeek();
};
extern Calendar g_calendar;
void __cdecl DebugLog(const char*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
struct TLSData
{
    char pad[0x268];
    bool bEcho;
};
}
extern __declspec(thread) TLSData g_tlsData;

// Sets result to the calendar's day-of-week value, logs it when TLS echo is enabled, and returns true.
// @fnv 0x005a1d80
// src: XBOX_PDB 0x005a1d80
// pdb: Script::GetDayOfWeekConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetDayOfWeekConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = g_calendar.GetGameDayOfWeek();
    if (g_tlsData.bEcho)
    {
        DebugLog("GetDayOfWeek >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a1d80

namespace fnv_005a1de0 {
struct FUN_005a1de0_player
{
    bool PlayerCharacter_IsSleeping();
};
struct FUN_005a1de0_tls
{
    char pad[0x268];
    unsigned char dbg;
};
extern FUN_005a1de0_player* pPlayer;
extern __declspec(thread) FUN_005a1de0_tls tlsData;
void __cdecl DebugLog(char const*, ...);
// Sets result to 1.0 if the player is sleeping, otherwise 0.0, logs it when tlsData.dbg is set, and returns true.
// @fnv 0x005a1de0
// src: XBOX_PDB 0x005a1de0
// pdb: Script::IsPCSleepingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsPCSleepingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    float fValue;
    if (pPlayer->PlayerCharacter_IsSleeping())
        fValue = 1.0f;
    else
        fValue = 0.0f;
    afReturnValue = fValue;
    if (tlsData.dbg)
        DebugLog("IsPlayerSleeping >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a1de0

// @fnv 0x005a1e50
// src: XBOX_PDB 0x005a1e50
bool __fastcall PlayerCharacter_IsSleeping(const bool* self)
{
    return self[0x658];
}


// @fnv 0x005a2030
// src: XBOX_PDB 0x005a2030
bool Actor::IsSwimming_005a2030()
{
    return bSwimming;
}

void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
struct ConditionPacketTlsLayout
{
    unsigned char padding[0x268];
    bool verbose;
};

__declspec(thread) ConditionPacketTlsLayout g_conditionPacketTls;
}

// Sets afReturnValue to 1.0 if the given faction considers the player an enemy, otherwise 0.0, and logs the result when verbose.
// @fnv 0x005a21f0
// src: XBOX_RETAIL_PDB 0x005a21f0
// pdb: Script::GetPlayerEnemyofFactionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pFaction
bool __cdecl Script_GetPlayerEnemyofFactionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESFaction* pFaction = static_cast<TESFaction*>(apParam1);
    if (pFaction && pFaction->GetPCAnEnemy())
        afReturnValue = 1.0;

    if (g_conditionPacketTls.verbose)
    {
        if (afReturnValue != 0.0)
            DebugLog("PC Is an Enemy of the faction.");
        else
            DebugLog("PC is not an enemy of this faction.");
    }
    return true;
}

namespace fnv_005a2330 {

void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) struct
{
    char pad[0x268];
    unsigned char dbg;
} tlsData;
// Sets result to 1.0 if ref is valid and FUN_00477ba0 returns true, otherwise 0.0, logs it when tlsData.dbg is set, and returns true.
// @fnv 0x005a2330
// src: XBOX_PDB 0x005a2330
// pdb: Script::GetDestroyedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetDestroyedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->FUN_00477ba0())
        afReturnValue = 1.0;
    if (tlsData.dbg)
        DebugLog("GetDestroyed >> %.0f", afReturnValue);
    return true;
}
}  // namespace fnv_005a2330

void __cdecl DebugLog(char const*, ...);


struct TLSData_005a2390
{
    char pad[0x268];
    bool conditionTrace;
};

__declspec(thread) TLSData_005a2390 g_tls_005a2390;

struct VTableStub_005a2390
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();  // 0x100
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual MagicTarget* GetMagicTarget();  // 0x19c
};

// @fnv 0x005a2390
// src: XBOX_RETAIL_PDB 0x005a2390
// pdb: Script::HasMagicEffectConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, peffectSetting
bool __cdecl Script_HasMagicEffectConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    VTableStub_005a2390* pactor = 0;
    if (apRefObject && ((VTableStub_005a2390*)apRefObject)->IsActor())
    {
        pactor = (VTableStub_005a2390*)apRefObject;
    }
    EffectSetting* peffectSetting = (EffectSetting*)apParam1;
    if (pactor && peffectSetting)
    {
        if (pactor->GetMagicTarget()->HasEffect(peffectSetting))
        {
            afReturnValue = 1.0;
        }
    }
    if (g_tls_005a2390.conditionTrace)
    {
        DebugLog("Has Magic Effect >> %0.2f", afReturnValue);
    }
    return true;
}

extern PlayerCharacter* pPlayer;
void __cdecl DebugLog(const char*, ...);

struct TlsBlock_005a2890
{
    char pad[0x268];
    bool bConsoleEcho;
};

__declspec(thread) TlsBlock_005a2890 tls_005a2890;

// Zeroes afReturnValue, sets it from a PlayerCharacter virtual call when apRefObject is the player, logs it if console echo is on, and returns true.
// @fnv 0x005a2890
// src: XBOX_PDB 0x005a2890
// pdb: Script::GetCannibalConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetCannibalConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject == reinterpret_cast<TESObjectREFR*>(pPlayer))
    {
        afReturnValue = (*reinterpret_cast<bool(__thiscall***)(PlayerCharacter*)>(pPlayer))[0x364 / 4](pPlayer);
    }
    if (tls_005a2890.bConsoleEcho)
    {
        DebugLog("Player is in Cannibal action >> %0.2f", afReturnValue);
    }
    return true;
}

void __cdecl DebugLog(char const*, ...);
bool __fastcall GetExtraDataVersion(Actor*);
__declspec(thread) bool bConsoleEcho_tls_dummy[0x269];

// Sets afReturnValue to 1.0 if apRefObject is an Actor for which GetExtraDataVersion returns true, otherwise 0.0, and logs the result when console echo is enabled.
// @fnv 0x005a29d0
// src: XBOX_RETAIL_PDB 0x005a29d0
// pdb: Script::HasBeenEatenConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_HasBeenEatenConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject->IsActor())
    {
        Actor* pact = (Actor*)apRefObject;
        if (GetExtraDataVersion(pact))
        {
            afReturnValue = 1.0;
        }
    }
    if (bConsoleEcho_tls_dummy[0x268])
    {
        DebugLog("Actor has been eaten >> %0.2f", afReturnValue);
    }
    return true;
}

namespace fnv_005a2e20 {


extern PlayerCharacter* pPlayer;
void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) bool bConditionPrint;





// @fnv 0x005a2e20
// src: XBOX_RETAIL_PDB 0x005a2e20
// pdb: Script::GetOwnershipConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: powner
bool __cdecl Script_GetOwnershipConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESForm* owner = static_cast<TESForm*>(apParam1);
    if (!owner)
    {
        owner = reinterpret_cast<TESObject*>(pPlayer)->GetNext();
    }
    if (apRefObject && owner && static_cast<ExtraDataList*>(apRefObject->GetExtraData())->GetOwner() == owner)
    {
        afReturnValue = 1.0;
    }
    if (bConditionPrint)
    {
        if (afReturnValue != 0.0)
        {
            DebugLog("%s is the owner", TESFullName::GetFullName(owner));
        }
        else
        {
            DebugLog("%s is not the owner", TESFullName::GetFullName(owner));
        }
    }
    return true;
}
}  // namespace fnv_005a2e20

void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern unsigned char g_bConsoleEcho_0268[0x269];

extern bool (__thiscall Actor::*volatile pfn_Actor_IsSneaking)();
extern char const*(__cdecl* volatile pfn_TESFullName_GetFullName)(TESForm*);




// @fnv 0x005a2f60
// src: XBOX_PDB 0x005a2f60
// pdb: Script::IsSneakingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_IsSneakingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject != 0)
    {
        if (apRefObject->IsActor())
        {
            pact = reinterpret_cast<Actor*>(apRefObject);
        }
    }
    if (reinterpret_cast<Actor*>(pact)->IsSneaking())
    {
        afReturnValue = 1.0;
    }
    if (g_bConsoleEcho_0268[0x268])
    {
        if (afReturnValue != 0.0)
        {
            DebugLog("%s is sneaking", TESFullName::GetFullName(reinterpret_cast<TESForm*>(pact)));
        }
        else
        {
            DebugLog("%s is not sneaking", TESFullName::GetFullName(reinterpret_cast<TESForm*>(pact)));
        }
    }
    return true;
}

bool __fastcall Actor_IsRunning(Actor* actor);
void __cdecl DebugLog(const char*, ...);

namespace TESFullName_ns {

}

__declspec(thread) extern bool bConsoleOutput;

// Sets afReturnValue to 1.0 if the reference is an actor that is running, logs the result when console output is enabled, and returns true.
// @fnv 0x005a3010
// src: XBOX_PDB 0x005a3010
// pdb: Script::IsRunningConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_IsRunningConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject != 0 && apRefObject->IsActor())
    {
        pact = reinterpret_cast<Actor*>(apRefObject);
    }
    if (Actor_IsRunning(pact))
    {
        afReturnValue = 1.0;
    }
    if ((&bConsoleOutput)[0x268])
    {
        if (afReturnValue != 0.0)
        {
            DebugLog("%s is running", TESFullName::GetFullName(reinterpret_cast<TESForm*>(pact)));
        }
        else
        {
            DebugLog("%s is not running", TESFullName::GetFullName(reinterpret_cast<TESForm*>(pact)));
        }
    }
    return true;
}

namespace fnv_005a3270 {
void __cdecl DebugLog(char const*, ...);
bool __fastcall FUN_00425fd0(TESObjectCELL* apCell);
char const* __cdecl TESFullName_GetFullName(TESForm* apForm);

struct TLSData
{
    char pad[0x268];
    bool verbose;
};
static __declspec(thread) TLSData s_tlsData;

// Sets afReturnValue to 1.0 if apRefObject's parent cell passes FUN_00425fd0, else 0.0, logs the result when verbose, and returns true.
// @fnv 0x005a3270
// src: XBOX_RETAIL_PDB 0x005a3270
// pdb: Script::IsInInteriorConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsInInteriorConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->GetParentCell() && FUN_00425fd0(apRefObject->GetParentCell()))
    {
        afReturnValue = 1.0;
    }
    if (s_tlsData.verbose)
    {
        if (afReturnValue != 0.0)
        {
            DebugLog("%s is in an Interior", TESFullName_GetFullName(apRefObject));
        }
        else
        {
            DebugLog("%s is not an Interior", TESFullName_GetFullName(apRefObject));
        }
    }
    return true;
}
}  // namespace fnv_005a3270

namespace fnv_005a3310 {
struct TLSData
{
    unsigned char padding[0x268];
    bool consoleOutput;
};

extern __declspec(thread) TLSData g_tlsData;

int __cdecl MiscStatManager_GetVal(int);
void __cdecl DebugLog(const char*, ...);

// Computes a player misc stat value from arg1 into result, logs it when console output is enabled, and returns true.
// @fnv 0x005a3310
// src: XBOX_RETAIL_PDB 0x005a3310
// pdb: Script::GetPCMiscStatConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: eid
bool __cdecl Script_GetPCMiscStatConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int stat = (int)apParam1;
    afReturnValue = MiscStatManager_GetVal(stat);
    if (g_tlsData.consoleOutput)
    {
        DebugLog("Player misc stat value %.02f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a3310

extern int* DAT_011c6d50[];

// @fnv 0x005a3370
// src: XBOX_PDB 0x005a3370
int __cdecl MiscStatManager_GetVal(int aeID)
{
    return DAT_011c6d50[aeID][1];
}

namespace fnv_005a38e0 {
extern int DAT_011caae8;
extern int DAT_011caaec;
extern float DAT_011caaf0;
extern int DAT_011caaf4;
extern int DAT_011caaf8;
extern float DAT_011caafc;
extern int DAT_011cab00;
extern int DAT_011cab04;
extern float DAT_011cab08;
extern int DAT_011cab0c;
extern int DAT_011cab10;
extern int DAT_011cab14;
extern int DAT_011cab18;
extern int DAT_011cab1c;
extern float DAT_011cab20;

// Sets a block of global ints and floats to zero.
// @fnv 0x005a38e0
// src: COMMUNITY 0x005a38e0
// pdb: Script::ClearCachedValues | TESConditionFunctions.obj | retail, upstream name already matches, high
void __cdecl Script_ClearCachedValues()
{
    DAT_011caae8 = 0;
    DAT_011caaec = 0;
    DAT_011caaf0 = 0.0f;
    DAT_011caaf4 = 0;
    DAT_011caaf8 = 0;
    DAT_011caafc = 0.0f;
    DAT_011cab00 = 0;
    DAT_011cab04 = 0;
    DAT_011cab08 = 0.0f;
    DAT_011cab0c = 0;
    DAT_011cab10 = 0;
    DAT_011cab14 = 0;
    DAT_011cab18 = 0;
    DAT_011cab1c = 0;
    DAT_011cab20 = 0.0f;
}
}  // namespace fnv_005a38e0

class BGSNote;

extern PlayerCharacter* pPlayer;

// Sets result to 1.0 if pPlayer has the BGSNote passed in arg1, otherwise leaves it at 0.0, and returns true.
// @fnv 0x005a3bf0
// src: XBOX_RETAIL_PDB 0x005a3bf0 (was EXE)
// pdb: Script::GetHasNoteConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnote
bool __cdecl Script_GetHasNoteConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    BGSNote* note = (BGSNote*)apParam1;
    if (pPlayer->HasNote(note))
        afReturnValue = 1.0;
    return true;
}

int __fastcall TESObjectREFR_GetCauseofDeath(Actor* actor);
void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) bool bEchoConsole;

// Sets result to -1.0, or to FUN_005730d0 of the reference when it is an Actor, logs it if bEchoConsole, and returns true.
// @fnv 0x005a3d30
// src: XBOX_PDB 0x005a3d30
// pdb: Script::GetCauseofDeathConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetCauseofDeathConditionFunction(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    result = -1.0;
    if (reference->IsActor())
    {
        Actor* pactor = reinterpret_cast<Actor*>(reference);
        result = static_cast<double>(TESObjectREFR_GetCauseofDeath(pactor));
    }
    if (bEchoConsole)
    {
        DebugLog("Cause of death is >> %0.2f", result);
    }
    return true;
}


// @fnv 0x005a4320
// src: XBOX_PDB 0x005a4320
// pdb: PathingSolution::GetVirtualNodeCount | PathBuilder.obj | debug, upstream name already matches, high
unsigned int __fastcall PathingSolution_GetVirtualNodeCount(char* this_ptr)
{
    return ((TESObjectREFR*)(this_ptr + 8))->GetFlags();
}

namespace fnv_005a4340 {



struct Vtable388
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual bool v226();
};

// Sets result to 0.0, then if reference is an actor with a non-null GetLogDate, stores the result of v226() from that object; always returns true.
// @fnv 0x005a4340
// src: EXE 0x005a4340
// pdb: Script::GetPlantedExplosiveConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, low
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Cmd_GetPlantedExplosive_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    result = 0.0;
    if (reference != 0 && reference->IsActor())
    {
        TES* actor = reinterpret_cast<TES*>(reference);
        if (actor->GetLogDate() != 0)
        {
            result = reinterpret_cast<Vtable388*>(actor->GetLogDate())->v226();
        }
    }
    return true;
}
}  // namespace fnv_005a4340



extern ProcessLists DAT_011e0e80;

// Sets result to 0.0, then if reference is an actor stores whether it is talking through an activator; always returns true.
// @fnv 0x005a43b0
// src: EXE 0x005a43b0
// pdb: Script::IsActorTalkingThroughActivatorConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, low
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Cmd_IsActorTalkingThroughActivator_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    result = 0.0;
    if (reference && reference->IsActor())
    {
        Actor* actor = (Actor*)reference;
        result = DAT_011e0e80.IsActorTalkingThroughActivator(actor);
    }
    return true;
}

namespace fnv_005a4480 {
void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
__declspec(thread) char tls_pad[0x268];
__declspec(thread) bool tls_showDebug;
}

struct MobileObjectEmotionView
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual int GetDialogueEmotion();
};

// Writes the reference's dialogue emotion into afReturnValue (or -1.0 if emotion animation is disabled) and logs it when debug is enabled; always returns true.
// @fnv 0x005a4480
// src: XBOX_PDB 0x005a4480
// pdb: Script::GetDialogueEmotionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmob
bool __cdecl Script_GetDialogueEmotionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject->IsMobileObject())
    {
        MobileObject* pmob = static_cast<MobileObject*>(apRefObject);
        *afReturnValue = reinterpret_cast<MobileObjectEmotionView*>(pmob)->GetDialogueEmotion();
        if (!pmob->GetShouldUseEmotionAnimation())
        {
            *afReturnValue = -1.0;
        }
    }
    if (tls_showDebug)
    {
        DebugLog("GetEmotion >> %0.2f", *afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a4480

namespace fnv_005a4780 {
void __cdecl DebugLog(char const*, ...);



namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
struct VTableCall_38c
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual TESIdleForm* GetLastPlayedIdle();
};
}

__declspec(thread) extern unsigned char tls_pad_268[0x269];

// @fnv 0x005a4780
// src: XBOX_RETAIL_PDB 0x005a4780
// pdb: Script::IsLastPlayedIdleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pidle, pactor
bool __cdecl Script_IsLastPlayedIdleConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference && reference->IsActor())
    {
        Actor* pactor = (Actor*)reference;
        TESIdleForm* pidle = (TESIdleForm*)apParam1;
        if (((VTableCall_38c*)((TES*)pactor)->GetLogDate())->GetLastPlayedIdle() == pidle)
        {
            afReturnValue = 1.0;
        }
        if (tls_pad_268[0x268])
        {
            DebugLog("The last idle played was  >> %d", afReturnValue);
        }
    }
    return true;
}
}  // namespace fnv_005a4780

void __cdecl DebugLog(char const*, ...);
extern PlayerCharacter* pPlayer;


struct TLSData_005a49f0
{
    unsigned char pad[0x268];
    bool bConsoleEcho;
};

__declspec(thread) TLSData_005a49f0 tls_005a49f0;

// Sets afReturnValue to 1.0 if the actor's faction is hostile to the player due to crime, and logs the result when console echo is enabled.
// @fnv 0x005a49f0
// src: XBOX_PDB 0x005a49f0
// pdb: Script::GetActorFactionPlayerEnemyConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarg, bcrime, pactor
bool __cdecl Script_GetActorFactionPlayerEnemyConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pactor = reinterpret_cast<Actor*>(apRefObject);
        Actor* ptarg = reinterpret_cast<Actor*>(apParam1);
        bool bcrime = false;
        pactor->GetReactionToActor(reinterpret_cast<Actor*>(pPlayer), &bcrime);
        if (bcrime)
            afReturnValue = 1.0;
        if (tls_005a49f0.bConsoleEcho)
        {
            if (afReturnValue != 0.0)
                DebugLog("This actor's faction is an enemy of player because of crime");
            else
                DebugLog("This actor is not an enemy of player because of  a faction crime");
        }
    }
    return true;
}

namespace fnv_005a51e0 {
struct MapMarkerData
{
    bool GetVisible();
    bool IsTravelLocation();
};

MapMarkerData* __fastcall TESObjectREFR_GetMapMarkerData(TESObjectREFR* ref);
void __cdecl DebugLog(char const*, ...);

namespace fnv_anon_tesconditionfunctions {}
using namespace fnv_anon_tesconditionfunctions;
namespace fnv_anon_tesconditionfunctions {
__declspec(thread) unsigned char tls_padding[0x268];
__declspec(thread) bool bVerboseMode;
}

// @fnv 0x005a51e0
// src: XBOX_PDB 0x005a51e0
// pdb: Script::GetMapMarkerVisibleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmarkerdata
bool __cdecl Script_GetMapMarkerVisibleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        MapMarkerData* pmarkerdata = TESObjectREFR_GetMapMarkerData(apRefObject);
        if (pmarkerdata && pmarkerdata->GetVisible())
        {
            afReturnValue = 1.0;
            if (pmarkerdata->IsTravelLocation())
            {
                afReturnValue = 2.0;
            }
        }
    }
    if (bVerboseMode)
    {
        DebugLog("marker state = %.0f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a51e0

namespace fnv_005a5330 {
void __cdecl DebugLog(char const*, ...);
extern PlayerCharacter* pPlayer;
__declspec(thread) extern bool tls_0268;







// Sets afReturnValue to 1.0 if apRefObject is an actor whose GetLogDate() passes vfn_30c() and whose GetLight() equals pPlayer, then logs the result.
// @fnv 0x005a5330
// src: XBOX_PDB 0x005a5330
// pdb: Script::IsGreetingPlayerConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_IsGreetingPlayerConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pact = (Actor*)apRefObject;
        if (((TES*)pact)->GetLogDate() && reinterpret_cast<const BaseProcess*>(((TES*)pact)->GetLogDate())->IsDetecting() &&
            (PlayerCharacter*)((EffectSetting*)pact)->GetLight() == pPlayer)
        {
            afReturnValue = 1.0;
        }
    }
    if (tls_0268)
    {
        DebugLog("IsGreeting the player >> %.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a5330

void __cdecl DebugLog(const char*, ...);
__declspec(thread) extern bool bEchoConsole;



// @fnv 0x005a5d30
// src: EXE 0x005a5d30
bool __cdecl Cmd_GetObjectiveCompleted_Eval(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESQuest* pquest = (TESQuest*)apParam1;
    int iElementIndex = (int)apParam2;

    if (pquest)
    {
        BGSQuestObjective* pobjective = pquest->GetObjective(iElementIndex);
        if (pobjective)
        {
            afReturnValue = pobjective->GetCompleted() ? 1.0 : 0.0;
            if (bEchoConsole)
            {
                DebugLog("GetObjectiveCompleted >> %0.2f", afReturnValue);
            }
        }
    }
    return true;
}

void __cdecl DebugLog(const char*, ...);



__declspec(thread) extern unsigned char tls_padding_005a5de0[0x269];

// Looks up the quest objective by index and writes 1.0 or 0.0 to afReturnValue depending on whether it is displayed, logging the result when enabled.
// @fnv 0x005a5de0
bool __cdecl GetQuestObjectiveDisplayed(TESObjectREFR* apRefObject, void* apParam1, void* apParam2,
                                        double& afReturnValue)
{
    TESQuest* pquest = (TESQuest*)apParam1;
    int iElementIndex = (int)apParam2;
    if (pquest)
    {
        BGSQuestObjective* pobjective = pquest->GetObjective(iElementIndex);
        if (pobjective)
        {
            afReturnValue = pobjective->GetDisplayed() ? 1.0 : 0.0;
            if (tls_padding_005a5de0[0x268])
            {
                DebugLog("GetObjectiveDisplayed >> %0.2f", afReturnValue);
            }
        }
    }
    return true;
}

extern PlayerCharacter* pPlayer;
void __cdecl DebugLog(char const*, ...);
bool __fastcall PlayerCharacter_IsHardcore(PlayerCharacter* pThis);
__declspec(thread) extern bool g_bShowConsoleOutput;

struct TLSDataPad
{
    unsigned char pad[0x267];
    bool bShowConsoleOutput;
};

// Stores whether the player is in hardcore mode into afReturnValue and logs it when console output is enabled; always returns true.
// @fnv 0x005a5f90
// src: XBOX_RETAIL_PDB 0x005a5f90 (was EXE)
// pdb: Script::IsHardcoreConditionalFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsHardcoreConditionalFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (pPlayer != 0)
    {
        afReturnValue = PlayerCharacter_IsHardcore(pPlayer);
    }
    if ((&g_bShowConsoleOutput)[0x268])
    {
        DebugLog("IsHardcore? >> %f", afReturnValue);
    }
    return true;
}

// @fnv 0x005a60d0
// src: XBOX_PDB 0x005a60d0
unsigned int __fastcall TESChallenge_GetUnlocked(const char* pThis)
{
    return *(const unsigned int*)(pThis + 0x70) & 1;
}

// @fnv 0x005a6150
// src: XBOX_PDB 0x005a6150
unsigned int __fastcall TESChallenge_GetCompleted(const unsigned char* self)
{
    return *(const unsigned int*)(self + 0x70) & 2;
}

// @fnv 0x005a6260
// src: COMMUNITY 0x005a6260
unsigned int __fastcall PlayerCharacter_GetCasinoDataList(char* thisPtr)
{
    return *reinterpret_cast<unsigned int*>(thisPtr + 0x610);
}

int __fastcall _FNV_GetFormType(void*);
void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_tlsFlag;
// Sets afReturnValue to 1.0 if apRefObject and apParam1 (when a reference form) share the same parent cell, otherwise 0.0, and returns true.
// @fnv 0x0059ee80
// src: XBOX_PDB 0x0059ee80
// pdb: Script::GetInSameCellConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptestref, prefcell, ptestcell
bool Script_GetInSameCellConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESObjectREFR* ptestref = 0;
    TESObjectCELL* prefcell;
    TESObjectCELL* ptestcell;
    if (apParam1)
    {
        switch (_FNV_GetFormType(apParam1))
        {
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x69:
            ptestref = (TESObjectREFR*)apParam1;
            break;
        }
    }
    prefcell = apRefObject ? apRefObject->GetParentCell() : 0;
    ptestcell = ptestref ? ptestref->GetParentCell() : 0;
    if (prefcell && ptestcell && prefcell == ptestcell)
        *afReturnValue = 1.0;
    if (g_tlsFlag)
        DebugLog("GetInSameCell >> %0.2f", *afReturnValue);
    return true;
}

struct XActor
{
    void* GetActorBase();
};
struct FUN_008b8290_shell
{
    int Actor_GetFactionRank(TESFaction*, bool);
};
int __fastcall _FNV_GetFormType(void*);

extern PlayerCharacter* g_thePlayer;
void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_tlsFlag;
// @fnv 0x0059fc50
// src: XBOX_PDB 0x0059fc50
// pdb: Script::GetFactionRankConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact, pactorbase, pfac
bool Script_GetFactionRankConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = -1.0;
    TESObjectREFR* pact = 0;
    if (apRefObject && ((unsigned char(__thiscall*)(void*))(*(void***)apRefObject)[0x40])(apRefObject))
        pact = apRefObject;
    if (!pact)
        return true;
    void* pactorbase = ((XActor*)pact)->GetActorBase();
    TESFaction* pfac = 0;
    if (apParam1 && _FNV_GetFormType(apParam1) == 8)
        pfac = (TESFaction*)apParam1;
    if (pact && pfac)
        *afReturnValue = (double)((FUN_008b8290_shell*)pact)->Actor_GetFactionRank(pfac, (void*)pact == (void*)g_thePlayer);
    if (g_tlsFlag)
        DebugLog("GetFactionRank >> %0.2f", *afReturnValue);
    return true;
}

void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_tlsFlag;
// Sets the return value to 0, then if the reference is valid and passes a check, queries its perk rank and sets the return value to 1 when the rank is nonzero.
// @fnv 0x005a4630
// src: XBOX_PDB 0x005a4630
// pdb: Script::HasPerkConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: bAlt, pactor, irank
bool Script_HasPerkConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject && ((unsigned char(__thiscall*)(void*))(*(void***)apRefObject)[0x40])(apRefObject))
    {
        int irank;
        void* pactor = apRefObject;
        bool bAlt = (apParam2 != 0) ? true : false;
        irank = ((unsigned char(__thiscall*)(void*, void*, bool))(*(void***)pactor)[0x128])(pactor, apParam1, bAlt);
        if (g_tlsFlag)
            DebugLog("Perk Rank >> %d", irank);
        if (irank)
            *afReturnValue = 1.0;
    }
    return true;
}

struct ActorH
{
    int GetReactionToActor(void*, bool*);
};
void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_tlsFlag;
// @fnv 0x005a46d0
// src: XBOX_RETAIL_PDB 0x005a46d0
// pdb: Script::GetFactionRelationConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarg, bcrime, pactor
bool Script_GetFactionRelationConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject && ((unsigned char(__thiscall*)(void*))(*(void***)apRefObject)[0x40])(apRefObject))
    {
        void* ptarg;
        bool bcrime;
        ActorH* pactor;
        pactor = (ActorH*)apRefObject;
        ptarg = apParam1;
        bcrime = false;
        *afReturnValue = (double)pactor->GetReactionToActor(ptarg, &bcrime);
        if (g_tlsFlag)
            DebugLog("Faction Relation  >> %d", (unsigned int)*afReturnValue);
    }
    return true;
}

// Exe 0x005a5270: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct TesconditionfunctionsOffset08View
{
    unsigned int GetFlags();
};
struct IC
{
    float GetConditionPercent(bool);
};
extern unsigned int DAT_011ca278;
extern double g_d100;
void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_tlsFlag;
// @fnv 0x005a5270
// src: XBOX_PDB 0x005a5270
// pdb: Script::GetWeaponHealthPercConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pweapon
bool Script_GetWeaponHealthPercConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    if (apRefObject && ((unsigned char(__thiscall*)(void*))(*(void***)apRefObject)[0x40])(apRefObject))
    {
        TESObjectREFR* pactor = apRefObject;
        IC* pweapon;
        if (((TES*)pactor)->GetLogDate())
        {
            void* pprocess = ((TES*)pactor)->GetLogDate();
            pweapon = ((IC * (__thiscall*)(void*))(*(void***)pprocess)[0x52])(pprocess);
            if (pweapon && ((TesconditionfunctionsOffset08View*)pweapon)->GetFlags() != DAT_011ca278)
                *afReturnValue = pweapon->GetConditionPercent(true);
            else
                *afReturnValue = g_d100;
        }
    }
    if (g_tlsFlag)
        DebugLog("GetWeaponHealthPerc >> %0.2f", *afReturnValue);
    return true;
}

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
namespace fnv_0059cf50 {
struct FormFlagRecord;
struct ScriptDefinition;

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4564
typedef char _sizecheck_ScriptLocals[sizeof(ScriptLocals) == 20 ? 1 : -1];
#endif
#line 4565

void __cdecl DebugLog(char const*, ...);
struct RefH
{
    bool GetDisabled();
};
struct fnv_005aa630
{
    static bool __cdecl Script_IsPendingDisabledReference(Actor*);
};
bool __cdecl Script_IsPendingEnabledReference(int);

extern __declspec(thread) bool DAT_01272268;

// @fnv 0x0059cf50
// src: XBOX_PDB 0x0059cf50
// pdb: Script::GetDisabledConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pScriptLocals
bool __cdecl Script_GetDisabledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    ScriptLocals* m_pScriptLocals = (ScriptLocals*)apParam1;
    if (apRefObject)
    {
        *afReturnValue = 0.0;
        if ((((RefH*)apRefObject)->GetDisabled() && !Script_IsPendingEnabledReference((int)apRefObject)) ||
            fnv_005aa630::Script_IsPendingDisabledReference((Actor*)apRefObject))
            *afReturnValue = 1.0;
    }
    else if (m_pScriptLocals)
    {
        *afReturnValue = (m_pScriptLocals->m_cFlags & 1) ? true : false;
    }
    if (DAT_01272268)
        DebugLog("GetDisabled >> %0.f", *afReturnValue);
    return true;
}
}  // namespace fnv_0059cf50

struct BGSDebris;
struct BGSExplosion;
struct BGSTextureSet;
struct BipedAnim;
struct CollisionComponent;
struct DestructionStageData;
struct IDebugText;

struct NiControllerSequence;
struct QueuedFile;
struct TESBoundObject;
struct TESFile;
struct TESKey;
struct TESModel;
struct TESModelTextureSwap;

struct TESFormList;
struct FileEntryList;

struct DistantTreeTextureInfo;
struct blob12
{
    char b[12];
};
struct LockExtraData
{
    int GetLockLevel(TESObjectREFR*);
    void SetLockLevel(int);
    int GetLevel(TESObjectREFR*);
    bool IsLocked();
    void SetLocked(bool);
    bool MeetsMinimumLockLevel();
    static int ConvertLockLevel(int);
    static int EnumToNumericValue(int);
    void Endian();
    unsigned char m_uiLockState;
    char _pad_1[3];
    TESKey* pKey;
    char cFlags;
    char _pad_9[3];
    unsigned int m_uiLockDifficulty;
    unsigned int m_uiLockValue;
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4647
typedef char _sizecheck_REFR_LOCK[sizeof(LockExtraData) == 20 ? 1 : -1];
#endif
#line 4648

typedef char _sizecheck_TESMagicTargetForm[sizeof(TESMagicTargetForm) == 1 ? 1 : -1];

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4651
typedef char _sizecheck_BGSDestructibleObjectForm[sizeof(BGSDestructibleObjectForm) == 8 ? 1 : -1];
#endif
#line 4652

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 4653
typedef char _sizecheck_BGSOpenCloseForm[sizeof(BGSOpenCloseForm) == 4 ? 1 : -1];
#endif
#line 4654

void __cdecl DebugLog(char const*, ...);
int __fastcall _FNV_GetFormType(TESForm*);
extern __declspec(thread) bool bPrintConditionDebug;
struct P01RefA
{
    LockExtraData* GetLock();
};
struct P01ObjA
{
    TESForm* GetNext();
};

struct P01TermA
{
    bool BGSTerminal_IsUnlocked_00501ae0(TESObjectREFR*);
};
// @fnv 0x0059d010
// src: XBOX_PDB 0x0059d010
// pdb: Script::GetLockedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pLock, pterm
bool Script_GetLockedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject)
    {
        LockExtraData* pLock = ((P01RefA*)apRefObject)->GetLock();
        if (pLock)
        {
            if (pLock->MeetsMinimumLockLevel())
                *afReturnValue = 2.0;
            else if (pLock->IsLocked())
                *afReturnValue = 1.0;
        }
        else if (_FNV_GetFormType(((P01ObjA*)apRefObject)->GetNext()) == 0x17)
        {
            if (((PlayerCharacter*)g_thePlayer)->GetTerminalAccessResult(apRefObject) == 2)
            {
                *afReturnValue = 2.0;
            }
            else
            {
                P01TermA* pNextTerm = (P01TermA*)((P01ObjA*)apRefObject)->GetNext();
                if (!pNextTerm->BGSTerminal_IsUnlocked_00501ae0(apRefObject))
                    *afReturnValue = 1.0;
            }
        }
    }
    if (bPrintConditionDebug)
        DebugLog("GetLocked >> %0.f", *afReturnValue);
    return true;
}

void __cdecl DebugLog(char const*, ...);
extern __declspec(thread) bool bPrintConditionDebug;
// Sets the return value to 1.0 if the quest passed in apParam1 is enabled, otherwise 0.0, and logs it when condition debug printing is on.
// @fnv 0x0059e320
// src: XBOX_PDB 0x0059e320
// pdb: Script::GetQuestRunningConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pQuest
bool Script_GetQuestRunningConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESQuest* pQuest = apParam1 ? (TESQuest*)apParam1 : 0;
    if (pQuest && pQuest->GetEnabled())
        *afReturnValue = 1.0;
    if (bPrintConditionDebug)
        DebugLog("GetQuestRunning >> %0.2f", *afReturnValue);
    return true;
}

void __cdecl DebugLog(char const*, ...);


struct FNStub
{
    const char* GetFullName();
};
struct TLSDebugData
{
    unsigned char pad[0x268];
    bool bLog;
};
extern __declspec(thread) TLSDebugData g_tlsDebugData;
// Reads a reputation value for the given type from arg1 into result and logs it when TLS debug logging is enabled; returns true.
// @fnv 0x005a5bd0
// src: EXE 0x005a5bd0
bool __cdecl Cmd_GetReputation_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    TESReputation* pReputationData = (TESReputation*)arg1;
    {
        ReputationType eReputationType = (ReputationType)(int)arg2;
        if (pReputationData)
        {
            result = pReputationData->GetUnsignedIntegerPointer(eReputationType);
            if (g_tlsDebugData.bLog)
                DebugLog("GetReputation: %s >> %0.2f", ((FNStub*)((char*)pReputationData + 0x18))->GetFullName(),
                         result);
        }
    }
    return true;
}

namespace fnv_005a5cb0 {
extern __declspec(thread) bool g_bReputationDebugLog;
struct FNStub
{
    const char* GetFullName();
};
struct ReputationStub
{
    char TESReputation_GetReputationThreshold(unsigned char);
};
void __cdecl DebugLog(const char*, ...);

// @fnv 0x005a5cb0
// src: EXE 0x005a5cb0
bool __cdecl Cmd_GetReputationThreshold_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    ReputationStub* pRep = (ReputationStub*)arg1;
    unsigned int bHigh = (unsigned int)arg2;
    if (pRep)
    {
        result = pRep->TESReputation_GetReputationThreshold(bHigh);
        if (g_bReputationDebugLog)
            DebugLog("GetReputation: %s >> %0.2f", ((FNStub*)((char*)pRep + 0x18))->GetFullName(), result);
    }
    return true;
}
}  // namespace fnv_005a5cb0

// Exe 0x0059c380: unit-local Interface view; declarations and layout are preserved.
struct TesconditionfunctionsInterfaceView
{
    enum enumMenus
    {
        kMenuNone = 0
    };
    static bool __cdecl IsSaveLoadActive();
    static bool __cdecl GetSelectedTargetIndex(enumMenus id);
    static bool __cdecl IsMenuActive(enumMenus id, unsigned int flag);
};
extern unsigned char DAT_011cab24;
void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern unsigned char g_tlsDebugFlags[0x300];

// @fnv 0x0059c380
// src: XBOX_RETAIL_PDB 0x0059c380
// pdb: Script::GetMenuModeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: eMenuMode
bool __cdecl Script_GetMenuModeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TesconditionfunctionsInterfaceView::enumMenus eMenuId = (TesconditionfunctionsInterfaceView::enumMenus)(int)apParam1;
    if (eMenuId == 0)
    {
        *afReturnValue = (double)TesconditionfunctionsInterfaceView::IsSaveLoadActive();
    }
    else if (DAT_011cab24)
    {
        if (TesconditionfunctionsInterfaceView::GetSelectedTargetIndex(eMenuId))
            *afReturnValue = 1.0;
    }
    else
    {
        if (TesconditionfunctionsInterfaceView::IsMenuActive(eMenuId, 0))
            *afReturnValue = 1.0;
    }
    if (g_tlsDebugFlags[0x268])
        DebugLog("MenuMode %d >> %0.2f", eMenuId, *afReturnValue);
    return true;
}

namespace fnv_005a3180 {

void __cdecl DebugLog(char const*, ...);
__declspec(thread) extern unsigned char g_tlsDebugFlags[0x300];
struct PCH
{
    bool HasCombatState();
};

extern PlayerCharacter* g_thePlayer;

// Sets the return value to 1.0 if the reference is an actor in combat, or to the player's combat check result, and logs the state when debug flags are set.
// @fnv 0x005a3180
// src: XBOX_RETAIL_PDB 0x005a3180
// pdb: Script::IsInCombatConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact, bsearch
bool __cdecl Script_IsInCombatConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    Actor* pact = 0;
    if (apRefObject && apRefObject->IsActor())
        pact = (Actor*)apRefObject;
    if (pact && ((PCH*)pact)->HasCombatState())
        *afReturnValue = 1.0;
    bool bsearch = false;
    if ((PlayerCharacter*)pact == g_thePlayer)
        *afReturnValue = (double)((ConditionPlayerCharacter*)g_thePlayer)->CheckCombatState(&bsearch);
    if (g_tlsDebugFlags[0x268])
    {
        if (*afReturnValue != 0.0)
            DebugLog("%s is in combat", TESFullName::GetFullName((TESForm*)pact));
        else
            DebugLog("%s is not in combat", TESFullName::GetFullName((TESForm*)pact));
    }
    return true;
}
}  // namespace fnv_005a3180

bool __cdecl Script_SameFactionConditionFunction(TESObjectREFR* reference, void* arg1, void* arg2, double& result);

// @fnv 0x0059d3a0
// src: EXE 0x0059d3a0
// pdb: Script::SameFactionAsPCConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_SameFactionAsPC_Eval(void* apReference, void* apUnused, void* apUnused2, double* result)
{
    return Script_SameFactionConditionFunction((TESObjectREFR*)apReference, g_thePlayer, 0, *result);
}

struct ConditionWeather : TESWeather
{
    bool GetFlag();
};

// @fnv 0x0059eb40
bool __thiscall ConditionWeather::GetFlag()
{
    return (ucWeatherData[11] & 8) != 0;
}

extern bool __cdecl Script_GetIsClassConditionFunction(PlayerCharacter* reference, void* arg1, void* arg2, double& result);

// @fnv 0x0059f730
// src: EXE 0x0059f730
// pdb: Script::GetPCIsClassConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_GetPCIsClass_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    return Script_GetIsClassConditionFunction(g_thePlayer, arg1, arg2, result);
}

bool __cdecl Script_GetIsRaceConditionFunction(PlayerCharacter* reference, void* arg1, void* arg2, double& result);
// @fnv 0x0059f750
// src: EXE 0x0059f750
// pdb: Script::GetPCIsRaceConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_GetPCIsRace_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    return Script_GetIsRaceConditionFunction(g_thePlayer, arg1, arg2, result);
}

extern NiFixedString* DAT_011c61b4;

// @fnv 0x005a07f0
// src: XBOX_PDB 0x005a07f0
NiFixedString* FixedStrings_QBip01Spine()
{
    return DAT_011c61b4;
}





// @fnv 0x005a2310
bool ConditionFaction::IsFlag20Set() const
{
    return data.iFlags & 0x20 ? true : false;
}

// @fnv 0x005a2a50
// src: EXE 0x005a2a50
bool __cdecl Cmd_Shared_Eval_5a2a50(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    return true;
}



__declspec(thread) unsigned char g_DebugTimePassingFlag;

void __cdecl DebugLog(char const*, ...);

// Sets afReturnValue to 1.0 when the player is sleeping or resting, logs whether time is passing if the debug flag is set, and returns true.
// @fnv 0x005a2c70
// src: XBOX_PDB 0x005a2c70
// pdb: Script::IsTimePassingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsTimePassingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (((PlayerCharacter*)g_thePlayer)->IsSleepingOrResting())
    {
        afReturnValue = 1.0;
    }

    if (g_DebugTimePassingFlag)
    {
        if (afReturnValue != 0.0)
        {
            DebugLog("Time is passing");
        }
        else
        {
            DebugLog("Time is not passing");
        }
    }

    return true;
}

extern int DAT_0119f344;

// @fnv 0x005a3650
// src: EXE 0x005a3650
bool __cdecl Cmd_WhichServiceMenu_Eval(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    afReturnValue = *(int*)&DAT_0119f344;
    return true;
}



// Sets afReturnValue to 1.0 when the player fails the check FUN_004eaf60, otherwise leaves it at 0.0, and returns true.
// @fnv 0x005a3d00
// src: XBOX_PDB 0x005a3d00
// pdb: Script::IsPC1stPersonConditionFunction | TESConditionFunctions.obj | debug, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsPC1stPersonConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (!((ConditionPlayerCharacter*)g_thePlayer)->IsDisabledForConditions())
        afReturnValue = 1.0;
    return 1;
}



// @fnv 0x005a4910
unsigned int ConditionPlayerCharacter::GetFieldD68() const
{
    return *reinterpret_cast<const unsigned int*>(unkD68);
}

extern bool DAT_011dbe50;

// @fnv 0x005a50e0
// src: XBOX_PDB 0x005a50e0
bool __cdecl ConcussionEffect_GetCheckingConcussions()
{
    return DAT_011dbe50;
}

struct FUN_005a5b10_Class
{
    unsigned int* GetFieldPointer();
};

// @fnv 0x005a5b10
unsigned int* FUN_005a5b10_Class::GetFieldPointer()
{
    return *(unsigned int**)((char*)this + 0x103b0);
}



// @fnv 0x005a6050
unsigned char __thiscall ConditionPlayerCharacter::GetField()
{
    return unkE1C[0x1c];
}

extern bool __cdecl Script_SameRaceConditionFunction(void* ref, void* arg1, void* arg2, void* arg3);

// @fnv 0x0059d3c0
// src: EXE 0x0059d3c0
// pdb: Script::SameRaceAsPCConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_SameRaceAsPC_Eval(void* ref, void* arg1, void* arg2, double& result)
{
    return Script_SameRaceConditionFunction(ref, g_thePlayer, 0, &result);
}

// Sets afReturnValue to 1.0 if apRefObject is an actor, otherwise 0.0, and returns true.
// @fnv 0x005a39d0
// src: XBOX_PDB 0x005a39d0
// pdb: Script::IsActorConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsActorConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject->IsActor())
        afReturnValue = 1.0;
    return true;
}

namespace fnv_005a3b90 {

// Sets *result to 1.0 if object's next form is a talking activator whose temp ref equals reference, otherwise 0.0; always returns true.
// @fnv 0x005a3b90
// src: XBOX_RETAIL_PDB 0x005a3b90 (was EXE)
// pdb: Script::GetTalkingActivatorActorConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact, pTalkingact
bool __cdecl Script_GetTalkingActivatorActorConditionFunction(TESObject* apRefObject, TESObjectREFR* reference, TESObjectREFR* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESObjectREFR* pRef = reference;
    if (apRefObject && apRefObject->GetNext()->GetFormType() == 0x16)
    {
        TESObjectREFR* next = reinterpret_cast<TESObjectREFR*>(apRefObject->GetNext());
        if (reinterpret_cast<const BGSTalkingActivator*>(next)->GetTempRef() == pRef)
            *afReturnValue = 1.0;
    }
    return true;
}
}  // namespace fnv_005a3b90

// Sets *result to 0.0 if arg0 is null or equals arg1, otherwise 1.0, and returns true.
// @fnv 0x005a4210
// src: EXE 0x005a4210
bool __cdecl Cmd_Exists_Eval(void* apFirst, void* apSecond, void* apUnused, double* apfResult)
{
    void* tmp = apSecond;
    if (apFirst == 0 || apFirst == tmp)
    {
        *apfResult = 0.0;
    }
    else
    {
        *apfResult = 1.0;
    }
    return true;
}

struct FUN_0059e7d0_Class
{
    bool __thiscall TESWeather_IsPleasant();
};

// @fnv 0x0059e7d0
// src: XBOX_PDB 0x0059e7d0
bool __thiscall FUN_0059e7d0_Class::TESWeather_IsPleasant()
{
    return (((unsigned char*)((char*)this + 0xeb))[0] & 1) != 0;
}

struct FUN_0059e8c0_Class
{
    unsigned char padding[0xeb];
    unsigned char flag;
    bool __thiscall IsFlag2Set();
};

// @fnv 0x0059e8c0
bool __thiscall FUN_0059e8c0_Class::IsFlag2Set()
{
    return (flag & 2) != 0;
}

struct FUN_0059f610Class
{
    unsigned char padding[0x70];
    unsigned int m_flag;
    bool TESRace_GetPlayable();
};

// @fnv 0x0059f610
// src: XBOX_PDB 0x0059f610
bool FUN_0059f610Class::TESRace_GetPlayable()
{
    return (m_flag & 1) ? true : false;
}



// @fnv 0x005a03d0
unsigned char __thiscall ConditionPlayerCharacter::GetConditionFlags()
{
    return m_ucValueAt680;
}



// @fnv 0x005a20b0
int ConditionPlayerCharacter::GetField6dc()
{
    return layoutPadding6C4[6];
}



// @fnv 0x005a21d0
bool ConditionFaction::IsFlag40Set()
{
    return (data.iFlags & 0x40) ? true : false;
}



// Sets result to zero, then stores the player's value from GetActionObjectItemId into result and returns true.
// @fnv 0x005a3af0
// src: XBOX_RETAIL_PDB 0x005a3af0 (was EXE)
// pdb: Script::GetLastPlayerActionConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetLastPlayerActionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = ((ConditionPlayerCharacter*)g_thePlayer)->GetActionObjectItemId();
    return true;
}

struct FUN_005a4b40Class
{
    unsigned char padding[0x13c];
    unsigned int m_val;
    unsigned int Actor_GetMinorCrimesNumber();
};

// @fnv 0x005a4b40
// src: XBOX_PDB 0x005a4b40
unsigned int FUN_005a4b40Class::Actor_GetMinorCrimesNumber()
{
    return m_val;
}


// The crime counter uses the Actor flags storage but has its own entry point.
struct ConditionActorCrime : Actor
{
    unsigned int GetMaskedCrimeCount() const;
};

// @fnv 0x005a4c00
unsigned int ConditionActorCrime::GetMaskedCrimeCount() const
{
    return iMajorCrimes & 0x3fffffff;
}

struct FUN_005a5bb0Class
{
    unsigned char padding[0x1b1];
    unsigned char flag;
    unsigned char __thiscall Actor_GetForceHitReaction();
};

// @fnv 0x005a5bb0
// src: XBOX_PDB 0x005a5bb0
unsigned char __thiscall FUN_005a5bb0Class::Actor_GetForceHitReaction()
{
    return flag;
}

class BGSListForm;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESAmmo;
class TESBoundObject;
class TESContainer;
class TESFile;
class TESLevItem;
namespace fnv_0059d8e0 {
struct BipedAnim;
struct InventoryIterator;


struct IndexedPointerCollection;

struct TESFormList;

struct blob12
{
    char b[12];
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 5237
typedef char _sizecheck_InventoryChanges[sizeof(InventoryChanges) == 20 ? 1 : -1];
#endif
#line 5238

struct TLSConsoleData
{
    char pad[0x268];
    bool bConsoleOutput;
};
extern __declspec(thread) TLSConsoleData g_tlsData;

void DebugLog(const char*, ...);
int FUN_00ec7d40(int);
TESContainer* __fastcall TESObjectREFR_HasContainer(TESObjectREFR*);
int __fastcall FNV_GetFormType(TESForm*);

struct FUN_008256d0_list
{
    bool FUN_008256d0();
    TESForm** FUN_006815c0();
    FUN_008256d0_list* FUN_00726070();
};

// @fnv 0x0059d8e0
// src: XBOX_PDB 0x0059d8e0
// pdb: Script::GetItemCountConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pobject, ptarget, pchange, pform, plist, pformlist, pcheckform
bool Script_GetItemCountConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESForm* pobject;
    TESObjectREFR* ptarget = apRefObject;
    TESForm* pform = (TESForm*)apParam1;
    if (!TESObjectREFR_HasContainer(ptarget))
    {
        if (g_tlsData.bConsoleOutput)
            DebugLog("Calling Reference is not a Container Object");
        return true;
    }
    pobject = 0;
    if (pform && pform->IsActor_InEditor())
        pobject = (TESForm*)apParam1;
    InventoryChanges* pchange = ptarget ? InventoryChanges::CreateForReference(ptarget) : 0;
    if (pchange)
    {
        if (pobject)
        {
            *afReturnValue = FUN_00ec7d40(pchange->GetObjectCount((int)pobject));
        }
        else if (pform && FNV_GetFormType(pform) == 0x55)
        {
            TESForm* pformlist = pform;
            FUN_008256d0_list* pCurrentElementNext = (FUN_008256d0_list*)((Script*)pformlist)->GetHeader();
            while (pCurrentElementNext && !pCurrentElementNext->FUN_008256d0())
            {
                TESForm* pEntryForm = *pCurrentElementNext->FUN_006815c0();
                pCurrentElementNext = pCurrentElementNext->FUN_00726070();
                if (pEntryForm->IsActor_InEditor())
                    *afReturnValue += FUN_00ec7d40(pchange->GetObjectCount((int)pEntryForm));
            }
        }
    }
    if (g_tlsData.bConsoleOutput)
        DebugLog("GetItemCount >> %0.2f", *afReturnValue);
    return true;
}
}  // namespace fnv_0059d8e0

struct BGSListForm;
struct BGSLoadFormBuffer;
struct BGSSaveFormBuffer;
struct InventoryIterator;

struct IndexedPointerCollection;
struct TESAmmo;
struct TESBoundObject;
struct TESContainer;
struct TESFile;
struct TESLevItem;


#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 5317
typedef char _sizecheck_InventoryChanges[sizeof(InventoryChanges) == 20 ? 1 : -1];
#endif
#line 5318


struct FUN_0059da90_List
{
    FUN_0059da90_List* GetNext();
    TESForm** _ref_006815c0();
};

void DebugLog(const char*, ...);
extern __declspec(thread) unsigned char FUN_0059da90_tls[0x269];
// @fnv 0x0059da90
// src: XBOX_PDB 0x0059da90
// pdb: Script::GetEquippedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarget, pform, plist, plistform, pchange, pobject
bool __cdecl Script_GetEquippedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* ptarget;
    TESForm* pform;
    FUN_0059da90_List* pCurrentElementNext;
    afReturnValue = 0;
    ptarget = 0;
    if (apRefObject && apRefObject->IsActor())
        ptarget = (Actor*)apRefObject;
    pform = (TESForm*)apParam1;
    if (ptarget && pform)
    {
        pCurrentElementNext = 0;
        if (((TESForm*)pform)->_FNV_GetFormType() == 0x55)
        {
            BGSListForm* plistform = (BGSListForm*)pform;
            pCurrentElementNext = (FUN_0059da90_List*)((Script*)plistform)->GetHeader();
            pform = *pCurrentElementNext->_ref_006815c0();
        }
        while (pform)
        {
            if (pform->IsActor_InEditor())
            {
                InventoryChanges* pchange = InventoryChanges::CreateForReference((TESObjectREFR*)ptarget);
                if (pchange)
                {
                    TESBoundObject* pobject = (TESBoundObject*)pform;
                    if (pchange->GetExtraDataListForObject(reinterpret_cast<::TESBoundObject*>(pobject), false))
                    {
                        afReturnValue = 1;
                        break;
                    }
                }
            }
            if (pCurrentElementNext)
                pCurrentElementNext = pCurrentElementNext->GetNext();
            if (pCurrentElementNext)
                pform = *pCurrentElementNext->_ref_006815c0();
            else
                pform = 0;
        }
    }
    if (FUN_0059da90_tls[0x268])
        DebugLog("GetEquipped >> %0.2f", afReturnValue);
    return true;
}


struct PCH
{
    bool HasCombatState();
};
struct FUN_00992640_s
{
    bool CombatManager_GetWantToHelpTarget(Actor*, Actor*);
};
extern void* BGSSaveLoadGlobalDataWorldspacePtr;
void DebugLog(const char*, ...);
extern __declspec(thread) bool g_bShowConditionDebug;
#include "../../include/FIGHT_REACTION.h"
struct ActorVStand
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual FIGHT_REACTION GetFightReaction(Actor*, int);
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void* GetCombatController();
};
// @fnv 0x0059ed30
// src: XBOX_PDB 0x0059ed30
// pdb: Script::GetShouldAttackConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact, pactor, ainumber, bcombat, aidisp, ereaction, bcrime, idispcombat, ireaction
bool Script_GetShouldAttackConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    int ainumber = 0;
    Actor* pactor = 0;
    if (apParam1)
    {
        switch (static_cast<int>(((TESForm*)apParam1)->FUN_00401170()))
        {
        case 0x3b:
        case 0x3c:
            pactor = (Actor*)apParam1;
        }
    }
    Actor* pact9 = 0;
    if (apRefObject && ((ActorVStand*)apRefObject)->IsActor())
        pact9 = (Actor*)apRefObject;
    if (pact9 && pactor)
    {
        bool m_bCombatState = ((PCH*)pactor)->HasCombatState();
        FIGHT_REACTION ereaction;
        int kIreaction;
        int aidisp8 = 0;
        ereaction = ((ActorVStand*)pact9)->GetFightReaction(pactor, 0);
        bool bcrime = false;
        if (m_bCombatState && ((ActorVStand*)pactor)->GetCombatController() &&
            ((FUN_00992640_s*)BGSSaveLoadGlobalDataWorldspacePtr)->CombatManager_GetWantToHelpTarget(pact9, pactor))
            return true;
        int idispcombat = 0;
        kIreaction = 0;
        if (((Actor*)pact9)->IsHostileToActor(pactor, 0, &kIreaction, false))
            ainumber = 100;
        *afReturnValue = ainumber;
    }
    if (g_bShowConditionDebug)
        DebugLog("GetShouldAttack >> %i", ainumber);
    return true;
}



int _strnicmp(const char*, const char*, unsigned int);
void DebugLog(const char*, ...);
extern TESObjectREFR* DAT_011caaf4;
extern TESObjectCELL* DAT_011caaf8;
extern float DAT_011caafc;
struct FUN_0059ef60_TLS
{
    char pad[0x268];
    bool bDebugOutput;
};
extern __declspec(thread) FUN_0059ef60_TLS g_FUN_0059ef60_TLS;

// @fnv 0x0059ef60
// src: EXE 0x0059ef60
// pdb: Script::GetInCellConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pcell, pref, prefcell
bool Cmd_Shared_Eval_59ef60(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESObjectCELL* pcell = 0;
    if (apParam1 && ((TESForm*)apParam1)->_FNV_GetFormType() == 0x39)
        pcell = (TESObjectCELL*)apParam1;
    TESObjectREFR* pref = 0;
    if (apParam2)
    {
        switch (static_cast<int>(((TESForm*)apParam2)->_FNV_GetFormType()))
        {
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x69:
            pref = (TESObjectREFR*)apParam2;
            break;
        }
    }
    if (!pref)
        pref = apRefObject;
    if (pref)
    {
        if (pref == DAT_011caaf4 && DAT_011caaf8 == pcell)
        {
            *afReturnValue = DAT_011caafc;
        }
        else
        {
            TESObjectCELL* prefcell = pref ? pref->GetParentCell() : 0;
            if (prefcell && pcell)
            {
                if (!_strnicmp(((TESForm*)prefcell)->GetName(), ((TESForm*)pcell)->GetName(),
                               ((BGSCameraPath*)pcell)->HasNameForWarning()))
                    *afReturnValue = 1.0;
            }
            DAT_011caaf4 = pref;
            DAT_011caaf8 = pcell;
            DAT_011caafc = (float)*afReturnValue;
        }
    }
    if (g_FUN_0059ef60_TLS.bDebugOutput)
        DebugLog("GetInCell >> %0.2f", *afReturnValue);
    return true;
}

float GetDirectionAngle(const NiPoint3&);
void DebugLog(const char*, ...);
extern double DAT_0101ff58;
extern const double DAT_0102f248;
struct FUN_005a0410_TLS
{
    char padding[0x268];
    bool bShowDebug;
};
__declspec(thread) FUN_005a0410_TLS g_tls_005a0410;

// Computes the angle from the reference to the target reference, normalizes it into range, scales it, and optionally logs it.
// @fnv 0x005a0410
// src: XBOX_PDB 0x005a0410
// pdb: Script::GetHeadingAngleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmobile, ptarget, ftargetAngle, headingToTarget
bool Script_GetHeadingAngleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0;
    MobileObject* pmobile = 0;
    if (apRefObject && apRefObject->IsMobileObject())
        pmobile = (MobileObject*)apRefObject;
    TESObjectREFR* ptarget = (TESObjectREFR*)apParam1;
    if (pmobile && ptarget)
    {
        NiPoint3 headingToTarget = *static_cast<const TESObjectREFR*>(ptarget)->GetPos() - *static_cast<const MobileObject*>(pmobile)->GetPos();
        float ftargetAngle = GetDirectionAngle(headingToTarget);
        *afReturnValue = ftargetAngle - pmobile->GetCurrentTargetDistance(false);
        while (*afReturnValue < DAT_0101ff58)
            *afReturnValue += (double)6.2831855f;
        while (*afReturnValue > (double)3.1415927f)
            *afReturnValue -= (double)6.2831855f;
        *afReturnValue *= DAT_0102f248;
    }
    if (g_tls_005a0410.bShowDebug)
        DebugLog("Heading Angle: %0.2f", *afReturnValue);
    return true;
}

class NiColor;
namespace fnv_0059d400 {


struct FactionReaction
{
    TESFaction* pFaction;
    char m_ucRank;
};
struct ContNode
{
    FactionReaction* m_item;
    ContNode* m_next;
    FactionReaction** _ref_006815c0();
};
bool __fastcall FUN_008256d0(ContNode*);
ContNode* __fastcall FUN_00726070(ContNode*);


struct XActor
{
    void* GetActorBase();
};
struct SF_Ref
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
};
void DebugLog(const char*, ...);
extern __declspec(thread) bool g_bConditionDebugOutput;

// @fnv 0x0059d400
// src: XBOX_PDB 0x0059d400
// pdb: Script::SameFactionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactorbase1, pact, pactorbase2, pacttar, plist, pfac1
bool Script_SameFactionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    XActor* pact = 0;
    if (apRefObject && ((SF_Ref*)apRefObject)->IsActor())
        pact = (XActor*)apRefObject;
    XActor* pacttar = (XActor*)apParam1;
    if (!pact || !pacttar)
        return true;
    void* pactorbase1 = pact->GetActorBase();
    void* pactorbase2 = pacttar->GetActorBase();
    if (pactorbase1 && pactorbase2)
    {
        TESFaction* pfac1 = 0;
        ContNode* pCurrentElementNext = (ContNode*)((TESRegion*)((char*)pactorbase1 + 0x30))->GetDiffuseColor();
        while (pCurrentElementNext && !FUN_008256d0(pCurrentElementNext) && afReturnValue != 1.0)
        {
            pfac1 = (*pCurrentElementNext->_ref_006815c0())->pFaction;
            if (pfac1 && ((TESActorBaseData*)((char*)pactorbase2 + 0x30))
                                 ->GetFactionRank(pfac1, pacttar == (XActor*)g_thePlayer) != -1)
                afReturnValue = 1.0;
            pCurrentElementNext = FUN_00726070(pCurrentElementNext);
        }
    }
    if (g_bConditionDebugOutput)
        DebugLog("SameFaction >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059d400

namespace fnv_0059d610 {


void __cdecl _DebugLog(const char*, ...);
__declspec(thread) bool g_bDebugLogEnabled;
// Sets result to 1.0 if reference and actor1 are both NPCs of form type 0x2a with equal sex, logs the value, and returns true.
// @fnv 0x0059d610
// src: XBOX_PDB 0x0059d610
// pdb: Script::SameSexConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc1, pnpc2
bool __cdecl Script_SameSexConditionFunction(TESObject* apRefObject, TESObject* apParam1, TESObject* apParam2, double& afReturnValue)
{
    TESNPC* pnpc1;
    TESNPC* pnpc2;
    afReturnValue = 0.0;
    pnpc1 = 0;
    if (apRefObject)
    {
        if (((TESForm*)apRefObject->GetNext())->_FNV_GetFormType() == 0x2a)
        {
            pnpc1 = (TESNPC*)apRefObject->GetNext();
        }
    }
    pnpc2 = 0;
    if (apParam1)
    {
        if (((TESForm*)apParam1->GetNext())->_FNV_GetFormType() == 0x2a)
        {
            pnpc2 = (TESNPC*)apParam1->GetNext();
        }
    }
    if (pnpc1 && pnpc2 && pnpc1->TESActorBase::GetSex() == pnpc2->TESActorBase::GetSex())
    {
        afReturnValue = 1.0;
    }
    if (g_bDebugLogEnabled)
    {
        _DebugLog("SameSex >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059d610

namespace fnv_0059d6e0 {
struct DetRefV
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual bool IsActor();
};
struct DetProcV
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18c();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19c();
    virtual void v1a0();
    virtual void v1a4();
    virtual void v1a8();
    virtual void v1ac();
    virtual void v1b0();
    virtual void v1b4();
    virtual void v1b8();
    virtual void v1bc();
    virtual void v1c0();
    virtual void v1c4();
    virtual void v1c8();
    virtual void v1cc();
    virtual void v1d0();
    virtual void v1d4();
    virtual void v1d8();
    virtual void v1dc();
    virtual void v1e0();
    virtual void v1e4();
    virtual void v1e8();
    virtual void v1ec();
    virtual void v1f0();
    virtual void v1f4();
    virtual void v1f8();
    virtual void v1fc();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20c();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21c();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v22c();
    virtual void v230();
    virtual void v234();
    virtual void v238();
    virtual void v23c();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24c();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25c();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26c();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27c();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28c();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29c();
    virtual void v2a0();
    virtual void v2a4();
    virtual void v2a8();
    virtual void v2ac();
    virtual void v2b0();
    virtual void v2b4();
    virtual void v2b8();
    virtual void v2bc();
    virtual void v2c0();
    virtual void v2c4();
    virtual void v2c8();
    virtual void v2cc();
    virtual void v2d0();
    virtual void v2d4();
    virtual void v2d8();
    virtual void v2dc();
    virtual void v2e0();
    virtual void v2e4();
    virtual void v2e8();
    virtual void v2ec();
    virtual void v2f0();
    virtual void v2f4();
    virtual void v2f8();
    virtual void v2fc();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void v30c();
    virtual void v310();
    virtual void v314();
    virtual void v318();
    virtual void v31c();
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v32c();
    virtual void v330();
    virtual void v334();
    virtual void v338();
    virtual void v33c();
    virtual void v340();
    virtual void v344();
    virtual void v348();
    virtual void v34c();
    virtual void v350();
    virtual void v354();
    virtual void v358();
    virtual void v35c();
    virtual void v360();
    virtual void v364();
    virtual void v368();
    virtual void v36c();
    virtual void v370();
    virtual void v374();
    virtual void v378();
    virtual void v37c();
    virtual void v380();
    virtual void v384();
    virtual void v388();
    virtual void v38c();
    virtual void v390();
    virtual void v394();
    virtual void v398();
    virtual void v39c();
    virtual void v3a0();
    virtual void v3a4();
    virtual void v3a8();
    virtual void v3ac();
    virtual void v3b0();
    virtual void v3b4();
    virtual void v3b8();
    virtual void v3bc();
    virtual void v3c0();
    virtual void v3c4();
    virtual void v3c8();
    virtual void v3cc();
    virtual void v3d0();
    virtual void v3d4();
    virtual void v3d8();
    virtual void v3dc();
    virtual void v3e0();
    virtual void v3e4();
    virtual void v3e8();
    virtual void v3ec();
    virtual void v3f0();
    virtual void v3f4();
    virtual void v3f8();
    virtual void v3fc();
    virtual void v400();
    virtual void v404();
    virtual void v408();
    virtual void v40c();
    virtual void v410();
    virtual void v414();
    virtual void v418();
    virtual void v41c();
    virtual void v420();
    virtual void v424();
    virtual void v428();
    virtual void v42c();
    virtual void v430();
    virtual void v434();
    virtual void v438();
    virtual void v43c();
    virtual void v440();
    virtual void v444();
    virtual void v448();
    virtual void v44c();
    virtual void v450();
    virtual void v454();
    virtual void v458();
    virtual void v45c();
    virtual void v460();
    virtual void v464();
    virtual void v468();
    virtual void v46c();
    virtual void v470();
    virtual void v474();
    virtual void v478();
    virtual void v47c();
    virtual void v480();
    virtual void v484();
    virtual void v488();
    virtual void v48c();
    virtual void v490();
    virtual void v494();
    virtual void v498();
    virtual void v49c();
    virtual void v4a0();
    virtual void v4a4();
    virtual void v4a8();
    virtual void v4ac();
    virtual void v4b0();
    virtual void v4b4();
    virtual void v4b8();
    virtual void v4bc();
    virtual void v4c0();
    virtual void v4c4();
    virtual void v4c8();
    virtual void v4cc();
    virtual void v4d0();
    virtual void v4d4();
    virtual void v4d8();
    virtual void v4dc();
    virtual void v4e0();
    virtual void v4e4();
    virtual void v4e8();
    virtual void v4ec();
    virtual void v4f0();
    virtual void v4f4();
    virtual void v4f8();
    virtual void v4fc();
    virtual void v500();
    virtual void v504();
    virtual void v508();
    virtual void v50c();
    virtual void v510();
    virtual void v514();
    virtual void v518();
    virtual void v51c();
    virtual void v520();
    virtual void v524();
    virtual void v528();
    virtual void v52c();
    virtual void v530();
    virtual void v534();
    virtual void v538();
    virtual void v53c();
    virtual void v540();
    virtual void v544();
    virtual void v548();
    virtual void v54c();
    virtual void v550();
    virtual void v554();
    virtual void v558();
    virtual void v55c();
    virtual void v560();
    virtual void v564();
    virtual void v568();
    virtual void v56c();
    virtual void v570();
    virtual void v574();
    virtual void v578();
    virtual void v57c();
    virtual void v580();
    virtual void v584();
    virtual void v588();
    virtual void v58c();
    virtual void v590();
    virtual void v594();
    virtual void v598();
    virtual void v59c();
    virtual void v5a0();
    virtual void v5a4();
    virtual void v5a8();
    virtual void v5ac();
    virtual void v5b0();
    virtual void v5b4();
    virtual void v5b8();
    virtual void v5bc();
    virtual void v5c0();
    virtual void v5c4();
    virtual void v5c8();
    virtual void v5cc();
    virtual void v5d0();
    virtual void v5d4();
    virtual void v5d8();
    virtual void v5dc();
    virtual void v5e0();
    virtual void v5e4();
    virtual void v5e8();
    virtual void v5ec();
    virtual void v5f0();
    virtual void v5f4();
    virtual void v5f8();
    virtual void v5fc();
    virtual void v600();
    virtual void v604();
    virtual void v608();
    virtual void v60c();
    virtual void v610();
    virtual void v614();
    virtual void v618();
    virtual void v61c();
    virtual void v620();
    virtual void v624();
    virtual void v628();
    virtual void v62c();
    virtual void v630();
    virtual void v634();
    virtual void v638();
    virtual void v63c();
    virtual void v640();
    virtual void v644();
    virtual void v648();
    virtual void v64c();
    virtual void v650();
    virtual void v654();
    virtual void v658();
    virtual void v65c();
    virtual void v660();
    virtual void v664();
    virtual void v668();
    virtual void v66c();
    virtual void v670();
    virtual void v674();
    virtual void v678();
    virtual void v67c();
    virtual void v680();
    virtual void v684();
    virtual void v688();
    virtual void v68c();
    virtual void v690();
    virtual void v694();
    virtual void v698();
    virtual void v69c();
    virtual void v6a0();
    virtual void v6a4();
    virtual void v6a8();
    virtual void v6ac();
    virtual void v6b0();
    virtual void v6b4();
    virtual void v6b8();
    virtual void v6bc();
    virtual void v6c0();
    virtual void v6c4();
    virtual void v6c8();
    virtual void v6cc();
    virtual void v6d0();
    virtual void v6d4();
    virtual void v6d8();
    virtual void v6dc();
    virtual void v6e0();
    virtual void v6e4();
    virtual void v6e8();
    virtual void v6ec();
    virtual void v6f0();
    virtual void v6f4();
    virtual void v6f8();
    virtual void v6fc();
    virtual void v700();
    virtual void v704();
    virtual void v708();
    virtual void v70c();
    virtual void v710();
    virtual void v714();
    virtual void v718();
    virtual void v71c();
    virtual void v720();
    virtual void v724();
    virtual void v728();
    virtual void v72c();
    virtual void v730();
    virtual float GetLight();
};

class PCH
{
  public:
    bool HasCombatState();
};

void DebugLog(const char*, ...);
extern __declspec(thread) bool g_bDebugLogDetect;

// Checks whether apRefObject (an actor) detects apParam1, sets afReturnValue to 1 when detection succeeds, and logs the result and light level.
// @fnv 0x0059d6e0
// src: XBOX_PDB 0x0059d6e0
// pdb: Script::GetDetectedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: inumber, ilight, pdetector, pactor, blinesight, bincombat, bsearch
bool Script_GetDetectedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iCount;
    int ilight;
    Actor* pactor;
    Actor* pdetector;
    afReturnValue = 0;
    iCount = 0;
    ilight = -1;
    pactor = 0;
    if (apRefObject && ((DetRefV*)apRefObject)->IsActor())
        pactor = (Actor*)apRefObject;
    pdetector = 0;
    if (apParam1 && ((DetRefV*)apParam1)->IsActor())
        pdetector = (Actor*)apParam1;
    if (pactor && pdetector && ((TES*)pactor)->GetLogDate() && ((TES*)pdetector)->GetLogDate())
    {
        bool blinesight;
        bool bincombat;
        bool bsearch;
        bincombat = false;
        bsearch = false;
        if (pdetector == (Actor*)g_thePlayer)
            bincombat = ((ConditionPlayerCharacter*)g_thePlayer)->CheckCombatState(&bsearch);
        else
            bincombat = ((PCH*)pdetector)->HasCombatState();
        iCount =
            ((Actor*)pactor)->CalculateDetectionLevel(0, pdetector, &blinesight, false, bincombat, false, 0);
        if (iCount > 0)
            afReturnValue = 1;
        ilight = (int)((DetProcV*)((TES*)pdetector)->GetLogDate())->GetLight();
    }
    if (g_bDebugLogDetect)
        DebugLog("GetDetected >> %i and light %i", iCount, ilight);
    return true;
}
}  // namespace fnv_0059d6e0

class ActorValueOwner;
class AlchemyItem;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
struct ExtraLeveledItem;
class TESBoundObject;
namespace fnv_0059e1a0 {
struct FormFlagRecord;

struct ScriptDefinition;

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 6587
typedef char _sizecheck_ScriptLocals[sizeof(ScriptLocals) == 20 ? 1 : -1];
#endif
#line 6588

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 6589
typedef char _sizecheck_ItemChange[sizeof(InventoryStackRecord) == 12 ? 1 : -1];
#endif
#line 6590



unsigned int __fastcall _FNV_GetFormType(TESForm* form);
::ScriptLocals* __fastcall GetScriptLocals(InventoryStackRecord* item);

struct TESObjectREFR_Helper
{
    InventoryStackRecord* call_576260(TESObject* apObject, unsigned int aId);
};
static InventoryStackRecord* (__thiscall TESObjectREFR_Helper::*volatile _force_576260)(TESObject*, unsigned int) =
    &TESObjectREFR_Helper::call_576260;

struct ScriptLocals_Helper
{
    double call_5a9140(void* arg2, Script* script);
};
static double (__thiscall ScriptLocals_Helper::*volatile _force_5a9140)(void*,
                                                                        Script*) = &ScriptLocals_Helper::call_5a9140;


static TESObjectREFR* (__thiscall ExtraDataList::*volatile _force_GetReferencePointer)() =
    &ExtraDataList::GetReplacementReference;

struct ItemChange_WithDtor : public InventoryStackRecord
{
    ~ItemChange_WithDtor();
};

// @fnv 0x0059e1a0
// src: EXE 0x0059e1a0
// pdb: Script::GetScriptVariableConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, low
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pForm, pScriptLocals, pRef, pitem, pContainerRef, pQuest
bool __cdecl Cmd_Shared_Eval_59e1a0(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESForm* pForm = apParam1 ? static_cast<TESForm*>(apParam1) : 0;
    if (pForm)
    {
        ::ScriptLocals* m_pScriptLocals = 0;
        switch ((_FNV_GetFormType)(pForm))
        {
        case 0x3A:
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x3E:
        case 0x3F:
        case 0x40:
        case 0x69: {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(pForm);
            if (static_cast<ExtraDataList*>(pRef->GetExtraData())->GetReplacementReference())
            {
                TESObjectREFR* m_pContainer =
                    static_cast<ExtraDataList*>(pRef->GetExtraData())->GetReplacementReference();
                InventoryStackRecord* pItemChange =
                    reinterpret_cast<TESObjectREFR_Helper*>(m_pContainer)
                        ->call_576260(reinterpret_cast<TESObject*>(pRef)->GetNext(), pRef->GetFormID());
                if (pItemChange)
                {
                    m_pScriptLocals = GetScriptLocals(pItemChange);
                }
                delete static_cast<ItemChange_WithDtor*>(pItemChange);
            }
            else
            {
                m_pScriptLocals = pRef->GetReferenceLocals();
            }
            break;
        }
        case 0x47: {
            TESQuest* pQuest = static_cast<TESQuest*>(pForm);
            if (pQuest)
            {
                m_pScriptLocals = pQuest->GetScriptLocalData();
            }
            break;
        }
        }
        if (m_pScriptLocals && ((ScriptLocals*)m_pScriptLocals)->m_pMasterScript)
        {
            afReturnValue = reinterpret_cast<ScriptLocals_Helper*>(m_pScriptLocals)->call_5a9140(apParam2, 0);
        }
    }
    return true;
}
}  // namespace fnv_0059e1a0

namespace fnv_0059e700 {


struct FUN_0059e7d0_Class
{
    bool TESWeather_IsPleasant();
};

void _DebugLog(const char* fmt, ...);
__declspec(thread) bool _DebugLogEnabled;
// @fnv 0x0059e700
// src: XBOX_RETAIL_PDB 0x0059e700 (was EXE)
// pdb: Script::GetIsPleasantConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pSky
bool Script_GetIsPleasantConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Sky* pWeatherSky = Sky::GetInstance();
    afReturnValue =
        pWeatherSky->GetAudioBackendData() && ((FUN_0059e7d0_Class*)pWeatherSky->GetAudioBackendData())->TESWeather_IsPleasant()
            ? reinterpret_cast<ConditionSky*>(pWeatherSky)->GetCurrentWeatherPercent()
            : 0.0;
    afReturnValue += pWeatherSky->GetTime() && ((FUN_0059e7d0_Class*)pWeatherSky->GetTime())->TESWeather_IsPleasant()
                         ? 1.0 - reinterpret_cast<ConditionSky*>(pWeatherSky)->GetCurrentWeatherPercent()
                         : 0.0;
    if (_DebugLogEnabled)
        _DebugLog("GetIsPleasant >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059e700

namespace fnv_0059e7f0 {

struct FUN_0059e8c0_Class
{
    bool IsFlag2Set();
};
void _DebugLog(const char*, ...);
__declspec(thread) bool g_pLogDebug;
// @fnv 0x0059e7f0
// src: XBOX_RETAIL_PDB 0x0059e7f0 (was EXE)
// pdb: Script::GetIsCloudyConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pSky
bool __cdecl Script_GetIsCloudyConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Sky* pWeatherSky = Sky::GetInstance();
    afReturnValue =
        pWeatherSky->GetAudioBackendData() && ((FUN_0059e8c0_Class*)pWeatherSky->GetAudioBackendData())->IsFlag2Set()
            ? reinterpret_cast<ConditionSky*>(pWeatherSky)->GetCurrentWeatherPercent()
            : 0.0;
    afReturnValue += pWeatherSky->GetTime() && ((FUN_0059e8c0_Class*)pWeatherSky->GetTime())->IsFlag2Set()
                         ? 1.0 - reinterpret_cast<ConditionSky*>(pWeatherSky)->GetCurrentWeatherPercent()
                         : 0.0;
    if (g_pLogDebug)
        _DebugLog("GetIsCloudy >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059e7f0



void __cdecl _DebugLog(const char* fmt, ...);
__declspec(thread) unsigned char g_theDebugLevel;

// Sets result to 1.0 if the reference is an actor that is restrained, logs the state when debug logging is enabled, and returns true.
// @fnv 0x0059ff90
// src: XBOX_PDB 0x0059ff90
// pdb: Script::GetRestrainedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetRestrainedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* actor = 0;
    if (apRefObject && apRefObject->IsActor())
        actor = (Actor*)apRefObject;
    if (actor)
    {
        if (actor->Actor_IsRestrained())
            afReturnValue = 1.0;
        if (g_theDebugLevel)
        {
            if (afReturnValue != 0.0)
                _DebugLog("%s is restrained", ((MobileObject*)actor)->GetFullName());
            else
                _DebugLog("%s is not restrained", ((MobileObject*)actor)->GetFullName());
        }
    }
    return true;
}

namespace fnv_005a02f0 {


void __cdecl _DebugLog(const char* fmt, ...);
extern PlayerCharacter* _g_thePlayer;
extern int DAT_0118c608[7];
__declspec(thread) unsigned char pDebugLog;

// Sets afReturnValue to 1.0 if the player's control bit for apParam1 is disabled, else 0.0, and logs each control's state when pDebugLog is set.
// @fnv 0x005a02f0
// src: XBOX_PDB 0x005a02f0
// pdb: Script::GetPlayerControlsDisabledConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ibit, cdisabled, n
bool __cdecl Script_GetPlayerControlsDisabledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    unsigned int ibit = (unsigned int)apParam1;
    if (((ConditionPlayerCharacter*)_g_thePlayer)->TestConditionFlags(ibit))
        afReturnValue = 1.0;
    if (pDebugLog)
    {
        _DebugLog("GetPlayerControlsDisabled: %0.2f", afReturnValue);
        signed char cDisabledFlags = ((ConditionPlayerCharacter*)_g_thePlayer)->GetConditionFlags();
        for (int iIndex = 0; iIndex < 7; ++iIndex)
        {
            if (cDisabledFlags & 1)
                _DebugLog("     %s - Disabled", DAT_0118c608[iIndex]);
            else
                _DebugLog("     %s - Enabled", DAT_0118c608[iIndex]);
            cDisabledFlags = (signed char)(cDisabledFlags >> 1);
        }
    }
    return true;
}
}  // namespace fnv_005a02f0

class BGSListForm;
namespace fnv_005a05e0 {


// Exe 0x005a05e0: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct TesconditionfunctionsOffset08View
{
    unsigned int GetFlags();
};
struct LH
{
    bool IsInList(int&);
};

int __fastcall _FNV_GetFormType(unsigned int);
extern unsigned int g_uiConditionFunctionState;
void _DebugLog(const char*, ...);
extern __declspec(thread) bool bLogConditionFunctions;

// @fnv 0x005a05e0
// src: XBOX_PDB 0x005a05e0
// pdb: Script::IsWeaponInListConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pformlist, pweapdata, pweap
bool __cdecl Script_IsWeaponInListConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    BGSListForm* pformlist = (BGSListForm*)apParam1;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    if (pactor && ((TES*)pactor)->GetLogDate() && pformlist)
    {
        InventoryStackRecord* pweapdata = ((BaseProcess*)((TES*)pactor)->GetLogDate())->GetActiveWeapon();
        TESObjectWEAP* pweap = 0;
        if (pweapdata && ((TesconditionfunctionsOffset08View*)pweapdata)->GetFlags() && _FNV_GetFormType(((TesconditionfunctionsOffset08View*)pweapdata)->GetFlags()) == 0x28)
            pweap = (TESObjectWEAP*)((TesconditionfunctionsOffset08View*)pweapdata)->GetFlags();
        if (!pweap)
            pweap = (TESObjectWEAP*)g_uiConditionFunctionState;
        if (pweap)
        {
            int key = (int)pweap;
            if (((LH*)((Script*)pformlist)->GetHeader())->IsInList(key))
                afReturnValue = 1.0;
        }
    }
    if (bLogConditionFunctions)
        _DebugLog("IsWeaponInList >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a05e0

void __cdecl _DebugLog(const char* format, ...);
struct OwnedCellOwner
{
    bool IsActorCellOwner(TESObjectREFR* reference);
};
__declspec(thread) unsigned char g_DebugLogFlag;
// Sets result to 1.0 when reference is an actor whose parent cell reports it as owned, otherwise 0.0, and logs the value when debug logging is enabled.
// @fnv 0x005a19a0
// src: XBOX_PDB 0x005a19a0
// pdb: Script::IsInMyOwnedCellConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsInMyOwnedCellConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* owner = 0;
    if (apRefObject && apRefObject->IsActor())
        owner = apRefObject;
    if (owner && owner->GetParentCell() &&
        reinterpret_cast<OwnedCellOwner*>(owner->GetParentCell())->IsActorCellOwner(owner))
        afReturnValue = 1.0;
    if (g_DebugLogFlag)
        _DebugLog("Is in owned cell value %0.2f", afReturnValue);
    return true;
}

struct GhostH
{
    bool GetGhost() const;
};
void __cdecl _DebugLog(const char* fmt, ...);
struct TESObjectREFR_VTable
{
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual void vfn_0fc();
    virtual bool vfn_100();
};
__declspec(thread) bool g_bConditionFunctionFlags[57];
// @fnv 0x005a2a60
// src: XBOX_RETAIL_PDB 0x005a2a60 (was EXE)
// pdb: Script::GetGhostConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetGhostConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* actor = 0;
    if (apRefObject && ((TESObjectREFR_VTable*)apRefObject)->vfn_100())
        actor = apRefObject;
    if (actor && ((GhostH*)actor)->GetGhost())
        afReturnValue = 1.0;
    if (g_bConditionFunctionFlags[56])
        _DebugLog("GetGhost >> %0.2f", afReturnValue);
    return true;
}


struct FUN_005a3740_cls
{
    unsigned char GetByteAt14C();
};
struct FUN_005a3740_shell
{
    unsigned char GetByteAt14C();
};

// Sets result to 1.0 when reference is an actor in a parent cell whose water form reports true, otherwise leaves result at 0.0, and returns true.
// @fnv 0x005a36b0
// src: XBOX_PDB 0x005a36b0
// pdb: Script::IsInDangerousWaterConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsInDangerousWaterConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        TESObjectREFR* actor = apRefObject;
        if (actor && ((FUN_005a3740_cls*)actor)->GetByteAt14C() && actor->GetParentCell() &&
            ((TESObjectCELL*)actor->GetParentCell())->Actor_GetRadiationLevel() &&
            ((TESObjectCELL*)actor->GetParentCell())->Actor_GetRadiationLevel()->HasFlag1())
            afReturnValue = 1.0;
    }
    return true;
}

namespace fnv_0059c930 {

struct ActorV_S
{
    float GetScale();
};
extern "C" void __cdecl _DebugLog(const char*, ...);
struct ThreadLocalFlags
{
    unsigned char bDebugLogging;
};
__declspec(thread) ThreadLocalFlags g_threadLocalFlags;
// If apRefObject is non-null, stores its GetScale result in afReturnValue and, when debug logging is on, logs it with the base scale; returns true.
// @fnv 0x0059c930
// src: XBOX_RETAIL_PDB 0x0059c930
// pdb: Script::GetScaleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetScaleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (apRefObject)
    {
        afReturnValue = ((TESObjectREFR*)apRefObject)->GetScale();
        if (g_threadLocalFlags.bDebugLogging)
            _DebugLog("GetScale >> %0.2f (with base %0.2f)", afReturnValue, ((ActorV_S*)apRefObject)->GetScale());
    }
    return true;
}
}  // namespace fnv_0059c930

namespace fnv_0059d1d0 {
struct LockExtraData
{
    bool MeetsMinimumLockLevel();
};
struct P01RefA
{
    LockExtraData* GetLock();
};
void __cdecl _DebugLog(const char*, ...);
__declspec(thread) bool g_debugLog;
// Sets result to 0, or to the lock's broken flag if the reference has a lock, logs it, and returns true.
// @fnv 0x0059d1d0
// src: XBOX_PDB 0x0059d1d0
// pdb: Script::GetIsLockBrokenConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pLock
bool __cdecl Script_GetIsLockBrokenConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        LockExtraData* lock = ((P01RefA*)apRefObject)->GetLock();
        if (lock)
        {
            int broken = lock->MeetsMinimumLockLevel();
            afReturnValue = broken;
        }
    }
    if (g_debugLog)
        _DebugLog("GetIsLockBroken >> %0.f", afReturnValue);
    return true;
}
}  // namespace fnv_0059d1d0

namespace fnv_0059fb00 {
int __cdecl TESIdleManager_GetUsedItemLevel();
__declspec(thread) unsigned char g_tlsDebugFlag;
extern "C" int __cdecl _DebugLog(const char*, ...);
// Stores the value returned by FUN_00600910 in afReturnValue, logs it when g_tlsDebugFlag is set, and returns true.
// @fnv 0x0059fb00
// src: XBOX_PDB 0x0059fb00
// pdb: Script::GetUsedItemLevelConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetUsedItemLevelConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = TESIdleManager_GetUsedItemLevel();
    if (g_tlsDebugFlag)
        _DebugLog("GetIsUsedItemLevel >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059fb00

namespace fnv_005a1880 {


extern int g_TES;
extern "C" int __cdecl _DebugLog(const char*, ...);
extern __declspec(thread) unsigned char g_DebugLogFlag;
// Sets result to the sky's wind speed and returns true when the TES log date is available, otherwise returns false; logs the value if debug logging is enabled.
// @fnv 0x005a1880
// src: XBOX_PDB 0x005a1880
// pdb: Script::GetWindSpeedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetWindSpeedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (!(g_TES && ((TES*)g_TES)->GetLogDate()))
        return false;
    afReturnValue = ((Sky*)((TES*)g_TES)->GetLogDate())->GetFieldCC();
    if (g_DebugLogFlag)
        _DebugLog("GetWindSpeed >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a1880

namespace fnv_005a1c30 {

extern "C" void __cdecl _DebugLog(const char*, ...);
__declspec(thread) bool g_bDebugLogging;
// Zeroes result, stores GetOpenState(reference) when reference is non-null, logs it if debug logging is on, and returns true.
// @fnv 0x005a1c30
// src: XBOX_PDB 0x005a1c30
// pdb: Script::GetOpenStateConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetOpenStateConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject)
        afReturnValue = BGSOpenCloseForm::GetOpenState(apRefObject);
    if (g_bDebugLogging)
        _DebugLog("GetOpenState >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a1c30

namespace fnv_005a20d0 {

void _DebugLog(const char*);
__declspec(thread) unsigned char g_tlsDebugFlag;

// Sets afReturnValue to 1.0 if the faction in apParam1 reports the PC is expelled, otherwise 0.0, and logs the result when debug logging is enabled.
// @fnv 0x005a20d0
// src: XBOX_PDB 0x005a20d0
// pdb: Script::GetPCExpelledConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pFaction
bool __cdecl Script_GetPCExpelledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    ConditionFaction* pFaction = reinterpret_cast<ConditionFaction*>(apParam1);
    if (pFaction && pFaction->HasFactionFlag8())
        afReturnValue = 1.0;
    if (g_tlsDebugFlag)
    {
        if (afReturnValue != 0.0)
            _DebugLog("PC is expelled.");
        else
            _DebugLog("PC is not expelled.");
    }
    return true;
}
}  // namespace fnv_005a20d0

namespace fnv_005a2150 {

void _DebugLog(const char*);
__declspec(thread) unsigned char g_tlsFlag;
// Sets result to 1.0 if the faction object reports a murder, otherwise 0.0, and logs the outcome when the TLS flag is set; always returns true.
// @fnv 0x005a2150
// src: XBOX_PDB 0x005a2150
// pdb: Script::GetPCFactionMurderConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pFaction
bool Script_GetPCFactionMurderConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    ConditionFaction* faction = (ConditionFaction*)apParam1;
    if (faction && faction->IsFlag40Set())
        afReturnValue = 1.0;
    if (g_tlsFlag)
    {
        if (afReturnValue != 0.0)
            _DebugLog("PC murdered a faction member.");
        else
            _DebugLog("PC did not Murder a faction member.");
    }
    return true;
}
}  // namespace fnv_005a2150

namespace fnv_005a2290 {

void __cdecl _DebugLog(const char*);

__declspec(thread) bool g_tlsDebugLogging;
// Sets afReturnValue to 1.0 if apParam1 is a faction that passes IsFlag20Set, logs the result when debug logging is on, and returns true.
// @fnv 0x005a2290
// src: XBOX_PDB 0x005a2290
// pdb: Script::GetPCFactionAttackConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pFaction
bool __cdecl Script_GetPCFactionAttackConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESFaction* pFaction = static_cast<TESFaction*>(apParam1);
    if (pFaction && reinterpret_cast<ConditionFaction*>(pFaction)->IsFlag20Set())
        afReturnValue = 1.0;
    if (g_tlsDebugLogging)
    {
        if (afReturnValue != 0.0)
            _DebugLog("PC attacked a faction member.");
        else
            _DebugLog("PC did not attack a faction member.");
    }
    return true;
}
}  // namespace fnv_005a2290

namespace fnv_005a2590 {
// Exe 0x005a2590: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct TesconditionfunctionsOffset08View
{
    unsigned int GetFlags();
};
extern TesconditionfunctionsOffset08View DAT_011f2250;
extern "C" void __cdecl _DebugLog(const char*, ...);
__declspec(thread) unsigned char g_tlsFlag;
// Sets result to the flags of DAT_011f2250 as a double, logs it when g_tlsFlag is set, and returns true.
// @fnv 0x005a2590
// src: XBOX_PDB 0x005a2590
// pdb: Script::GetVATSModeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetVATSModeConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = (double)(int)DAT_011f2250.GetFlags();
    if (g_tlsFlag)
        _DebugLog("VATS Mode >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a2590

namespace fnv_005a3570 {


struct LogDate
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual bool v060();
};

// Sets result to 0.0, then to 1.0 if reference is an actor whose log date passes v060; always returns true.
// @fnv 0x005a3570
// src: XBOX_RETAIL_PDB 0x005a3570 (was EXE)
// pdb: Script::GetIdleDoneOnceConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetIdleDoneOnceConditionFunction(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    result = 0.0;
    TES* log = 0;
    if (reference && reference->IsActor())
        log = (TES*)reference;
    if (log && log->GetLogDate())
    {
        LogDate* pLogDate = (LogDate*)log->GetLogDate();
        if (pLogDate->v060())
            result = 1.0;
    }
    return true;
}
}  // namespace fnv_005a3570

struct ActorProxy
{
    bool Actor_HasNoRumors();
};
// Sets result to 1.0 if reference is an actor whose HasNoRumors returns true, otherwise 0.0, and returns true.
// @fnv 0x005a35f0
// src: XBOX_PDB 0x005a35f0
// pdb: Script::GetNoRumorsConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetNoRumorsConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    ActorProxy* actor = 0;
    if (apRefObject && apRefObject->IsActor())
        actor = reinterpret_cast<ActorProxy*>(apRefObject);
    if (actor && actor->Actor_HasNoRumors())
        afReturnValue = 1.0;
    return true;
}

namespace fnv_005a3820 {
struct DebugLogStandIn
{
    static void __cdecl _DebugLog(const char* format, ...);
};
struct DebugLogFlag
{
    unsigned char padding[0x268];
    unsigned char flag;
};
__declspec(thread) DebugLogFlag g_DebugLogFlag;
// Sets the return value to 0.0, optionally logs it when the debug log flag is set, and returns true.
// @fnv 0x005a3820
// src: XBOX_RETAIL_PDB 0x005a3820 (was EXE)
// pdb: Script::IsPS3ConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsPS3ConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (g_DebugLogFlag.flag)
        DebugLogStandIn::_DebugLog("IsPS3 >> %1.0f", *afReturnValue);
    return true;
}
}  // namespace fnv_005a3820



// Sets result to 1.0 if reference is an actor whose limb is dismembered, otherwise 0.0, and returns true.
// @fnv 0x005a3db0
// src: XBOX_PDB 0x005a3db0
// pdb: Script::IsLimbGoneConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: plimb, pactor
bool __cdecl Script_IsLimbGoneConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    int limb = reinterpret_cast<int>(apParam1);
    if (apRefObject && apRefObject->IsActor())
    {
        TESObjectREFR* actor = static_cast<TESObjectREFR*>(apRefObject);
        if (actor->GetDismembered(limb))
            afReturnValue = 1.0;
    }
    return true;
}


// @fnv 0x005a4160
// src: XBOX_RETAIL_PDB 0x005a4160
// pdb: Script::GetIsTurningConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: imode
bool Script_GetIsTurningConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        unsigned int mode = ((const Actor*)apRefObject)->GetActorStateFlags() & 0x30;
        if (mode & 0x10)
            afReturnValue = 1.0;
        else if (mode & 0x20)
            afReturnValue = 2.0;
    }
    return true;
}

struct AnimActionVirtual
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual bool IsMoving();
};

struct AnimActionObject
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual bool IsMoving();
    int GetAnimAction();
};

// Sets result to -1.0, then if reference is non-null and IsMoving() is true, stores GetAnimAction() into result; returns true.
// @fnv 0x005a41c0
// src: XBOX_PDB 0x005a41c0
// pdb: Script::GetAnimActionConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetAnimActionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    if (apRefObject && reinterpret_cast<AnimActionObject*>(apRefObject)->IsMoving())
    {
        afReturnValue = reinterpret_cast<AnimActionObject*>(apRefObject)->GetAnimAction();
    }
    return true;
}

namespace fnv_005a48a0 {
extern "C" void _DebugLog(const char*, ...);

extern ConditionPlayerCharacter* _g_thePlayer;

__declspec(thread) bool g_bDebugLoggingEnabled = false;

// Stores the player's teammate count into result, optionally logs it, and returns true.
// @fnv 0x005a48a0
// src: XBOX_PDB 0x005a48a0
// pdb: Script::GetPlayerTeammateCountConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_GetPlayerTeammateCountConditionFunction(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    result = 0.0;
    result = _g_thePlayer->GetFieldD68();
    if (g_bDebugLoggingEnabled)
        _DebugLog("Player teammate count  >> %d", (int)result);
    return true;
}
}  // namespace fnv_005a48a0

struct FUN_00477430
{
    static int GetDestructionStageIndex(TESObjectREFR*);
};
void __cdecl _DebugLog(const char* fmt, ...);
__declspec(thread) bool g_DebugFlag;
// @fnv 0x005a4c60
// src: XBOX_PDB 0x005a4c60
// pdb: Script::GetDestructionStageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetDestructionStageConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    if (apRefObject)
        afReturnValue = (double)FUN_00477430::GetDestructionStageIndex(apRefObject);
    if (g_DebugFlag)
        _DebugLog("GetDestructionStage >> %.2f", afReturnValue);
    return true;
}

namespace fnv_005a57b0 {
extern "C" void __cdecl _DebugLog(const char* apFormat, ...);



__declspec(thread) unsigned char g_tlsFlag;



// @fnv 0x005a57b0
// src: XBOX_PDB 0x005a57b0
// pdb: Script::GetVATSBackTargetVisibleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSBackTargetVisibleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* ptargetRef = (TESObjectREFR*)apParam1;
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = static_cast<ConditionActorVATSVisibility*>(apRefObject)->Actor_GetVATSTargetVisible(ptargetRef, 3.1415927410125732f);
    }
    if (g_tlsFlag)
        _DebugLog("VATSBackTargetVisible >> %.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a57b0

namespace fnv_005a5840 {
extern "C" void __cdecl _DebugLog(const char* fmt, ...);
struct VATSActor
{
    double __thiscall Actor_GetVATSTargetVisible(TESObjectREFR* ref, float afAngle);
    virtual bool v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual bool v100();
};
__declspec(thread) bool g_debugFlag = false;
// Resets result to 0, computes it from ref's VATS visibility check against arg1 when ref is valid, logs it if g_debugFlag is set, and returns true.
// @fnv 0x005a5840
// src: XBOX_PDB 0x005a5840
// pdb: Script::GetVATSFrontTargetVisibleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSFrontTargetVisibleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* target = (TESObjectREFR*)apParam1;
    if (apRefObject && ((VATSActor*)apRefObject)->v100())
        afReturnValue = ((VATSActor*)apRefObject)->Actor_GetVATSTargetVisible(target, 0.0f);
    if (g_debugFlag)
        _DebugLog("VATSFrontTargetVisible >> %.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a5840

struct GlobalObject_0045cf30
{
    unsigned char* Bool();
};
extern GlobalObject_0045cf30 g_011df7f8;
void __cdecl _DebugLog(const char* format, ...);
extern __declspec(thread) bool _tlsDebugLogEnabled;
// Sets result to 1.0 when the global bool is 1, logs it if debug logging is enabled, and returns true.
// @fnv 0x005a5a50
// src: XBOX_PDB 0x005a5a50
// pdb: Script::IsGoreDisabledConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsGoreDisabledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (*g_011df7f8.Bool() == 1)
        afReturnValue = 1.0;
    if (_tlsDebugLogEnabled)
        _DebugLog("IsGoreDisabled >> %0.2f", afReturnValue);
    return true;
}

namespace fnv_005a5b30 {
struct FUN_005a5bb0Class
{
    unsigned char Actor_GetForceHitReaction();
};

void _DebugLog(const char* fmt, ...);
__declspec(thread) unsigned char g_tlsDebugLogEnabled;
// If apRefObject is an actor, stores its force-hit-reaction value in afReturnValue and optionally logs the actor's full name and value; returns true.
// @fnv 0x005a5b30
// src: XBOX_RETAIL_PDB 0x005a5b30
// pdb: Script::GetForceHitReactionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetForceHitReactionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2,
                                          double& afReturnValue)
{
    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = (double)((FUN_005a5bb0Class*)apRefObject)->Actor_GetForceHitReaction();
        if (g_tlsDebugLogEnabled)
            _DebugLog("GetForceHitReactionConditionFunction: %s >> %0.2f",
                      ((MobileObject*)apRefObject)->GetFullName(), afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a5b30

namespace fnv_005a5ff0 {

extern ConditionPlayerCharacter* _g_thePlayer;
void _DebugLog(const char*, ...);
__declspec(thread) unsigned char g_tlsFlag;

// Stores the player's field value into result, logs it when the TLS flag is set, and returns true.
// @fnv 0x005a5ff0
// src: XBOX_RETAIL_PDB 0x005a5ff0 (was EXE)
// pdb: Script::IsAlwaysHardcoreConditionalFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsAlwaysHardcoreConditionalFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (_g_thePlayer)
        afReturnValue = _g_thePlayer->GetField();
    if (g_tlsFlag)
        _DebugLog("GetAlwaysHardcore? >> %f", afReturnValue);
    return true;
}
}  // namespace fnv_005a5ff0


void __cdecl DebugLog(const char*, ...);
__declspec(thread) bool g_bDebugLoggingEnabled;
// Reads the unlocked value from the TESChallenge in arg1 into result, logs it when debug logging is enabled, and returns true.
// @fnv 0x005a6070
// src: XBOX_RETAIL_PDB 0x005a6070
// pdb: Script::ChallengeLockedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pChallenge
bool __cdecl Script_ChallengeLockedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESChallenge* challenge = static_cast<TESChallenge*>(apParam1);
    if (challenge)
    {
        int value = challenge->GetUnlocked();
        afReturnValue = value;
    }
    if (g_bDebugLoggingEnabled)
        DebugLog("ChallengeLocked? >> %f", afReturnValue);
    return true;
}

namespace fnv_005a60f0 {


__declspec(thread) unsigned char g_tlsFlag[0x269];

extern "C" void _DebugLog(const char* fmt, ...);

// Reads the challenge's completed count into result when a challenge is given, logs it if the TLS flag is set, and returns true.
// @fnv 0x005a60f0
// src: XBOX_PDB 0x005a60f0
// pdb: Script::GetChallengeCompletedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pChallenge
bool __cdecl Script_GetChallengeCompletedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESChallenge* challenge = static_cast<TESChallenge*>(apParam1);
    if (challenge)
    {
        int completed = challenge->GetCompleted();
        afReturnValue = completed;
    }
    if (g_tlsFlag[0x268])
    {
        _DebugLog("ChallengeComplete? >> %f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a60f0

class TESContainer;
namespace fnv_0059dbe0 {
extern "C" void __cdecl _DebugLog(const char*, ...);
extern "C" void* __cdecl _ref_004839c0(int);

TESContainer* __fastcall TESObjectREFR_HasContainer(TESObjectREFR*);
__declspec(thread) unsigned char g_sDebugLogState[0x268 + 1];
// Sets result to the reference's inventory count of form 15 (gold), logs it when debug logging is on, and returns true.
// @fnv 0x0059dbe0
// src: XBOX_PDB 0x0059dbe0
// pdb: Script::GetGoldConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarget, pform, pobject, pCont, pchange
bool Script_GetGoldConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* ptarget = apRefObject;
    TESForm* pform = (TESForm*)_ref_004839c0(15);
    if (ptarget && pform)
    {
        TESForm* pobject = pform;
        TESContainer* pCont = TESObjectREFR_HasContainer(ptarget);
        if (pCont)
        {
            InventoryChanges* pchange = InventoryChanges::CreateForReference(ptarget);
            if (pchange)
            {
                afReturnValue = (double)pchange->GetObjectCount(pobject);
            }
        }
    }
    if (g_sDebugLogState[0x268])
        _DebugLog("GetGold >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059dbe0

namespace fnv_005a2af0 {
struct ActorServiceStandIn
{
    bool Actor_OffersServicesPackage();
};



void __cdecl _DebugLog(const char*, ...);
extern __declspec(thread) bool g_bDebugLogEnabled;

// Sets result to 1.0 if reference is an actor that is offering services, logs the outcome when debug logging is enabled, and returns true.
// @fnv 0x005a2af0
// src: XBOX_RETAIL_PDB 0x005a2af0 (was EXE)
// pdb: Script::GetOffersServiceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetOffersServiceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    ActorServiceStandIn* actor = 0;
    if (apRefObject && apRefObject->IsActor())
        actor = reinterpret_cast<ActorServiceStandIn*>(apRefObject);
    if (actor && actor->Actor_OffersServicesPackage())
        afReturnValue = 1.0;
    if (g_bDebugLogEnabled)
    {
        if (afReturnValue != 0.0)
            _DebugLog("%s  is offering services", reinterpret_cast<MobileObject*>(actor)->GetFullName());
        else
            _DebugLog("%s is not offering services", reinterpret_cast<MobileObject*>(actor)->GetFullName());
    }
    return true;
}
}  // namespace fnv_005a2af0

namespace fnv_005a30c0 {
// This extra-data accessor is not declared by the shared interface.
int __fastcall ExtraDataList_GetFriendHitCount(ExtraDataList* extraData);

struct FUN_005a30c0_tls
{
    unsigned char padding[0x268];
    unsigned char bDebug;
};

extern __declspec(thread) FUN_005a30c0_tls FUN_005a30c0_tlsVar;
extern "C" void __cdecl _DebugLog(const char*, ...);
const char* __cdecl GetFullName(void* form);

// Stores the actor's hit count from its extra data into result and, in debug mode, logs the player, actor and count.
// @fnv 0x005a30c0
// src: XBOX_PDB 0x005a30c0
// pdb: Script::GetFriendHitConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_GetFriendHitConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* actor = 0;
    if (apRefObject && apRefObject->IsActor())
        actor = (Actor*)apRefObject;
    if (!actor)
        return true;
    afReturnValue = (double)ExtraDataList_GetFriendHitCount(((TESObjectREFR*)actor)->GetExtraData());
    if (FUN_005a30c0_tlsVar.bDebug)
        _DebugLog("%s has hit %s %0.2f times", GetFullName(g_thePlayer), GetFullName(actor), afReturnValue);
    return true;
}
}  // namespace fnv_005a30c0

struct FUN_0059c4c0_VTable
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void f4() = 0;
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual void f14() = 0;
    virtual void f15() = 0;
    virtual void f16() = 0;
    virtual void f17() = 0;
    virtual void f18() = 0;
    virtual void f19() = 0;
    virtual void f20() = 0;
    virtual void f21() = 0;
    virtual void f22() = 0;
    virtual void f23() = 0;
    virtual void f24() = 0;
    virtual void f25() = 0;
    virtual void f26() = 0;
    virtual void f27() = 0;
    virtual void f28() = 0;
    virtual void f29() = 0;
    virtual void f30() = 0;
    virtual void f31() = 0;
    virtual void f32() = 0;
    virtual void f33() = 0;
    virtual void f34() = 0;
    virtual void f35() = 0;
    virtual void f36() = 0;
    virtual void f37() = 0;
    virtual void f38() = 0;
    virtual void f39() = 0;
    virtual void f40() = 0;
    virtual void f41() = 0;
    virtual void f42() = 0;
    virtual void f43() = 0;
    virtual void f44() = 0;
    virtual void f45() = 0;
    virtual void f46() = 0;
    virtual void f47() = 0;
    virtual void f48() = 0;
    virtual void f49() = 0;
    virtual void f50() = 0;
    virtual void f51() = 0;
    virtual void f52() = 0;
    virtual void f53() = 0;
    virtual void f54() = 0;
    virtual void f55() = 0;
    virtual void f56() = 0;
    virtual void f57() = 0;
    virtual void f58() = 0;
    virtual void f59() = 0;
    virtual void f60() = 0;
    virtual void f61() = 0;
    virtual void f62() = 0;
    virtual void f63() = 0;
    virtual void f64() = 0;
    virtual void f65() = 0;
    virtual void f66() = 0;
    virtual void f67() = 0;
    virtual void f68() = 0;
    virtual void f69() = 0;
    virtual void f70() = 0;
    virtual void f71() = 0;
    virtual void f72() = 0;
    virtual void f73() = 0;
    virtual void f74() = 0;
    virtual void f75() = 0;
    virtual void f76() = 0;
    virtual void f77() = 0;
    virtual void f78() = 0;
    virtual void f79() = 0;
    virtual void f80() = 0;
    virtual void f81() = 0;
    virtual void f82() = 0;
    virtual void f83() = 0;
    virtual void f84() = 0;
    virtual void f85() = 0;
    virtual void f86() = 0;
    virtual void f87() = 0;
    virtual void f88() = 0;
    virtual void f89() = 0;
    virtual void f90() = 0;
    virtual void f91() = 0;
    virtual void f92() = 0;
    virtual void f93() = 0;
    virtual void f94() = 0;
    virtual void f95() = 0;
    virtual void f96() = 0;
    virtual void f97() = 0;
    virtual void f98() = 0;
    virtual void f99() = 0;
    virtual void f100() = 0;
    virtual void f101() = 0;
    virtual void f102() = 0;
    virtual void f103() = 0;
    virtual void f104() = 0;
    virtual void f105() = 0;
    virtual void f106() = 0;
    virtual void f107() = 0;
    virtual void f108() = 0;
    virtual void f109() = 0;
    virtual void f110() = 0;
    virtual void f111() = 0;
    virtual void f112() = 0;
    virtual void f113() = 0;
    virtual void f114() = 0;
    virtual void f115() = 0;
    virtual int f116() = 0;
};

// Sets result to 0.0, then to 1.0 if reference is non-null and its virtual f116 returns nonzero; always returns true.
// @fnv 0x0059c4c0
// src: XBOX_RETAIL_PDB 0x0059c4c0 (was EXE)
// pdb: Script::HasLoaded3DConditionFunction | TESConditionFunctions.obj | retail, object-file gap fill, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_HasLoaded3DConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference && reinterpret_cast<FUN_0059c4c0_VTable*>(reference)->f116())
        afReturnValue = 1.0;
    return true;
}

extern int __tls_index;
extern char const* __cdecl ActorValue_GetActorValueScriptName(unsigned int);
extern void __cdecl _DebugLog(char const*, ...);

struct FUN_0059c5d0_RefInterface
{
    virtual void f00() = 0;
    virtual void f01() = 0;
    virtual void f02() = 0;
    virtual void f03() = 0;
    virtual void f04() = 0;
    virtual void f05() = 0;
    virtual void f06() = 0;
    virtual void f07() = 0;
    virtual void f08() = 0;
    virtual void f09() = 0;
    virtual void f10() = 0;
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual void f14() = 0;
    virtual void f15() = 0;
    virtual void f16() = 0;
    virtual void f17() = 0;
    virtual void f18() = 0;
    virtual void f19() = 0;
    virtual void f20() = 0;
    virtual void f21() = 0;
    virtual void f22() = 0;
    virtual void f23() = 0;
    virtual void f24() = 0;
    virtual void f25() = 0;
    virtual void f26() = 0;
    virtual void f27() = 0;
    virtual void f28() = 0;
    virtual void f29() = 0;
    virtual void f30() = 0;
    virtual void f31() = 0;
    virtual void f32() = 0;
    virtual void f33() = 0;
    virtual void f34() = 0;
    virtual void f35() = 0;
    virtual void f36() = 0;
    virtual void f37() = 0;
    virtual void f38() = 0;
    virtual void f39() = 0;
    virtual void f40() = 0;
    virtual void f41() = 0;
    virtual void f42() = 0;
    virtual void f43() = 0;
    virtual void f44() = 0;
    virtual void f45() = 0;
    virtual void f46() = 0;
    virtual void f47() = 0;
    virtual void f48() = 0;
    virtual void f49() = 0;
    virtual void f50() = 0;
    virtual void f51() = 0;
    virtual void f52() = 0;
    virtual void f53() = 0;
    virtual void f54() = 0;
    virtual void f55() = 0;
    virtual void f56() = 0;
    virtual void f57() = 0;
    virtual void f58() = 0;
    virtual void f59() = 0;
    virtual void f60() = 0;
    virtual void f61() = 0;
    virtual void f62() = 0;
    virtual void f63() = 0;
    virtual bool f64() = 0;
};

struct FUN_0059c5d0_ActorValueInterface
{
    virtual int GetBaseActorValue(int) = 0;
};

struct FUN_0059c5d0_TLSData
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

extern __declspec(thread) FUN_0059c5d0_TLSData FUN_0059c5d0_TLSData;

// If apRefObject is an actor, stores its base actor value for the given index in afReturnValue and logs it when TLS logging is enabled; returns true.
// @fnv 0x0059c5d0
// src: XBOX_PDB 0x0059c5d0
// pdb: Script::GetBaseActorValueConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor, iActorValueIndex
bool __cdecl Script_GetBaseActorValueConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iActorValueIndex = reinterpret_cast<unsigned int>(apParam1);
    Actor* pActor = 0;

    if (apRefObject && reinterpret_cast<FUN_0059c5d0_RefInterface*>(apRefObject)->f64())
        pActor = reinterpret_cast<Actor*>(apRefObject);

    if (pActor)
    {
        afReturnValue =
            reinterpret_cast<FUN_0059c5d0_ActorValueInterface*>(reinterpret_cast<unsigned char*>(pActor) + 0xa4)
                ->GetBaseActorValue(iActorValueIndex);

        if (FUN_0059c5d0_TLSData.enabled)
            _DebugLog("GetBaseActorValue: %s >> %0.2f", ActorValue_GetActorValueScriptName(iActorValueIndex), afReturnValue);
    }

    return true;
}

struct FUN_0059c760_proxy
{
    virtual void FUN_00()
    {}
    virtual void FUN_01()
    {}
    virtual void FUN_02()
    {}
    virtual void FUN_03()
    {}
    virtual void FUN_04()
    {}
    virtual void FUN_05()
    {}
    virtual void FUN_06()
    {}
    virtual void FUN_07()
    {}
    virtual void FUN_08()
    {}
    virtual void FUN_09()
    {}
    virtual void FUN_0a()
    {}
    virtual void FUN_0b()
    {}
    virtual void FUN_0c()
    {}
    virtual void FUN_0d()
    {}
    virtual void FUN_0e()
    {}
    virtual void FUN_0f()
    {}
    virtual void FUN_10()
    {}
    virtual void FUN_11()
    {}
    virtual void FUN_12()
    {}
    virtual void FUN_13()
    {}
    virtual void FUN_14()
    {}
    virtual void FUN_15()
    {}
    virtual void FUN_16()
    {}
    virtual void FUN_17()
    {}
    virtual void FUN_18()
    {}
    virtual void FUN_19()
    {}
    virtual void FUN_1a()
    {}
    virtual void FUN_1b()
    {}
    virtual void FUN_1c()
    {}
    virtual void FUN_1d()
    {}
    virtual void FUN_1e()
    {}
    virtual void FUN_1f()
    {}
    virtual void FUN_20()
    {}
    virtual void FUN_21()
    {}
    virtual void FUN_22()
    {}
    virtual void FUN_23()
    {}
    virtual void FUN_24()
    {}
    virtual void FUN_25()
    {}
    virtual void FUN_26()
    {}
    virtual void FUN_27()
    {}
    virtual void FUN_28()
    {}
    virtual void FUN_29()
    {}
    virtual void FUN_2a()
    {}
    virtual void FUN_2b()
    {}
    virtual void FUN_2c()
    {}
    virtual void FUN_2d()
    {}
    virtual void FUN_2e()
    {}
    virtual void FUN_2f()
    {}
    virtual void FUN_30()
    {}
    virtual void FUN_31()
    {}
    virtual void FUN_32()
    {}
    virtual void FUN_33()
    {}
    virtual void FUN_34()
    {}
    virtual void FUN_35()
    {}
    virtual void FUN_36()
    {}
    virtual void FUN_37()
    {}
    virtual void FUN_38()
    {}
    virtual void FUN_39()
    {}
    virtual void FUN_3a()
    {}
    virtual void FUN_3b()
    {}
    virtual void FUN_3c()
    {}
    virtual void FUN_3d()
    {}
    virtual void FUN_3e()
    {}
    virtual void FUN_3f()
    {}
    virtual bool FUN_40()
    {
        return false;
    }
};


struct FUN_0059c760_tls
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

void __cdecl _DebugLog(const char* format, ...);
extern int __tls_index;
__declspec(thread) FUN_0059c760_tls DAT_0059c760_tls;

// If apRefObject is an Actor, stores its fatigue percentage in afReturnValue and logs it when TLS logging is enabled; returns true.
// @fnv 0x0059c760
// src: XBOX_PDB 0x0059c760
// pdb: Script::GetFatiguePercentageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor
bool __cdecl Script_GetFatiguePercentageConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pActor;

    pActor = 0;
    if (apRefObject && ((FUN_0059c760_proxy*)apRefObject)->FUN_40())
        pActor = (Actor*)apRefObject;

    if (pActor)
    {
        afReturnValue = ((Actor*)pActor)->GetFatigueRatio();
        if (DAT_0059c760_tls.enabled)
            _DebugLog("GetFatiguePercentage >> %0.2f", afReturnValue);
    }

    return true;
}

namespace fnv_0059c860 {
extern unsigned int __tls_index;

void __cdecl _DebugLog(const char* format, ...);

struct FUN_0059c860_VirtualHelper
{
    virtual bool f000()
    {
        return false;
    }
    virtual bool f001()
    {
        return false;
    }
    virtual bool f002()
    {
        return false;
    }
    virtual bool f003()
    {
        return false;
    }
    virtual bool f004()
    {
        return false;
    }
    virtual bool f005()
    {
        return false;
    }
    virtual bool f006()
    {
        return false;
    }
    virtual bool f007()
    {
        return false;
    }
    virtual bool f008()
    {
        return false;
    }
    virtual bool f009()
    {
        return false;
    }
    virtual bool f010()
    {
        return false;
    }
    virtual bool f011()
    {
        return false;
    }
    virtual bool f012()
    {
        return false;
    }
    virtual bool f013()
    {
        return false;
    }
    virtual bool f014()
    {
        return false;
    }
    virtual bool f015()
    {
        return false;
    }
    virtual bool f016()
    {
        return false;
    }
    virtual bool f017()
    {
        return false;
    }
    virtual bool f018()
    {
        return false;
    }
    virtual bool f019()
    {
        return false;
    }
    virtual bool f020()
    {
        return false;
    }
    virtual bool f021()
    {
        return false;
    }
    virtual bool f022()
    {
        return false;
    }
    virtual bool f023()
    {
        return false;
    }
    virtual bool f024()
    {
        return false;
    }
    virtual bool f025()
    {
        return false;
    }
    virtual bool f026()
    {
        return false;
    }
    virtual bool f027()
    {
        return false;
    }
    virtual bool f028()
    {
        return false;
    }
    virtual bool f029()
    {
        return false;
    }
    virtual bool f030()
    {
        return false;
    }
    virtual bool f031()
    {
        return false;
    }
    virtual bool f032()
    {
        return false;
    }
    virtual bool f033()
    {
        return false;
    }
    virtual bool f034()
    {
        return false;
    }
    virtual bool f035()
    {
        return false;
    }
    virtual bool f036()
    {
        return false;
    }
    virtual bool f037()
    {
        return false;
    }
    virtual bool f038()
    {
        return false;
    }
    virtual bool f039()
    {
        return false;
    }
    virtual bool f040()
    {
        return false;
    }
    virtual bool f041()
    {
        return false;
    }
    virtual bool f042()
    {
        return false;
    }
    virtual bool f043()
    {
        return false;
    }
    virtual bool f044()
    {
        return false;
    }
    virtual bool f045()
    {
        return false;
    }
    virtual bool f046()
    {
        return false;
    }
    virtual bool f047()
    {
        return false;
    }
    virtual bool f048()
    {
        return false;
    }
    virtual bool f049()
    {
        return false;
    }
    virtual bool f050()
    {
        return false;
    }
    virtual bool f051()
    {
        return false;
    }
    virtual bool f052()
    {
        return false;
    }
    virtual bool f053()
    {
        return false;
    }
    virtual bool f054()
    {
        return false;
    }
    virtual bool f055()
    {
        return false;
    }
    virtual bool f056()
    {
        return false;
    }
    virtual bool f057()
    {
        return false;
    }
    virtual bool f058()
    {
        return false;
    }
    virtual bool f059()
    {
        return false;
    }
    virtual bool f060()
    {
        return false;
    }
    virtual bool f061()
    {
        return false;
    }
    virtual bool f062()
    {
        return false;
    }
    virtual bool f063()
    {
        return false;
    }
    virtual bool f064()
    {
        return true;
    }
};


struct FUN_0059c860_TLSData
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

static __declspec(thread) FUN_0059c860_TLSData DAT_0059c864;

// If reference is an Actor, stores its walk speed in result and optionally logs it via _DebugLog; always returns true.
// @fnv 0x0059c860
// src: XBOX_PDB 0x0059c860
// pdb: Script::GetWalkSpeedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor
bool __cdecl Script_GetWalkSpeedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pActor = 0;

    if (apRefObject)
    {
        if (reinterpret_cast<FUN_0059c860_VirtualHelper*>(apRefObject)->f064())
        {
            pActor = reinterpret_cast<Actor*>(apRefObject);
        }
    }

    if (pActor)
    {
        afReturnValue = reinterpret_cast<Actor*>(pActor)->GetWalkSpeed();

        if (DAT_0059c864.enabled)
        {
            _DebugLog("GetWalkSpeed >> %0.2f", afReturnValue);
        }
    }

    return true;
}
}  // namespace fnv_0059c860

namespace fnv_0059d100 {


struct LockExtraData
{
    int GetLevel(TESObjectREFR* reference);
};

struct FUN_00501270_shell
{
    int BGSTerminal_GetHackDifficultyLockLevel(TESObjectREFR* reference);
};

struct P01TermA : public FUN_00501270_shell
{
    bool BGSTerminal_IsUnlocked_00501ae0(TESObjectREFR* reference);
};

typedef P01TermA BGSTerminal;

struct P01RefA
{
    LockExtraData* GetLock();
};

void __cdecl _DebugLog(const char* format, ...);

extern unsigned int __tls_index;

// Declares the thread-local data block for this function, with a byte flag at offset 0x268.
// @fnv 0x0059d100
// pdb: Script::GetLockLevelConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pLock, pterminal
__declspec(thread) struct FUN_0059d100_TLS_DATA
{
    unsigned char padding[0x268];
    unsigned char enabled;
} FUN_0059d100_tls_data;

// src: XBOX_PDB 0x0059d100
bool __cdecl Script_GetLockLevelConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    LockExtraData* pLock;

    afReturnValue = 0.0;

    if (reference != 0)
    {
        pLock = reinterpret_cast<P01RefA*>(reference)->GetLock();
        if (pLock != 0)
        {
            afReturnValue = pLock->GetLevel(reference);
        }
        else
        {
            BGSTerminal* pterminal;

            if (reinterpret_cast<TESObject*>(reinterpret_cast<TESObject*>(reference)->GetNext())->_FNV_GetFormType() ==
                0x17)
            {
                pterminal = reinterpret_cast<BGSTerminal*>(reinterpret_cast<TESObject*>(reference)->GetNext());

                if (pterminal->BGSTerminal_IsUnlocked_00501ae0(reference))
                {
                    afReturnValue = -1.0;
                }
                else
                {
                    afReturnValue = pterminal->BGSTerminal_GetHackDifficultyLockLevel(reference);
                }
            }
        }
    }

    if (FUN_0059d100_tls_data.enabled)
    {
        _DebugLog("GetLockLevel >> %0.f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_0059d100

extern PlayerCharacter* _g_thePlayer;
bool __cdecl Script_SameSexConditionFunction(TESObjectREFR*, void*, void*, double&);

// @fnv 0x0059d3e0
// src: EXE 0x0059d3e0
// pdb: Script::SameSexAsPCConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_SameSexAsPC_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    return Script_SameSexConditionFunction(reference, _g_thePlayer, 0, result);
}

class TESRace;
namespace fnv_0059d540 {
extern unsigned int __tls_index;


unsigned int __fastcall _FNV_GetFormType(TESObject* object);
void _DebugLog(const char* format, double value);





__declspec(thread) bool bDebug;

// Sets afReturnValue to 1.0 when both references resolve to TESNPCs sharing the same race, otherwise 0.0, and logs the result if bDebug is set.
// @fnv 0x0059d540
// src: XBOX_PDB 0x0059d540
// pdb: Script::SameRaceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc1, pnpc2
bool __cdecl Script_SameRaceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    TESNPC* pnpc1 = 0;
    if (apRefObject && (_FNV_GetFormType)(reinterpret_cast<TESObject*>(apRefObject)->GetNext()) == 0x2a)
    {
        pnpc1 = reinterpret_cast<TESNPC*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());
    }

    TESNPC* pnpc2 = 0;
    if (apParam1 && (_FNV_GetFormType)(reinterpret_cast<TESObject*>(apParam1)->GetNext()) == 0x2a)
    {
        pnpc2 = reinterpret_cast<TESNPC*>(reinterpret_cast<TESObject*>(apParam1)->GetNext());
    }

    if (pnpc1 && pnpc2 && pnpc1->TESNPC_GetRace() == pnpc2->TESNPC_GetRace())
    {
        afReturnValue = 1.0;
    }

    if (bDebug)
    {
        _DebugLog("SameRace >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_0059d540

namespace fnv_0059e510 {






class XActor
{
  public:
    virtual bool V00();
    virtual bool V01();
    virtual bool V02();
    virtual bool V03();
    virtual bool V04();
    virtual bool V05();
    virtual bool V06();
    virtual bool V07();
    virtual bool V08();
    virtual bool V09();
    virtual bool V10();
    virtual bool V11();
    virtual bool V12();
    virtual bool V13();
    virtual bool V14();
    virtual bool V15();
    virtual bool V16();
    virtual bool V17();
    virtual bool V18();
    virtual bool V19();
    virtual bool V20();
    virtual bool V21();
    virtual bool V22();
    virtual bool V23();
    virtual bool V24();
    virtual bool V25();
    virtual bool V26();
    virtual bool V27();
    virtual bool V28();
    virtual bool V29();
    virtual bool V30();
    virtual bool V31();
    virtual bool V32();
    virtual bool V33();
    virtual bool V34();
    virtual bool V35();
    virtual bool V36();
    virtual bool V37();
    virtual bool V38();
    virtual bool V39();
    virtual bool V40();
    virtual bool V41();
    virtual bool V42();
    virtual bool V43();
    virtual bool V44();
    virtual bool V45();
    virtual bool V46();
    virtual bool V47();
    virtual bool V48();
    virtual bool V49();
    virtual bool V50();
    virtual bool V51();
    virtual bool V52();
    virtual bool V53();
    virtual bool V54();
    virtual bool V55();
    virtual bool V56();
    virtual bool V57();
    virtual bool V58();
    virtual bool V59();
    virtual bool V60();
    virtual bool V61();
    virtual bool V62();
    virtual bool V63();
    virtual bool V64();

    void* GetActorBase();
};



void __cdecl _DebugLog(const char* format, ...);
extern unsigned int __tls_index;
extern __declspec(thread) unsigned char FUN_0059e510_tls[0x269];

// @fnv 0x0059e510
// src: XBOX_PDB 0x0059e510
// pdb: Script::GetFactionRankDifferenceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactorbase1, pact, pactorbase2, pfac, pacttar, irank1, irank2
bool __cdecl Script_GetFactionRankDifferenceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int pactorbase1;
    Actor* pact;
    Actor* pactorbase2;
    TESFaction* pfac;
    Actor* pacttar;
    int irank1;
    TESActorBase* irank2;

    afReturnValue = 0.0;
    pactorbase2 = 0;

    if (apRefObject)
    {
        if (((XActor*)apRefObject)->V64())
            pactorbase2 = (Actor*)apRefObject;
    }

    pacttar = (Actor*)apParam2;

    if (!pactorbase2 || !pacttar)
        return true;

    pact = (Actor*)((XActor*)pactorbase2)->GetActorBase();
    irank2 = (TESActorBase*)((XActor*)pacttar)->GetActorBase();

    pfac = 0;
    if (apParam1 && ((TESForm*)apParam1)->_FNV_GetFormType() == 8)
        pfac = (TESFaction*)apParam1;

    if (pact && irank2 && pfac)
    {
        irank1 = reinterpret_cast<TESActorBaseData*>(reinterpret_cast<char*>(pact) + 0x30)->GetFactionRank(pfac, pactorbase2 == (Actor*)g_thePlayer);
        pactorbase1 = reinterpret_cast<TESActorBaseData*>(reinterpret_cast<char*>(irank2) + 0x30)->GetFactionRank(pfac, pacttar == (Actor*)g_thePlayer);

        if (irank1 != -1 && pactorbase1 != -1)
            afReturnValue = (double)(irank1 - pactorbase1);
    }

    if (FUN_0059e510_tls[0x268])
        _DebugLog("GetFactionRankDifference >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_0059e510

namespace fnv_0059e650 {
extern unsigned int __tls_index;

extern int __cdecl _stricmp(const char* string1, const char* string2);

void __cdecl _DebugLog(const char* format, double value);

__declspec(thread) unsigned char FUN_0059e650_tls[0x269];

struct FUN_0059e650_VTableBase
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v0a() = 0;
    virtual void v0b() = 0;
    virtual void v0c() = 0;
    virtual void v0d() = 0;
    virtual void v0e() = 0;
    virtual void v0f() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v1a() = 0;
    virtual void v1b() = 0;
    virtual void v1c() = 0;
    virtual void v1d() = 0;
    virtual void v1e() = 0;
    virtual void v1f() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v2a() = 0;
    virtual void v2b() = 0;
    virtual void v2c() = 0;
    virtual void v2d() = 0;
    virtual void v2e() = 0;
    virtual void v2f() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v3a() = 0;
    virtual void v3b() = 0;
    virtual void v3c() = 0;
    virtual void v3d() = 0;
    virtual void v3e() = 0;
    virtual void v3f() = 0;
};

struct FUN_0059e650_Actor : FUN_0059e650_VTableBase
{
    virtual bool IsEssentialActor()
    {
        return true;
    }

    const char* __thiscall GetPackageTypeName();
};

// @fnv 0x0059e650
// src: XBOX_PDB 0x0059e650
// pdb: Script::GetAlarmedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetAlarmedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor;

    afReturnValue = 0.0;
    pactor = 0;

    if (apRefObject && reinterpret_cast<FUN_0059e650_Actor*>(apRefObject)->IsEssentialActor())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    if (pactor && reinterpret_cast<FUN_0059e650_Actor*>(pactor)->GetPackageTypeName() &&
        _stricmp(reinterpret_cast<FUN_0059e650_Actor*>(pactor)->GetPackageTypeName(), "Alarm") == 0)
    {
        afReturnValue = 1.0;
    }

    if (FUN_0059e650_tls[0x268])
    {
        _DebugLog("GetAlarmed >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_0059e650

namespace fnv_0059ebb0 {

struct FUN_0059ebb0_TLS
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

__declspec(thread) FUN_0059ebb0_TLS FUN_0059ebb0_tls;

extern unsigned int __tls_index;

int __fastcall _FNV_GetFormType(TESObjectREFR* reference);
void __cdecl _DebugLog(const char* format, ...);





// Returns 1.0 in afReturnValue if apRefObject is a TESWeather matching the Sky instance's current weather, otherwise 0.0; logs the result when enabled.
// @fnv 0x0059ebb0
// src: XBOX_PDB 0x0059ebb0
// pdb: Script::GetIsCurrentWeatherConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pweather
bool __cdecl Script_GetIsCurrentWeatherConditionFunction(void* apParam1, TESObjectREFR* apRefObject, void* apParam2, double& afReturnValue)
{
    TESWeather* pweather;

    afReturnValue = 0.0;
    pweather = 0;

    if (apRefObject != 0 && _FNV_GetFormType(apRefObject) == 0x35)
    {
        pweather = reinterpret_cast<TESWeather*>(apRefObject);
    }

    if (pweather == reinterpret_cast<TESWeather*>(Sky::GetInstance()->GetAudioBackendData()))
    {
        afReturnValue = 1.0;
    }

    if (FUN_0059ebb0_tls.enabled)
    {
        _DebugLog("GetIsCurrentWeather >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_0059ebb0

extern int __tls_index;
extern __declspec(thread) unsigned char DAT_0059ec30_tls[0x269];

void __cdecl _DebugLog(const char* format, ...);

struct FUN_0059ec30Base
{
    virtual bool b0()
    {
        return false;
    }
    virtual bool b1()
    {
        return false;
    }
    virtual bool b2()
    {
        return false;
    }
    virtual bool b3()
    {
        return false;
    }
    virtual bool b4()
    {
        return false;
    }
    virtual bool b5()
    {
        return false;
    }
    virtual bool b6()
    {
        return false;
    }
    virtual bool b7()
    {
        return false;
    }
    virtual bool b8()
    {
        return false;
    }
    virtual bool b9()
    {
        return false;
    }
    virtual bool b10()
    {
        return false;
    }
    virtual bool b11()
    {
        return false;
    }
    virtual bool b12()
    {
        return false;
    }
    virtual bool b13()
    {
        return false;
    }
    virtual bool b14()
    {
        return false;
    }
    virtual bool b15()
    {
        return false;
    }
    virtual bool b16()
    {
        return false;
    }
    virtual bool b17()
    {
        return false;
    }
    virtual bool b18()
    {
        return false;
    }
    virtual bool b19()
    {
        return false;
    }
    virtual bool b20()
    {
        return false;
    }
    virtual bool b21()
    {
        return false;
    }
    virtual bool b22()
    {
        return false;
    }
    virtual bool b23()
    {
        return false;
    }
    virtual bool b24()
    {
        return false;
    }
    virtual bool b25()
    {
        return false;
    }
    virtual bool b26()
    {
        return false;
    }
    virtual bool b27()
    {
        return false;
    }
    virtual bool b28()
    {
        return false;
    }
    virtual bool b29()
    {
        return false;
    }
    virtual bool b30()
    {
        return false;
    }
    virtual bool b31()
    {
        return false;
    }
    virtual bool b32()
    {
        return false;
    }
    virtual bool b33()
    {
        return false;
    }
    virtual bool b34()
    {
        return false;
    }
    virtual bool b35()
    {
        return false;
    }
    virtual bool b36()
    {
        return false;
    }
    virtual bool b37()
    {
        return false;
    }
    virtual bool b38()
    {
        return false;
    }
    virtual bool b39()
    {
        return false;
    }
    virtual bool b40()
    {
        return false;
    }
    virtual bool b41()
    {
        return false;
    }
    virtual bool b42()
    {
        return false;
    }
    virtual bool b43()
    {
        return false;
    }
    virtual bool b44()
    {
        return false;
    }
    virtual bool b45()
    {
        return false;
    }
    virtual bool b46()
    {
        return false;
    }
    virtual bool b47()
    {
        return false;
    }
    virtual bool b48()
    {
        return false;
    }
    virtual bool b49()
    {
        return false;
    }
    virtual bool b50()
    {
        return false;
    }
    virtual bool b51()
    {
        return false;
    }
    virtual bool b52()
    {
        return false;
    }
    virtual bool b53()
    {
        return false;
    }
    virtual bool b54()
    {
        return false;
    }
    virtual bool b55()
    {
        return false;
    }
    virtual bool b56()
    {
        return false;
    }
    virtual bool b57()
    {
        return false;
    }
    virtual bool b58()
    {
        return false;
    }
    virtual bool b59()
    {
        return false;
    }
    virtual bool b60()
    {
        return false;
    }
    virtual bool b61()
    {
        return false;
    }
    virtual bool b62()
    {
        return false;
    }
    virtual bool b63()
    {
        return false;
    }
};

// Actor.h declares slot 0x470 as void Unk_11C(); this condition needs its bool result.
// Retain this virtual interface until the shared declaration supports that signature.
struct FUN_0059ec30Actor : public FUN_0059ec30Base
{
    virtual bool d0()
    {
        return false;
    }
    virtual bool d1()
    {
        return false;
    }
    virtual bool d2()
    {
        return false;
    }
    virtual bool d3()
    {
        return false;
    }
    virtual bool d4()
    {
        return false;
    }
    virtual bool d5()
    {
        return false;
    }
    virtual bool d6()
    {
        return false;
    }
    virtual bool d7()
    {
        return false;
    }
    virtual bool d8()
    {
        return false;
    }
    virtual bool d9()
    {
        return false;
    }
    virtual bool d10()
    {
        return false;
    }
    virtual bool d11()
    {
        return false;
    }
    virtual bool d12()
    {
        return false;
    }
    virtual bool d13()
    {
        return false;
    }
    virtual bool d14()
    {
        return false;
    }
    virtual bool d15()
    {
        return false;
    }
    virtual bool d16()
    {
        return false;
    }
    virtual bool d17()
    {
        return false;
    }
    virtual bool d18()
    {
        return false;
    }
    virtual bool d19()
    {
        return false;
    }
    virtual bool d20()
    {
        return false;
    }
    virtual bool d21()
    {
        return false;
    }
    virtual bool d22()
    {
        return false;
    }
    virtual bool d23()
    {
        return false;
    }
    virtual bool d24()
    {
        return false;
    }
    virtual bool d25()
    {
        return false;
    }
    virtual bool d26()
    {
        return false;
    }
    virtual bool d27()
    {
        return false;
    }
    virtual bool d28()
    {
        return false;
    }
    virtual bool d29()
    {
        return false;
    }
    virtual bool d30()
    {
        return false;
    }
    virtual bool d31()
    {
        return false;
    }
    virtual bool d32()
    {
        return false;
    }
    virtual bool d33()
    {
        return false;
    }
    virtual bool d34()
    {
        return false;
    }
    virtual bool d35()
    {
        return false;
    }
    virtual bool d36()
    {
        return false;
    }
    virtual bool d37()
    {
        return false;
    }
    virtual bool d38()
    {
        return false;
    }
    virtual bool d39()
    {
        return false;
    }
    virtual bool d40()
    {
        return false;
    }
    virtual bool d41()
    {
        return false;
    }
    virtual bool d42()
    {
        return false;
    }
    virtual bool d43()
    {
        return false;
    }
    virtual bool d44()
    {
        return false;
    }
    virtual bool d45()
    {
        return false;
    }
    virtual bool d46()
    {
        return false;
    }
    virtual bool d47()
    {
        return false;
    }
    virtual bool d48()
    {
        return false;
    }
    virtual bool d49()
    {
        return false;
    }
    virtual bool d50()
    {
        return false;
    }
    virtual bool d51()
    {
        return false;
    }
    virtual bool d52()
    {
        return false;
    }
    virtual bool d53()
    {
        return false;
    }
    virtual bool d54()
    {
        return false;
    }
    virtual bool d55()
    {
        return false;
    }
    virtual bool d56()
    {
        return false;
    }
    virtual bool d57()
    {
        return false;
    }
    virtual bool d58()
    {
        return false;
    }
    virtual bool d59()
    {
        return false;
    }
    virtual bool d60()
    {
        return false;
    }
    virtual bool d61()
    {
        return false;
    }
    virtual bool d62()
    {
        return false;
    }
    virtual bool d63()
    {
        return false;
    }
    virtual bool d64()
    {
        return false;
    }
    virtual bool d65()
    {
        return false;
    }
    virtual bool d66()
    {
        return false;
    }
    virtual bool d67()
    {
        return false;
    }
    virtual bool d68()
    {
        return false;
    }
    virtual bool d69()
    {
        return false;
    }
    virtual bool d70()
    {
        return false;
    }
    virtual bool d71()
    {
        return false;
    }
    virtual bool d72()
    {
        return false;
    }
    virtual bool d73()
    {
        return false;
    }
    virtual bool d74()
    {
        return false;
    }
    virtual bool d75()
    {
        return false;
    }
    virtual bool d76()
    {
        return false;
    }
    virtual bool d77()
    {
        return false;
    }
    virtual bool d78()
    {
        return false;
    }
    virtual bool d79()
    {
        return false;
    }
    virtual bool d80()
    {
        return false;
    }
    virtual bool d81()
    {
        return false;
    }
    virtual bool d82()
    {
        return false;
    }
    virtual bool d83()
    {
        return false;
    }
    virtual bool d84()
    {
        return false;
    }
    virtual bool d85()
    {
        return false;
    }
    virtual bool d86()
    {
        return false;
    }
    virtual bool d87()
    {
        return false;
    }
    virtual bool d88()
    {
        return false;
    }
    virtual bool d89()
    {
        return false;
    }
    virtual bool d90()
    {
        return false;
    }
    virtual bool d91()
    {
        return false;
    }
    virtual bool d92()
    {
        return false;
    }
    virtual bool d93()
    {
        return false;
    }
    virtual bool d94()
    {
        return false;
    }
    virtual bool d95()
    {
        return false;
    }
    virtual bool d96()
    {
        return false;
    }
    virtual bool d97()
    {
        return false;
    }
    virtual bool d98()
    {
        return false;
    }
    virtual bool d99()
    {
        return false;
    }
    virtual bool d100()
    {
        return false;
    }
    virtual bool d101()
    {
        return false;
    }
    virtual bool d102()
    {
        return false;
    }
    virtual bool d103()
    {
        return false;
    }
    virtual bool d104()
    {
        return false;
    }
    virtual bool d105()
    {
        return false;
    }
    virtual bool d106()
    {
        return false;
    }
    virtual bool d107()
    {
        return false;
    }
    virtual bool d108()
    {
        return false;
    }
    virtual bool d109()
    {
        return false;
    }
    virtual bool d110()
    {
        return false;
    }
    virtual bool d111()
    {
        return false;
    }
    virtual bool d112()
    {
        return false;
    }
    virtual bool d113()
    {
        return false;
    }
    virtual bool d114()
    {
        return false;
    }
    virtual bool d115()
    {
        return false;
    }
    virtual bool d116()
    {
        return false;
    }
    virtual bool d117()
    {
        return false;
    }
    virtual bool d118()
    {
        return false;
    }
    virtual bool d119()
    {
        return false;
    }
    virtual bool d120()
    {
        return false;
    }
    virtual bool d121()
    {
        return false;
    }
    virtual bool d122()
    {
        return false;
    }
    virtual bool d123()
    {
        return false;
    }
    virtual bool d124()
    {
        return false;
    }
    virtual bool d125()
    {
        return false;
    }
    virtual bool d126()
    {
        return false;
    }
    virtual bool d127()
    {
        return false;
    }
    virtual bool d128()
    {
        return false;
    }
    virtual bool d129()
    {
        return false;
    }
    virtual bool d130()
    {
        return false;
    }
    virtual bool d131()
    {
        return false;
    }
    virtual bool d132()
    {
        return false;
    }
    virtual bool d133()
    {
        return false;
    }
    virtual bool d134()
    {
        return false;
    }
    virtual bool d135()
    {
        return false;
    }
    virtual bool d136()
    {
        return false;
    }
    virtual bool d137()
    {
        return false;
    }
    virtual bool d138()
    {
        return false;
    }
    virtual bool d139()
    {
        return false;
    }
    virtual bool d140()
    {
        return false;
    }
    virtual bool d141()
    {
        return false;
    }
    virtual bool d142()
    {
        return false;
    }
    virtual bool d143()
    {
        return false;
    }
    virtual bool d144()
    {
        return false;
    }
    virtual bool d145()
    {
        return false;
    }
    virtual bool d146()
    {
        return false;
    }
    virtual bool d147()
    {
        return false;
    }
    virtual bool d148()
    {
        return false;
    }
    virtual bool d149()
    {
        return false;
    }
    virtual bool d150()
    {
        return false;
    }
    virtual bool d151()
    {
        return false;
    }
    virtual bool d152()
    {
        return false;
    }
    virtual bool d153()
    {
        return false;
    }
    virtual bool d154()
    {
        return false;
    }
    virtual bool d155()
    {
        return false;
    }
    virtual bool d156()
    {
        return false;
    }
    virtual bool d157()
    {
        return false;
    }
    virtual bool d158()
    {
        return false;
    }
    virtual bool d159()
    {
        return false;
    }
    virtual bool d160()
    {
        return false;
    }
    virtual bool d161()
    {
        return false;
    }
    virtual bool d162()
    {
        return false;
    }
    virtual bool d163()
    {
        return false;
    }
    virtual bool d164()
    {
        return false;
    }
    virtual bool d165()
    {
        return false;
    }
    virtual bool d166()
    {
        return false;
    }
    virtual bool d167()
    {
        return false;
    }
    virtual bool d168()
    {
        return false;
    }
    virtual bool d169()
    {
        return false;
    }
    virtual bool d170()
    {
        return false;
    }
    virtual bool d171()
    {
        return false;
    }
    virtual bool d172()
    {
        return false;
    }
    virtual bool d173()
    {
        return false;
    }
    virtual bool d174()
    {
        return false;
    }
    virtual bool d175()
    {
        return false;
    }
    virtual bool d176()
    {
        return false;
    }
    virtual bool d177()
    {
        return false;
    }
    virtual bool d178()
    {
        return false;
    }
    virtual bool d179()
    {
        return false;
    }
    virtual bool d180()
    {
        return false;
    }
    virtual bool d181()
    {
        return false;
    }
    virtual bool d182()
    {
        return false;
    }
    virtual bool d183()
    {
        return false;
    }
    virtual bool d184()
    {
        return false;
    }
    virtual bool d185()
    {
        return false;
    }
    virtual bool d186()
    {
        return false;
    }
    virtual bool d187()
    {
        return false;
    }
    virtual bool d188()
    {
        return false;
    }
    virtual bool d189()
    {
        return false;
    }
    virtual bool d190()
    {
        return false;
    }
    virtual bool d191()
    {
        return false;
    }
    virtual bool d192()
    {
        return false;
    }
    virtual bool d193()
    {
        return false;
    }
    virtual bool d194()
    {
        return false;
    }
    virtual bool d195()
    {
        return false;
    }
    virtual bool d196()
    {
        return false;
    }
    virtual bool d197()
    {
        return false;
    }
    virtual bool d198()
    {
        return false;
    }
    virtual bool d199()
    {
        return false;
    }
    virtual bool d200()
    {
        return false;
    }
    virtual bool d201()
    {
        return false;
    }
    virtual bool d202()
    {
        return false;
    }
    virtual bool d203()
    {
        return false;
    }
    virtual bool d204()
    {
        return false;
    }
    virtual bool d205()
    {
        return false;
    }
    virtual bool d206()
    {
        return false;
    }
    virtual bool d207()
    {
        return false;
    }
    virtual bool d208()
    {
        return false;
    }
    virtual bool d209()
    {
        return false;
    }
    virtual bool d210()
    {
        return false;
    }
    virtual bool d211()
    {
        return false;
    }
    virtual bool d212()
    {
        return false;
    }
    virtual bool d213()
    {
        return false;
    }
    virtual bool d214()
    {
        return false;
    }
    virtual bool d215()
    {
        return false;
    }
    virtual bool d216()
    {
        return false;
    }
    virtual bool d217()
    {
        return false;
    }
    virtual bool d218()
    {
        return false;
    }
    virtual bool d219()
    {
        return false;
    }
    virtual bool d220()
    {
        return false;
    }
};

// If apRefObject is an actor, stores its d220() value into afReturnValue, optionally debug-logs it, and returns true.
// @fnv 0x0059ec30
// src: XBOX_PDB 0x0059ec30
// pdb: Script::GetAttackedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetAttackedConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor = 0;

    if (apRefObject && reinterpret_cast<FUN_0059ec30Actor*>(apRefObject)->d0())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    if (pactor)
    {
        afReturnValue = reinterpret_cast<FUN_0059ec30Actor*>(pactor)->d220();
    }

    if (DAT_0059ec30_tls[0x268])
    {
        _DebugLog("GetAttacked >> %0.2f", afReturnValue);
    }

    return true;
}

namespace fnv_0059f180 {
extern unsigned int __tls_index;

__declspec(thread) unsigned char FUN_0059f180_tls[0x269];





unsigned int __fastcall _FNV_GetFormType(void* object);
void __cdecl _DebugLog(const char* format, double value);

// Sets afReturnValue to 1.0 when apRefObject's TESNPC has the same TESClass as apParam1, logs the result if TLS flag 0x268 is set, and returns true.
// @fnv 0x0059f180
// src: XBOX_PDB 0x0059f180
// pdb: Script::GetIsClassConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc, pclass
bool __cdecl Script_GetIsClassConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    TESNPC* pnpc = 0;
    if (apRefObject)
    {
        if (_FNV_GetFormType(reinterpret_cast<void*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext())) == 0x2a)
            pnpc = reinterpret_cast<TESNPC*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());
    }

    TESClass* pclass = 0;
    if (apParam1)
    {
        if (_FNV_GetFormType(apParam1) == 7)
            pclass = reinterpret_cast<TESClass*>(apParam1);
    }

    if (pnpc && pclass && pnpc->TESActorBase::GetClass() == pclass)
        afReturnValue = 1.0;

    if (FUN_0059f180_tls[0x268])
        _DebugLog("GetIsClass >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_0059f180

namespace fnv_0059f240 {





unsigned int __fastcall _FNV_GetFormType(unsigned int formID);
void __cdecl _DebugLog(const char* format, ...);

struct FUN_0059f240_ThreadLocal
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

__declspec(thread) FUN_0059f240_ThreadLocal FUN_0059f240_ThreadLocalData;

// Sets afReturnValue to 1.0 if apRefObject's TESNPC race matches apParam1's TESRace, else 0.0, and logs the result when thread-local logging is enabled.
// @fnv 0x0059f240
// src: XBOX_PDB 0x0059f240
// pdb: Script::GetIsRaceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc, prace
bool __cdecl Script_GetIsRaceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    TESNPC* pnpc = 0;
    if (apRefObject)
    {
        if (_FNV_GetFormType(reinterpret_cast<TESObject*>(apRefObject)->GetNext()) == 42)
            pnpc = reinterpret_cast<TESNPC*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext());
    }

    TESRace* prace = 0;
    if (apParam1)
    {
        if (_FNV_GetFormType(reinterpret_cast<unsigned int>(apParam1)) == 12)
            prace = static_cast<TESRace*>(apParam1);
    }

    if (pnpc)
    {
        if (prace)
        {
            if (pnpc->TESNPC_GetRace() == prace)
                afReturnValue = 1.0;
        }
    }

    if (FUN_0059f240_ThreadLocalData.enabled)
        _DebugLog("GetIsRace >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_0059f240

namespace fnv_0059f300 {
extern unsigned int __tls_index;
extern int __fastcall _FNV_GetFormType(unsigned int form);
extern void __cdecl _DebugLog(const char* format, double value);




extern __declspec(thread) unsigned char g_bDebugLog;

// Sets afReturnValue to 1.0 if apRefObject's next form is a creature whose creature type equals apParam1, else 0.0, and logs the result when g_bDebugLog is set.
// @fnv 0x0059f300
// src: XBOX_PDB 0x0059f300
// pdb: Script::GetIsCreatureTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pcreature, itype
bool __cdecl Script_GetIsCreatureTypeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESCreature* pcreature;
    int iCreatureType;

    afReturnValue = 0.0;
    pcreature = 0;

    if (apRefObject)
    {
        if (_FNV_GetFormType(((TESObject*)apRefObject)->GetNext()) == 0x2b)
        {
            pcreature = (TESCreature*)((TESObject*)apRefObject)->GetNext();
        }
    }

    iCreatureType = (int)apParam1;

    if (pcreature && static_cast<const TESCreature*>(pcreature)->GetCreatureType() == iCreatureType)
    {
        afReturnValue = 1.0;
    }

    if (g_bDebugLog)
    {
        _DebugLog("GetIsCreatureType >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_0059f300

extern int __tls_index;
extern __declspec(thread) unsigned char FUN_tls_debug[0x269];


struct TESObjectREFRVirtualHelper
{
    virtual void f00() = 0;
    virtual void f01() = 0;
    virtual void f02() = 0;
    virtual void f03() = 0;
    virtual void f04() = 0;
    virtual void f05() = 0;
    virtual void f06() = 0;
    virtual void f07() = 0;
    virtual void f08() = 0;
    virtual void f09() = 0;
    virtual void f10() = 0;
    virtual void f11() = 0;
    virtual void f12() = 0;
    virtual void f13() = 0;
    virtual void f14() = 0;
    virtual void f15() = 0;
    virtual void f16() = 0;
    virtual void f17() = 0;
    virtual void f18() = 0;
    virtual void f19() = 0;
    virtual void f20() = 0;
    virtual void f21() = 0;
    virtual void f22() = 0;
    virtual void f23() = 0;
    virtual void f24() = 0;
    virtual void f25() = 0;
    virtual void f26() = 0;
    virtual void f27() = 0;
    virtual void f28() = 0;
    virtual void f29() = 0;
    virtual void f30() = 0;
    virtual void f31() = 0;
    virtual void f32() = 0;
    virtual void f33() = 0;
    virtual void f34() = 0;
    virtual void f35() = 0;
    virtual void f36() = 0;
    virtual void f37() = 0;
    virtual void f38() = 0;
    virtual void f39() = 0;
    virtual void f40() = 0;
    virtual void f41() = 0;
    virtual void f42() = 0;
    virtual void f43() = 0;
    virtual void f44() = 0;
    virtual void f45() = 0;
    virtual void f46() = 0;
    virtual void f47() = 0;
    virtual void f48() = 0;
    virtual void f49() = 0;
    virtual void f50() = 0;
    virtual void f51() = 0;
    virtual void f52() = 0;
    virtual void f53() = 0;
    virtual void f54() = 0;
    virtual void f55() = 0;
    virtual void f56() = 0;
    virtual void f57() = 0;
    virtual void f58() = 0;
    virtual void f59() = 0;
    virtual void f60() = 0;
    virtual void f61() = 0;
    virtual void f62() = 0;
    virtual void f63() = 0;
    virtual bool GetBlockPostAnim() = 0;
};

void __cdecl _DebugLog(const char* format, double value);

// @fnv 0x005a0260
// src: XBOX_RETAIL_PDB 0x005a0260 (was EXE)
// pdb: Script::GetAlertConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetAlertConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    Actor* pactor = 0;

    if (apRefObject && ((TESObjectREFRVirtualHelper*)apRefObject)->GetBlockPostAnim())
    {
        pactor = (Actor*)apRefObject;
    }

    if (pactor)
    {
        afReturnValue = ((Actor*)pactor)->IsCurrentlyAlerted();

        if (FUN_tls_debug[0x268])
        {
            _DebugLog("GetIsAlerted: %0.2f", afReturnValue);
        }
    }

    return true;
}

class NiFixedString;
namespace fnv_005a0710 {




class Model : public NiAVObject
{
};

class P09H
{
  public:
    NiAVObject* GetReferenceType();
};

struct FUN_00571550_shell
{
    Model* TESObjectREFR_GetActorBone_00571530(NiAVObject* object, NiFixedString* string);
};

struct TESObjectREFR_AnimationExt
{
    NiAVObject* TESObjectREFR_GetActorBone(NiNode* node, char const* string);
};

struct TLSData
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

__declspec(thread) TLSData g_tlsData;

NiFixedString* __cdecl FixedStrings_QBip01Spine(void);
bool __cdecl bhkNiCollisionObject_GetFaceUp(NiAVObject* apRoot, int apName);
void __cdecl _DebugLog(char const* format, double value);

// Sets result to 1.0 when the reference is an actor whose spine node is missing or passes FUN_00c6b7b0, logs it if TLS enabled, and returns true.
// @fnv 0x005a0710
// src: XBOX_PDB 0x005a0710
// pdb: Script::IsFacingUpConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, proot, p3d
bool Script_IsFacingUpConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor;

    afReturnValue = 0.0;
    pactor = 0;

    if (apRefObject)
    {
        if (apRefObject->IsActor())
            pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    if (pactor)
    {
        NiAVObject* proot;
        NiAVObject* p3d4;

        proot = reinterpret_cast<P09H*>(pactor)->GetReferenceType();
        p3d4 = reinterpret_cast<FUN_00571550_shell*>(pactor)->TESObjectREFR_GetActorBone_00571530(proot, FixedStrings_QBip01Spine());

        if (!p3d4)
            p3d4 = reinterpret_cast<TESObjectREFR_AnimationExt*>(pactor)->TESObjectREFR_GetActorBone(reinterpret_cast<NiNode*>(proot), "Bip01 Spine01");

        if (!p3d4 || bhkNiCollisionObject_GetFaceUp(p3d4, 0))
            afReturnValue = 1.0;
    }

    if (g_tlsData.enabled)
        _DebugLog("Is Facing Up >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a0710

class NiFixedString;
namespace fnv_005a0800 {


struct Model : NiAVObject
{
};


struct ActorVirtual
{
    virtual bool f00() = 0;
    virtual bool f01() = 0;
    virtual bool f02() = 0;
    virtual bool f03() = 0;
    virtual bool f04() = 0;
    virtual bool f05() = 0;
    virtual bool f06() = 0;
    virtual bool f07() = 0;
    virtual bool f08() = 0;
    virtual bool f09() = 0;
    virtual bool f10() = 0;
    virtual bool f11() = 0;
    virtual bool f12() = 0;
    virtual bool f13() = 0;
    virtual bool f14() = 0;
    virtual bool f15() = 0;
    virtual bool f16() = 0;
    virtual bool f17() = 0;
    virtual bool f18() = 0;
    virtual bool f19() = 0;
    virtual bool f20() = 0;
    virtual bool f21() = 0;
    virtual bool f22() = 0;
    virtual bool f23() = 0;
    virtual bool f24() = 0;
    virtual bool f25() = 0;
    virtual bool f26() = 0;
    virtual bool f27() = 0;
    virtual bool f28() = 0;
    virtual bool f29() = 0;
    virtual bool f30() = 0;
    virtual bool f31() = 0;
    virtual bool f32() = 0;
    virtual bool f33() = 0;
    virtual bool f34() = 0;
    virtual bool f35() = 0;
    virtual bool f36() = 0;
    virtual bool f37() = 0;
    virtual bool f38() = 0;
    virtual bool f39() = 0;
    virtual bool f40() = 0;
    virtual bool f41() = 0;
    virtual bool f42() = 0;
    virtual bool f43() = 0;
    virtual bool f44() = 0;
    virtual bool f45() = 0;
    virtual bool f46() = 0;
    virtual bool f47() = 0;
    virtual bool f48() = 0;
    virtual bool f49() = 0;
    virtual bool f50() = 0;
    virtual bool f51() = 0;
    virtual bool f52() = 0;
    virtual bool f53() = 0;
    virtual bool f54() = 0;
    virtual bool f55() = 0;
    virtual bool f56() = 0;
    virtual bool f57() = 0;
    virtual bool f58() = 0;
    virtual bool f59() = 0;
    virtual bool f60() = 0;
    virtual bool f61() = 0;
    virtual bool f62() = 0;
    virtual bool f63() = 0;
    virtual bool GetBlockPostAnim() = 0;
};

struct P09H : Actor
{
    int GetReferenceType();
};

struct FUN_00571550_shell : Actor
{
    Model* TESObjectREFR_GetActorBone_00571530(int, int);
};

NiFixedString* __cdecl FixedStrings_QBip01Spine();
bool __cdecl bhkNiCollisionObject_GetLeftUp(Model*, int);
void __cdecl _DebugLog(const char*, ...);
extern int __tls_index;
extern __declspec(thread) bool g_bIsLeftUp;

// @fnv 0x005a0800
// src: XBOX_PDB 0x005a0800
// pdb: Script::IsLeftUpConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, proot, p3d
bool __cdecl Script_IsLeftUpConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int pactor;
    NiAVObject* proot;
    Actor* p3d;

    afReturnValue = 0.0;

    p3d = 0;
    if (apRefObject)
    {
        if (reinterpret_cast<ActorVirtual*>(apRefObject)->GetBlockPostAnim())
            p3d = reinterpret_cast<Actor*>(apRefObject);
    }

    if (p3d)
    {
        pactor = reinterpret_cast<P09H*>(p3d)->GetReferenceType();

        proot = reinterpret_cast<NiAVObject*>(
            reinterpret_cast<FUN_00571550_shell*>(p3d)->TESObjectREFR_GetActorBone_00571530(pactor, reinterpret_cast<int>(FixedStrings_QBip01Spine())));

        if (!proot || bhkNiCollisionObject_GetLeftUp(reinterpret_cast<Model*>(proot), 0))
            afReturnValue = 1.0;
    }

    if (g_bIsLeftUp)
        _DebugLog("Is Left Up >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a0800

namespace fnv_005a09b0 {

// Exe 0x005a09b0: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
class TesconditionfunctionsOffset08View
{
  public:
    TESObjectWEAP* GetFlags(void);
};




class LogDate
{
  public:
    virtual int f00()
    {
        return 0;
    }
    virtual int f01()
    {
        return 0;
    }
    virtual int f02()
    {
        return 0;
    }
    virtual int f03()
    {
        return 0;
    }
    virtual int f04()
    {
        return 0;
    }
    virtual int f05()
    {
        return 0;
    }
    virtual int f06()
    {
        return 0;
    }
    virtual int f07()
    {
        return 0;
    }
    virtual int f08()
    {
        return 0;
    }
    virtual int f09()
    {
        return 0;
    }
    virtual int f10()
    {
        return 0;
    }
    virtual int f11()
    {
        return 0;
    }
    virtual int f12()
    {
        return 0;
    }
    virtual int f13()
    {
        return 0;
    }
    virtual int f14()
    {
        return 0;
    }
    virtual int f15()
    {
        return 0;
    }
    virtual int f16()
    {
        return 0;
    }
    virtual int f17()
    {
        return 0;
    }
    virtual int f18()
    {
        return 0;
    }
    virtual int f19()
    {
        return 0;
    }
    virtual int f20()
    {
        return 0;
    }
    virtual int f21()
    {
        return 0;
    }
    virtual int f22()
    {
        return 0;
    }
    virtual int f23()
    {
        return 0;
    }
    virtual int f24()
    {
        return 0;
    }
    virtual int f25()
    {
        return 0;
    }
    virtual int f26()
    {
        return 0;
    }
    virtual int f27()
    {
        return 0;
    }
    virtual int f28()
    {
        return 0;
    }
    virtual int f29()
    {
        return 0;
    }
    virtual int f30()
    {
        return 0;
    }
    virtual int f31()
    {
        return 0;
    }
    virtual int f32()
    {
        return 0;
    }
    virtual int f33()
    {
        return 0;
    }
    virtual int f34()
    {
        return 0;
    }
    virtual int f35()
    {
        return 0;
    }
    virtual int f36()
    {
        return 0;
    }
    virtual int f37()
    {
        return 0;
    }
    virtual int f38()
    {
        return 0;
    }
    virtual int f39()
    {
        return 0;
    }
    virtual int f40()
    {
        return 0;
    }
    virtual int f41()
    {
        return 0;
    }
    virtual int f42()
    {
        return 0;
    }
    virtual int f43()
    {
        return 0;
    }
    virtual int f44()
    {
        return 0;
    }
    virtual int f45()
    {
        return 0;
    }
    virtual int f46()
    {
        return 0;
    }
    virtual int f47()
    {
        return 0;
    }
    virtual int f48()
    {
        return 0;
    }
    virtual int f49()
    {
        return 0;
    }
    virtual int f50()
    {
        return 0;
    }
    virtual int f51()
    {
        return 0;
    }
    virtual int f52()
    {
        return 0;
    }
    virtual int f53()
    {
        return 0;
    }
    virtual int f54()
    {
        return 0;
    }
    virtual int f55()
    {
        return 0;
    }
    virtual int f56()
    {
        return 0;
    }
    virtual int f57()
    {
        return 0;
    }
    virtual int f58()
    {
        return 0;
    }
    virtual int f59()
    {
        return 0;
    }
    virtual int f60()
    {
        return 0;
    }
    virtual int f61()
    {
        return 0;
    }
    virtual int f62()
    {
        return 0;
    }
    virtual int f63()
    {
        return 0;
    }
    virtual int f64()
    {
        return 0;
    }
    virtual int f65()
    {
        return 0;
    }
    virtual int f66()
    {
        return 0;
    }
    virtual int f67()
    {
        return 0;
    }
    virtual int f68()
    {
        return 0;
    }
    virtual int f69()
    {
        return 0;
    }
    virtual int f70()
    {
        return 0;
    }
    virtual int f71()
    {
        return 0;
    }
    virtual int f72()
    {
        return 0;
    }
    virtual int f73()
    {
        return 0;
    }
    virtual int f74()
    {
        return 0;
    }
    virtual int f75()
    {
        return 0;
    }
    virtual int f76()
    {
        return 0;
    }
    virtual int f77()
    {
        return 0;
    }
    virtual int f78()
    {
        return 0;
    }
    virtual int f79()
    {
        return 0;
    }
    virtual int f80()
    {
        return 0;
    }
    virtual int f81()
    {
        return 0;
    }
    virtual TesconditionfunctionsOffset08View* GetItemChange()
    {
        return 0;
    }
};

int __fastcall _FNV_GetFormType(TESObjectWEAP* object);
void __cdecl _DebugLog(const char* format, ...);

extern int DAT_0118a838[];
extern int __tls_index;
extern __declspec(thread) unsigned char DAT_tls_data[0x269];

// @fnv 0x005a09b0
// src: XBOX_PDB 0x005a09b0
// pdb: Script::GetWeaponAnimTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pweapdata, pweap
bool __cdecl Script_GetWeaponAnimTypeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor;
    InventoryStackRecord* pweapdata;
    TESObjectWEAP* pweap;

    afReturnValue = 0.0;
    pactor = 0;

    if (apRefObject && apRefObject->IsActor())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
    }

    if (pactor && reinterpret_cast<TES*>(pactor)->GetLogDate())
    {
        pweapdata = reinterpret_cast<InventoryStackRecord*>(
            reinterpret_cast<LogDate*>(reinterpret_cast<TES*>(pactor)->GetLogDate())->GetItemChange());

        pweap = 0;
        if (pweapdata && pweapdata->GetFlags() && _FNV_GetFormType(pweapdata->GetFlags()) == 0x28)
        {
            pweap = reinterpret_cast<TESObjectWEAP*>(pweapdata->GetFlags());
        }

        if (pweap)
        {
            afReturnValue = DAT_0118a838[pweap->GetWeaponType()];
        }
        else
        {
            afReturnValue = 1.0;
        }
    }

    if (DAT_tls_data[0x268])
    {
        _DebugLog("Get Weapon Anim >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_005a09b0

extern __declspec(thread) unsigned char FUN_005a1900_tls[0x269];
extern void __cdecl _DebugLog(const char* format, double value);

struct FUN_005a1900_VTable
{
    virtual bool Probe00();
    virtual bool Probe01();
    virtual bool Probe02();
    virtual bool Probe03();
    virtual bool Probe04();
    virtual bool Probe05();
    virtual bool Probe06();
    virtual bool Probe07();
    virtual bool Probe08();
    virtual bool Probe09();
    virtual bool Probe10();
    virtual bool Probe11();
    virtual bool Probe12();
    virtual bool Probe13();
    virtual bool Probe14();
    virtual bool Probe15();
    virtual bool Probe16();
    virtual bool Probe17();
    virtual bool Probe18();
    virtual bool Probe19();
    virtual bool Probe20();
    virtual bool Probe21();
    virtual bool Probe22();
    virtual bool Probe23();
    virtual bool Probe24();
    virtual bool Probe25();
    virtual bool Probe26();
    virtual bool Probe27();
    virtual bool Probe28();
    virtual bool Probe29();
    virtual bool Probe30();
    virtual bool Probe31();
    virtual bool Probe32();
    virtual bool Probe33();
    virtual bool Probe34();
    virtual bool Probe35();
    virtual bool Probe36();
    virtual bool Probe37();
    virtual bool Probe38();
    virtual bool Probe39();
    virtual bool Probe40();
    virtual bool Probe41();
    virtual bool Probe42();
    virtual bool Probe43();
    virtual bool Probe44();
    virtual bool Probe45();
    virtual bool Probe46();
    virtual bool Probe47();
    virtual bool Probe48();
    virtual bool Probe49();
    virtual bool Probe50();
    virtual bool Probe51();
    virtual bool Probe52();
    virtual bool Probe53();
    virtual bool Probe54();
    virtual bool Probe55();
    virtual bool Probe56();
    virtual bool Probe57();
    virtual bool Probe58();
    virtual bool Probe59();
    virtual bool Probe60();
    virtual bool Probe61();
    virtual bool Probe62();
    virtual bool Probe63();
    virtual bool Probe64();
    virtual bool Probe65();
    virtual bool Probe66();
    virtual bool Probe67();
    virtual bool Probe68();
    virtual bool Probe69();
    virtual bool Probe70();
    virtual bool Probe71();
    virtual bool Probe72();
    virtual bool Probe73();
    virtual bool Probe74();
    virtual bool Probe75();
    virtual bool Probe76();
    virtual bool Probe77();
    virtual bool Probe78();
    virtual bool Probe79();
    virtual bool Probe80();
    virtual bool Probe81();
    virtual bool Probe82();
    virtual bool Probe83();
    virtual bool Probe84();
    virtual bool Probe85();
    virtual bool Probe86();
    virtual bool Probe87();
    virtual bool Probe88();
    virtual bool Probe89();
    virtual bool Probe90();
    virtual bool Probe91();
    virtual bool Probe92();
    virtual bool Probe93();
    virtual bool Probe94();
    virtual bool Probe95();
    virtual bool Probe96();
    virtual bool Probe97();
    virtual bool Probe98();
    virtual bool Probe99();
    virtual bool Probe100();
    virtual bool Probe101();
    virtual bool Probe102();
    virtual bool Probe103();
    virtual bool Probe104();
    virtual bool Probe105();
    virtual bool Probe106();
    virtual bool Probe107();
    virtual bool Probe108();
    virtual bool Probe109();
    virtual bool Probe110();
    virtual bool Probe111();
    virtual bool Probe112();
    virtual bool Probe113();
    virtual bool Probe114();
    virtual bool Probe115();
    virtual bool Probe116();
    virtual bool Probe117();
    virtual bool Probe118();
    virtual bool Probe119();
    virtual bool Probe120();
    virtual bool Probe121();
    virtual bool Probe122();
    virtual bool Probe123();
    virtual bool Probe124();
    virtual bool Probe125();
    virtual bool Probe126();
    virtual bool Probe127();
    virtual bool Probe128();
    virtual bool Probe129();
    virtual bool Probe130();
    virtual bool Probe131();
    virtual bool Probe132();
    virtual bool Probe133();
    virtual bool Probe134();
    virtual bool Probe135();
    virtual bool Probe136();
    virtual bool Probe137();
    virtual bool Probe138();
    virtual bool Probe139();
    virtual bool Probe140();
    virtual bool Probe141();
    virtual bool Probe142();
    virtual bool Probe143();
    virtual bool Probe144();
    virtual bool Probe145();
    virtual bool Probe146();
    virtual bool Probe147();
    virtual bool Probe148();
    virtual bool Probe149();
    virtual bool Probe150();
    virtual bool Probe151();
    virtual bool Probe152();
    virtual bool Probe153();
    virtual bool Probe154();
    virtual bool Probe155();
    virtual bool Probe156();
    virtual bool Probe157();
    virtual bool Probe158();
    virtual bool Probe159();
    virtual bool Probe160();
    virtual bool Probe161();
    virtual bool Probe162();
    virtual bool Probe163();
    virtual bool Probe164();
    virtual bool Probe165();
    virtual bool Probe166();
    virtual bool Probe167();
    virtual bool Probe168();
    virtual bool Probe169();
    virtual bool Probe170();
    virtual bool Probe171();
    virtual bool Probe172();
    virtual bool Probe173();
    virtual bool Probe174();
    virtual bool Probe175();
    virtual bool Probe176();
    virtual bool Probe177();
    virtual bool Probe178();
    virtual bool Probe179();
    virtual bool Probe180();
    virtual bool Probe181();
    virtual bool Probe182();
    virtual bool Probe183();
    virtual bool Probe184();
    virtual bool Probe185();
    virtual bool Probe186();
    virtual bool Probe187();
    virtual bool Probe188();
    virtual bool Probe189();
    virtual bool Probe190();
    virtual bool Probe191();
    virtual bool Probe192();
    virtual bool Probe193();
    virtual bool Probe194();
    virtual bool Probe195();
    virtual bool Probe196();
    virtual bool Probe197();
    virtual bool Probe198();
    virtual bool Probe199();
    virtual bool Probe200();
    virtual bool Probe201();
    virtual bool Probe202();
    virtual bool Probe203();
    virtual bool Probe204();
    virtual bool Probe205();
    virtual bool Probe206();
    virtual bool Probe207();
    virtual bool Probe208();
    virtual bool Probe209();
    virtual bool Probe210();
    virtual bool Probe211();
    virtual bool Probe212();
    virtual bool Probe213();
    virtual bool Probe214();
    virtual bool Probe215();
    virtual bool Probe216();
    virtual bool Probe217();
    virtual bool Probe218();
    virtual bool Probe219();
    virtual bool Probe220();
    virtual bool Probe221();
    virtual bool Probe222();
    virtual bool Probe223();
    virtual bool Probe224();
    virtual bool Probe225();
    virtual bool Probe226();
    virtual bool Probe227();
    virtual bool Probe228();
    virtual bool Probe229();
    virtual bool Probe230();
    virtual bool Probe231();
    virtual bool Probe232();
    virtual bool Probe233();
    virtual bool Probe234();
    virtual bool Probe235();
    virtual bool Probe236();
    virtual bool Probe237();
    virtual bool Probe238();
    virtual bool Probe239();
    virtual bool Probe240();
    virtual bool Probe241();
    virtual bool Probe242();
    virtual bool Probe243();
    virtual bool Probe244();
    virtual bool Probe245();
    virtual bool Probe246();
    virtual bool Probe247();
    virtual bool Probe248();
    virtual bool Probe249();
    virtual bool Probe250();
    virtual bool Probe251();
    virtual bool Probe252();
    virtual bool Probe253();
    virtual bool Probe254();
    virtual bool Probe255();
    virtual bool Probe256();
    virtual bool Probe257();
    virtual bool Probe258();
    virtual bool Probe259();
    virtual bool Probe260();
    virtual bool Probe261();
    virtual bool Probe262();
    virtual bool Probe263();
    virtual bool Probe264();
    virtual bool Probe265();
    virtual bool Probe266();
    virtual bool Probe267();
    virtual bool Probe268();
    virtual bool Probe269();
    virtual bool Probe270();
    virtual bool Probe271();
    virtual bool Probe272();
    virtual bool Probe273();
    virtual bool Probe274();
};

// Sets result to 1.0 if the reference is an Actor whose Probe274 check passes, otherwise 0.0, and logs the value when the TLS debug flag is set.
// @fnv 0x005a1900
// src: XBOX_PDB 0x005a1900
// pdb: Script::IsTrespassingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsTrespassingConditionFunction(TESObjectREFR* reference, void* apUnused1, void* apUnused2, double& afReturnValue)
{
    afReturnValue = 0.0;

    Actor* pactor = 0;

    if (reference != 0)
    {
        if (reinterpret_cast<FUN_005a1900_VTable*>(reference)->Probe64())
        {
            pactor = reinterpret_cast<Actor*>(reference);
        }
    }

    if (pactor != 0)
    {
        if (reinterpret_cast<FUN_005a1900_VTable*>(pactor)->Probe274())
        {
            afReturnValue = 1.0;
        }
    }

    if (FUN_005a1900_tls[0x268] != 0)
    {
        _DebugLog("Is Trespassing Value %0.2f", afReturnValue);
    }

    return true;
}

struct V0
{
    virtual bool v00();
};
struct V1 : V0
{
    virtual bool v01();
};
struct V2 : V1
{
    virtual bool v02();
};
struct V3 : V2
{
    virtual bool v03();
};
// Preserve this unrelated vtable ladder without shadowing the shared SIMD V4.
struct V5 : V3
{
    virtual bool v04();
    virtual bool v05();
};
struct V6 : V5
{
    virtual bool v06();
};
struct V7 : V6
{
    virtual bool v07();
};
struct V8 : V7
{
    virtual bool v08();
};
struct V9 : V8
{
    virtual bool v09();
};
struct V10 : V9
{
    virtual bool v10();
};
struct V11 : V10
{
    virtual bool v11();
};
struct V12 : V11
{
    virtual bool v12();
};
struct V13 : V12
{
    virtual bool v13();
};
struct V14 : V13
{
    virtual bool v14();
};
struct V15 : V14
{
    virtual bool v15();
};
struct V16 : V15
{
    virtual bool v16();
};
struct V17 : V16
{
    virtual bool v17();
};
struct V18 : V17
{
    virtual bool v18();
};
struct V19 : V18
{
    virtual bool v19();
};
struct V20 : V19
{
    virtual bool v20();
};
struct V21 : V20
{
    virtual bool v21();
};
struct V22 : V21
{
    virtual bool v22();
};
struct V23 : V22
{
    virtual bool v23();
};
struct V24 : V23
{
    virtual bool v24();
};
struct V25 : V24
{
    virtual bool v25();
};
struct V26 : V25
{
    virtual bool v26();
};
struct V27 : V26
{
    virtual bool v27();
};
struct V28 : V27
{
    virtual bool v28();
};
struct V29 : V28
{
    virtual bool v29();
};
struct V30 : V29
{
    virtual bool v30();
};
struct V31 : V30
{
    virtual bool v31();
};
struct V32 : V31
{
    virtual bool v32();
};
struct V33 : V32
{
    virtual bool v33();
};
struct V34 : V33
{
    virtual bool v34();
};
struct V35 : V34
{
    virtual bool v35();
};
struct V36 : V35
{
    virtual bool v36();
};
struct V37 : V36
{
    virtual bool v37();
};
struct V38 : V37
{
    virtual bool v38();
};
struct V39 : V38
{
    virtual bool v39();
};
struct V40 : V39
{
    virtual bool v40();
};
struct V41 : V40
{
    virtual bool v41();
};
struct V42 : V41
{
    virtual bool v42();
};
struct V43 : V42
{
    virtual bool v43();
};
struct V44 : V43
{
    virtual bool v44();
};
struct V45 : V44
{
    virtual bool v45();
};
struct V46 : V45
{
    virtual bool v46();
};
struct V47 : V46
{
    virtual bool v47();
};
struct V48 : V47
{
    virtual bool v48();
};
struct V49 : V48
{
    virtual bool v49();
};
struct V50 : V49
{
    virtual bool v50();
};
struct V51 : V50
{
    virtual bool v51();
};
struct V52 : V51
{
    virtual bool v52();
};
struct V53 : V52
{
    virtual bool v53();
};
struct V54 : V53
{
    virtual bool v54();
};
struct V55 : V54
{
    virtual bool v55();
};
struct V56 : V55
{
    virtual bool v56();
};
struct V57 : V56
{
    virtual bool v57();
};
struct V58 : V57
{
    virtual bool v58();
};
struct V59 : V58
{
    virtual bool v59();
};
struct V60 : V59
{
    virtual bool v60();
};
struct V61 : V60
{
    virtual bool v61();
};
struct V62 : V61
{
    virtual bool v62();
};
struct V63 : V62
{
    virtual bool v63();
};
struct V64 : V63
{
    virtual bool v64();
};

struct S008a69d0
{
    bool Actor_IsContinuingPackageforPC();
};

void __cdecl _DebugLog(const char* format, ...);
__declspec(thread) bool bConditionFunctionDebug;

// @fnv 0x005a1a40
// src: XBOX_PDB 0x005a1a40
// pdb: Script::IsContinuingPackagePCNearConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsContinuingPackagePCNearConditionFunction(TESObjectREFR* apRefObject, void*, void*, double& afReturnValue)
{
    afReturnValue = 0.0;

    Actor* pactor = 0;
    if (apRefObject && reinterpret_cast<V64*>(apRefObject)->v64())
        pactor = reinterpret_cast<Actor*>(apRefObject);

    if (pactor)
        afReturnValue = reinterpret_cast<S008a69d0*>(pactor)->Actor_IsContinuingPackageforPC();

    if (bConditionFunctionDebug)
        _DebugLog("is continuing package near PC value %0.2f", afReturnValue);

    return true;
}

namespace fnv_005a1ad0 {







NiFixedString const& __cdecl BSXFlags_Tag(void);
BSXFlags* __cdecl _UseSaveGameBlocks(BSXFlags* blocks, NiExtraData* extra);
void __cdecl _DebugLog(char const* format, double value);

extern BSXFlags _g_01202de0;

struct FUN_005a1ad0_ThreadData
{
    unsigned char padding[0x268];
    unsigned char debugLogEnabled;
};

__declspec(thread) FUN_005a1ad0_ThreadData g_FUN_005a1ad0_ThreadData;

// @fnv 0x005a1ad0
// src: XBOX_PDB 0x005a1ad0
// pdb: Script::CanHaveFlamesConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pextra, pbsx
bool __cdecl Script_CanHaveFlamesConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    NiExtraData* pExtraData;

    afReturnValue = 0.0;

    if (apRefObject)
    {
        pExtraData = apRefObject->GetNiNode()->GetExtraData(BSXFlags_Tag());

        if (pExtraData)
        {
            BSXFlags* pBSXFlags = _UseSaveGameBlocks(&_g_01202de0, pExtraData);
            afReturnValue = pBSXFlags->GetAddon() ? 1.0f : 0.0f;
        }
    }

    if (g_FUN_005a1ad0_ThreadData.debugLogEnabled)
        _DebugLog("CanHaveFlames >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a1ad0

struct ConditionActorDetection : Actor
{
    int Actor_GetDetectionLevelValue(Actor* apActor);
};

// src: XBOX_PDB 0x008a81e0
int ConditionActorDetection::Actor_GetDetectionLevelValue(Actor* apActor)
{
    return 0;
}

struct FUN_0055d520_shell
{
    char* TESObjectREFR_GetFullName();
};

// src: XBOX_PDB 0x0055d520
char* FUN_0055d520_shell::TESObjectREFR_GetFullName()
{
    return 0;
}

void __cdecl _DebugLog(char const* format, ...)
{}

extern int __tls_index;
__declspec(thread) unsigned char g_tlsDebugEnabled[0x269];

// @fnv 0x005a1ee0
// src: XBOX_PDB 0x005a1ee0
// pdb: Script::GetDetectionLevelConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor, pTarget
bool __cdecl Script_GetDetectionLevelConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    if (apRefObject)
    {
        afReturnValue = 0.0;

        Actor* pActor = 0;
        if (apRefObject && apRefObject->IsActor())
        {
            pActor = reinterpret_cast<Actor*>(apRefObject);
        }

        Actor* pTarget = reinterpret_cast<Actor*>(apParam1);
        if (pActor && pTarget)
        {
            afReturnValue = reinterpret_cast<ConditionActorDetection*>(pActor)->Actor_GetDetectionLevelValue(pTarget);

            if (g_tlsDebugEnabled[0x268])
            {
                _DebugLog("%s detects %s at level %.02f", reinterpret_cast<FUN_0055d520_shell*>(pActor)->TESObjectREFR_GetFullName(),
                          reinterpret_cast<FUN_0055d520_shell*>(pTarget)->TESObjectREFR_GetFullName(), afReturnValue);
            }
        }
    }

    return true;
}

namespace fnv_005a1fa0 {
extern unsigned int __tls_index;
extern __declspec(thread) unsigned char FUN_tls_context[0x269];
extern void __cdecl _DebugLog(char const*, ...);


// Sets afReturnValue to 1.0 when apRefObject is an actor whose FUN_005a2030 returns true, logs the result if the TLS flag is set, and returns true.
// @fnv 0x005a1fa0
// src: XBOX_PDB 0x005a1fa0
// pdb: Script::IsSwimmingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool __cdecl Script_IsSwimmingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pact = 0;

    if (apRefObject && apRefObject->IsActor())
        pact = reinterpret_cast<Actor*>(apRefObject);

    if (pact && reinterpret_cast<Actor*>(pact)->IsSwimming_005a2030())
        afReturnValue = 1.0;

    if (FUN_tls_context[0x268])
        _DebugLog("Is Swimming >> %0.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a1fa0

namespace fnv_005a2440 {
extern int __tls_index;

struct TLSData
{
    unsigned char padding[0x268];
    unsigned char debugEnabled;
};

extern __declspec(thread) TLSData tlsData;

void __cdecl _DebugLog(const char*, ...);

// @fnv 0x005a2440
// src: XBOX_PDB 0x005a2440
// pdb: Script::IsSpellTargetConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmagicItem, pactor
bool __cdecl Script_IsSpellTargetConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactorTarget;

    afReturnValue = 0.0;
    pactorTarget = 0;

    if (apRefObject && apRefObject->IsActor())
    {
        pactorTarget = reinterpret_cast<Actor*>(apRefObject);
    }

    {
        MagicItem* pmagicItem = reinterpret_cast<MagicItem*>(apParam1);
        // TESObjectREFR::Unk_67 is the virtual magic-target getter, but the
        // shared declaration currently returns void. Keep its original slot.
        typedef MagicTarget* (__thiscall* GetMagicTargetFunction)(Actor*);

        if (pactorTarget && pmagicItem &&
            reinterpret_cast<GetMagicTargetFunction>((*reinterpret_cast<void***>(pactorTarget))[103])(pactorTarget)
                ->HasSpell(pmagicItem, true))
        {
            afReturnValue = 1.0;
        }
    }

    if (tlsData.debugEnabled)
    {
        _DebugLog("Is Spell Target >> %0.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_005a2440

struct VirtualActor
{
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
    virtual void f48();
    virtual void f49();
    virtual void f50();
    virtual void f51();
    virtual void f52();
    virtual void f53();
    virtual void f54();
    virtual void f55();
    virtual void f56();
    virtual void f57();
    virtual void f58();
    virtual void f59();
    virtual void f60();
    virtual void f61();
    virtual void f62();
    virtual void f63();
    virtual bool IsEssentialActor();
};

struct FUN_00822eb0_shell
{
    float MagicTarget_GetUsageMonitorEffectMagnitude(MagicItem*);
};

__declspec(thread) unsigned char tlsDebugData[0x269];

extern int __tls_index;
extern void __cdecl _DebugLog(const char*, ...);

// @fnv 0x005a24f0
// src: XBOX_RETAIL_PDB 0x005a24f0 (was EXE)
// pdb: Script::GetSpellUsageNumberConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmagicItem, pactor
bool __cdecl Script_GetSpellUsageNumberConditionFunction(TESObjectREFR* reference, void* pMagicItem, void* pUnused, double& result)
{
    Actor* pactor;

    result = 0.0;

    pactor = 0;
    if (reference && reinterpret_cast<VirtualActor*>(reference)->IsEssentialActor())
        pactor = (Actor*)reference;

    {
        MagicItem* pmagicItem;

        pmagicItem = (MagicItem*)pMagicItem;
        if (pactor && pmagicItem)
            result = reinterpret_cast<FUN_00822eb0_shell*>(reinterpret_cast<unsigned char*>(pactor) + 0x94)
                         ->MagicTarget_GetUsageMonitorEffectMagnitude(pmagicItem);
    }

    if (tlsDebugData[0x268])
        _DebugLog("GetSpellUsageNum >> %0.2f", result);

    return true;
}

struct TESObjectREFR_GetAction : TESObjectREFR
{
    bool GetAction(int type);
};

bool TESObjectREFR_GetAction::GetAction(int type)
{
    return false;
}

// Returns false if apRefObject is null; otherwise sets afReturnValue to 1.0 when GetAction(8) succeeds, else 0.0, and returns true.
// @fnv 0x005a27e0
// src: XBOX_PDB 0x005a27e0
// pdb: Script::GetDefaultOpenConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetDefaultOpenConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (apRefObject == 0)
        return false;

    afReturnValue = 0.0;
    if (reinterpret_cast<TESObjectREFR_GetAction*>(apRefObject)->GetAction(8))
        afReturnValue = 1.0;

    return true;
}

// If reference is non-null and passes the virtual check at vtable offset 0x40, stores it in actor; sets result to 0.0 and returns true.
// @fnv 0x005a2c30
// src: XBOX_PDB 0x005a2c30
// pdb: Script::IsActorUsingATorchConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_IsActorUsingATorchConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESObjectREFR* actor = 0;
    if (apRefObject &&
        reinterpret_cast<bool(__thiscall*)(TESObjectREFR*)>(reinterpret_cast<void***>(apRefObject)[0][0x40])(apRefObject))
    {
        actor = apRefObject;
    }
    afReturnValue = 0.0;
    return true;
}



char const* __cdecl TESFullName_GetFullName(TESForm* form);
void __cdecl _DebugLog(char const* format, ...);

struct FUN_005a2ed0_TLSData
{
    unsigned char padding[0x268];
    unsigned char value;
};

extern __declspec(thread) FUN_005a2ed0_TLSData FUN_005a2ed0_TLSData;

// @fnv 0x005a2ed0
// src: XBOX_RETAIL_PDB 0x005a2ed0 (was EXE)
// pdb: Script::GetCellOwnershipConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pcell, powner
bool __cdecl Script_GetCellOwnershipConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESObjectCELL* m_pSourceCell = static_cast<TESObjectCELL*>(apParam1);
    TESForm* pOwner = static_cast<TESForm*>(apParam2);

    if (m_pSourceCell->GetOwner() == pOwner)
        afReturnValue = 1.0;

    if (FUN_005a2ed0_TLSData.value)
    {
        if (afReturnValue != 0.0)
            _DebugLog("%s is the owner", TESFullName_GetFullName(pOwner));
        else
            _DebugLog("%s is not the owner", TESFullName_GetFullName(pOwner));
    }

    return true;
}

struct FUN_005a3670_ProbeBase
{
    virtual bool V00() = 0;
    virtual bool V01() = 0;
    virtual bool V02() = 0;
    virtual bool V03() = 0;
    virtual bool V04() = 0;
    virtual bool V05() = 0;
    virtual bool V06() = 0;
    virtual bool V07() = 0;
    virtual bool V08() = 0;
    virtual bool V09() = 0;
    virtual bool V10() = 0;
    virtual bool V11() = 0;
    virtual bool V12() = 0;
    virtual bool V13() = 0;
    virtual bool V14() = 0;
    virtual bool V15() = 0;
    virtual bool V16() = 0;
    virtual bool V17() = 0;
    virtual bool V18() = 0;
    virtual bool V19() = 0;
    virtual bool V20() = 0;
    virtual bool V21() = 0;
    virtual bool V22() = 0;
    virtual bool V23() = 0;
    virtual bool V24() = 0;
    virtual bool V25() = 0;
    virtual bool V26() = 0;
    virtual bool V27() = 0;
    virtual bool V28() = 0;
    virtual bool V29() = 0;
    virtual bool V30() = 0;
    virtual bool V31() = 0;
    virtual bool V32() = 0;
    virtual bool V33() = 0;
    virtual bool V34() = 0;
    virtual bool V35() = 0;
    virtual bool V36() = 0;
    virtual bool V37() = 0;
    virtual bool V38() = 0;
    virtual bool V39() = 0;
    virtual bool V40() = 0;
    virtual bool V41() = 0;
    virtual bool V42() = 0;
    virtual bool V43() = 0;
    virtual bool V44() = 0;
    virtual bool V45() = 0;
    virtual bool V46() = 0;
    virtual bool V47() = 0;
    virtual bool V48() = 0;
    virtual bool V49() = 0;
    virtual bool V50() = 0;
    virtual bool V51() = 0;
    virtual bool V52() = 0;
    virtual bool V53() = 0;
    virtual bool V54() = 0;
    virtual bool V55() = 0;
    virtual bool V56() = 0;
    virtual bool V57() = 0;
    virtual bool V58() = 0;
    virtual bool V59() = 0;
    virtual bool V60() = 0;
    virtual bool V61() = 0;
    virtual bool V62() = 0;
    virtual bool V63() = 0;
};

struct FUN_005a3670_Probe : public FUN_005a3670_ProbeBase
{
    virtual bool V64()
    {
        return true;
    }
};

// Zeroes afReturnValue, then sets pactor to apRefObject if it is non-null and its V64() check passes; always returns true.
// @fnv 0x005a3670
// src: XBOX_RETAIL_PDB 0x005a3670 (was EXE)
// pdb: Script::IsActorRidingHorseConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_IsActorRidingHorseConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* pactor = 0;

    if (apRefObject)
    {
        if (reinterpret_cast<FUN_005a3670_Probe*>(apRefObject)->V64())
        {
            pactor = reinterpret_cast<Actor*>(apRefObject);
        }
    }

    return true;
}

namespace fnv_005a3a30 {
class Calendar
{
  public:
    unsigned int GetGameHoursPassed(void);
};

class Time : public Calendar
{
};

extern Time DAT_011de7b8;
extern double _DAT_01012060;


class FUN_005a3a30_ObjectBase
{
  public:
    virtual void v000() = 0;
    virtual void v001() = 0;
    virtual void v002() = 0;
    virtual void v003() = 0;
    virtual void v004() = 0;
    virtual void v005() = 0;
    virtual void v006() = 0;
    virtual void v007() = 0;
    virtual void v008() = 0;
    virtual void v009() = 0;
    virtual void v010() = 0;
    virtual void v011() = 0;
    virtual void v012() = 0;
    virtual void v013() = 0;
    virtual void v014() = 0;
    virtual void v015() = 0;
    virtual void v016() = 0;
    virtual void v017() = 0;
    virtual void v018() = 0;
    virtual void v019() = 0;
    virtual void v020() = 0;
    virtual void v021() = 0;
    virtual void v022() = 0;
    virtual void v023() = 0;
    virtual void v024() = 0;
    virtual void v025() = 0;
    virtual void v026() = 0;
    virtual void v027() = 0;
    virtual void v028() = 0;
    virtual void v029() = 0;
    virtual void v030() = 0;
    virtual void v031() = 0;
    virtual void v032() = 0;
    virtual void v033() = 0;
    virtual void v034() = 0;
    virtual void v035() = 0;
    virtual void v036() = 0;
    virtual void v037() = 0;
    virtual void v038() = 0;
    virtual void v039() = 0;
    virtual void v040() = 0;
    virtual void v041() = 0;
    virtual void v042() = 0;
    virtual void v043() = 0;
    virtual void v044() = 0;
    virtual void v045() = 0;
    virtual void v046() = 0;
    virtual void v047() = 0;
    virtual void v048() = 0;
    virtual void v049() = 0;
    virtual void v050() = 0;
    virtual void v051() = 0;
    virtual void v052() = 0;
    virtual void v053() = 0;
    virtual void v054() = 0;
    virtual void v055() = 0;
    virtual void v056() = 0;
    virtual void v057() = 0;
    virtual void v058() = 0;
    virtual void v059() = 0;
    virtual void v060() = 0;
    virtual void v061() = 0;
    virtual void v062() = 0;
    virtual void v063() = 0;
};

class FUN_005a3a30_Object : public FUN_005a3a30_ObjectBase
{
  public:
    virtual bool v064() = 0;

    virtual void v065() = 0;
    virtual void v066() = 0;
    virtual void v067() = 0;
    virtual void v068() = 0;
    virtual void v069() = 0;
    virtual void v070() = 0;
    virtual void v071() = 0;
    virtual void v072() = 0;
    virtual void v073() = 0;
    virtual void v074() = 0;
    virtual void v075() = 0;
    virtual void v076() = 0;
    virtual void v077() = 0;
    virtual void v078() = 0;
    virtual void v079() = 0;
    virtual void v080() = 0;
    virtual void v081() = 0;
    virtual void v082() = 0;
    virtual void v083() = 0;
    virtual void v084() = 0;
    virtual void v085() = 0;
    virtual void v086() = 0;
    virtual void v087() = 0;
    virtual void v088() = 0;
    virtual void v089() = 0;
    virtual void v090() = 0;
    virtual void v091() = 0;
    virtual void v092() = 0;
    virtual void v093() = 0;
    virtual void v094() = 0;
    virtual void v095() = 0;
    virtual void v096() = 0;
    virtual void v097() = 0;
    virtual void v098() = 0;
    virtual void v099() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;

    virtual bool v139(int) = 0;
};















// @fnv 0x005a3a30
// src: XBOX_PDB 0x005a3a30
// pdb: Script::GetTimeDeadConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, fdeadtime, fcurrtime
bool Script_GetTimeDeadConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    Actor* pactor;
    float fdeadtime;
    float fcurrtime;

    *afReturnValue = 0.0;

    if (apRefObject && ((FUN_005a3a30_Object*)apRefObject)->v139(0) && ((FUN_005a3a30_Object*)apRefObject)->v064())
    {
        pactor = (Actor*)apRefObject;

        if (((TES*)pactor)->GetLogDate() &&
            (fdeadtime = reinterpret_cast<const BaseProcess*>(((TES*)pactor)->GetLogDate())->GetCurrentDetectionAmount()) > 0.0)
        {
            fcurrtime = DAT_011de7b8.GetGameHoursPassed();
            *afReturnValue = fcurrtime - fdeadtime;
        }
    }

    return true;
}
}  // namespace fnv_005a3a30

namespace fnv_005a3e10 {
struct FUN_005a3e10_TLSData
{
    unsigned char padding[0x268];
    bool debugLogEnabled;
};

extern __declspec(thread) FUN_005a3e10_TLSData g_tlsData;
extern int __tls_index;

void __cdecl _DebugLog(const char* format, double value);
int __fastcall TESObjectREFR_GetLastHitLimb(int thisPointer);


// @fnv 0x005a3e10
// src: XBOX_PDB 0x005a3e10
// pdb: Script::GetKillingBlowLimbConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetKillingBlowLimbConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;

    if (apRefObject->IsActor())
    {
        Actor* pactor = reinterpret_cast<Actor*>(apRefObject);
        afReturnValue = static_cast<double>(TESObjectREFR_GetLastHitLimb(reinterpret_cast<int>(pactor)));
    }

    if (g_tlsData.debugLogEnabled)
        _DebugLog("Last hit limb is >> %0.0f", afReturnValue);

    return true;
}
}  // namespace fnv_005a3e10

void __cdecl _DebugLog(const char* format, ...);

__declspec(thread) unsigned char FUN_005a3f00_tlsData[0x269];

struct FUN_005a3f00_Proxy
{
    virtual bool M000() = 0;
    virtual bool M001() = 0;
    virtual bool M002() = 0;
    virtual bool M003() = 0;
    virtual bool M004() = 0;
    virtual bool M005() = 0;
    virtual bool M006() = 0;
    virtual bool M007() = 0;
    virtual bool M008() = 0;
    virtual bool M009() = 0;
    virtual bool M010() = 0;
    virtual bool M011() = 0;
    virtual bool M012() = 0;
    virtual bool M013() = 0;
    virtual bool M014() = 0;
    virtual bool M015() = 0;
    virtual bool M016() = 0;
    virtual bool M017() = 0;
    virtual bool M018() = 0;
    virtual bool M019() = 0;
    virtual bool M020() = 0;
    virtual bool M021() = 0;
    virtual bool M022() = 0;
    virtual bool M023() = 0;
    virtual bool M024() = 0;
    virtual bool M025() = 0;
    virtual bool M026() = 0;
    virtual bool M027() = 0;
    virtual bool M028() = 0;
    virtual bool M029() = 0;
    virtual bool M030() = 0;
    virtual bool M031() = 0;
    virtual bool M032() = 0;
    virtual bool M033() = 0;
    virtual bool M034() = 0;
    virtual bool M035() = 0;
    virtual bool M036() = 0;
    virtual bool M037() = 0;
    virtual bool M038() = 0;
    virtual bool M039() = 0;
    virtual bool M040() = 0;
    virtual bool M041() = 0;
    virtual bool M042() = 0;
    virtual bool M043() = 0;
    virtual bool M044() = 0;
    virtual bool M045() = 0;
    virtual bool M046() = 0;
    virtual bool M047() = 0;
    virtual bool M048() = 0;
    virtual bool M049() = 0;
    virtual bool M050() = 0;
    virtual bool M051() = 0;
    virtual bool M052() = 0;
    virtual bool M053() = 0;
    virtual bool M054() = 0;
    virtual bool M055() = 0;
    virtual bool M056() = 0;
    virtual bool M057() = 0;
    virtual bool M058() = 0;
    virtual bool M059() = 0;
    virtual bool M060() = 0;
    virtual bool M061() = 0;
    virtual bool M062() = 0;
    virtual bool M063() = 0;
    virtual bool M064() = 0;
    virtual bool M065() = 0;
    virtual bool M066() = 0;
    virtual bool M067() = 0;
    virtual bool M068() = 0;
    virtual bool M069() = 0;
    virtual bool M070() = 0;
    virtual bool M071() = 0;
    virtual bool M072() = 0;
    virtual bool M073() = 0;
    virtual bool M074() = 0;
    virtual bool M075() = 0;
    virtual bool M076() = 0;
    virtual bool M077() = 0;
    virtual bool M078() = 0;
    virtual bool M079() = 0;
    virtual bool M080() = 0;
    virtual bool M081() = 0;
    virtual bool M082() = 0;
    virtual bool M083() = 0;
    virtual bool M084() = 0;
    virtual bool M085() = 0;
    virtual bool M086() = 0;
    virtual bool M087() = 0;
    virtual bool M088() = 0;
    virtual bool M089() = 0;
    virtual bool M090() = 0;
    virtual bool M091() = 0;
    virtual bool M092() = 0;
    virtual bool M093() = 0;
    virtual bool M094() = 0;
    virtual bool M095() = 0;
    virtual bool M096() = 0;
    virtual bool M097() = 0;
    virtual bool M098() = 0;
    virtual bool M099() = 0;
    virtual bool M100() = 0;
    virtual bool M101() = 0;
    virtual bool M102() = 0;
    virtual bool M103() = 0;
    virtual bool M104() = 0;
    virtual bool M105() = 0;
    virtual bool M106() = 0;
    virtual bool M107() = 0;
    virtual bool M108() = 0;
    virtual bool M109() = 0;
    virtual bool M110() = 0;
    virtual bool M111() = 0;
    virtual bool M112() = 0;
    virtual bool M113() = 0;
    virtual bool M114() = 0;
    virtual bool M115() = 0;
    virtual bool M116() = 0;
    virtual bool M117() = 0;
    virtual bool M118() = 0;
    virtual bool M119() = 0;
    virtual bool M120() = 0;
    virtual bool M121() = 0;
    virtual bool M122() = 0;
    virtual bool M123() = 0;
    virtual bool M124() = 0;
    virtual bool M125() = 0;
    virtual bool M126() = 0;
    virtual bool M127() = 0;
    virtual bool M128() = 0;
    virtual bool M129() = 0;
    virtual bool M130() = 0;
    virtual bool M131() = 0;
    virtual bool M132() = 0;
    virtual bool M133() = 0;
    virtual bool M134() = 0;
    virtual bool M135() = 0;
    virtual bool M136() = 0;
    virtual bool M137() = 0;
    virtual bool M138() = 0;
    virtual bool M139(int) = 0;
};

// @fnv 0x005a3f00
// src: XBOX_RETAIL_PDB 0x005a3f00 (was EXE)
// pdb: Script::GetKillerConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pact
bool __cdecl Script_GetKillerConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    Actor* pactor;
    Actor* pact;

    *afReturnValue = 0.0;

    if (apRefObject)
    {
        if (reinterpret_cast<FUN_005a3f00_Proxy*>(apRefObject)->M064())
        {
            pactor = reinterpret_cast<Actor*>(apRefObject);

            if (reinterpret_cast<FUN_005a3f00_Proxy*>(pactor)->M139(0))
            {
                pact = reinterpret_cast<Actor*>(apParam1);

                if (reinterpret_cast<void*>(pact) ==
                    *reinterpret_cast<void**>(reinterpret_cast<unsigned char*>(pactor) + 0xc0))
                {
                    *afReturnValue = 1.0;
                }
            }

            if (FUN_005a3f00_tlsData[0x268])
            {
                _DebugLog("IsKiller >> %0.2f", *afReturnValue);
            }
        }
    }

    return true;
}

struct _FactionSub
{
    int FUN_0048c1b0(TESForm* form);
};

struct ScriptFactionSubAccess
{
    unsigned char padding[0x24];
    _FactionSub factionSub;
};

// If both the script and faction are non-null, stores the faction's combat reaction value into result and returns true.
// @fnv 0x005a4090
// src: XBOX_RETAIL_PDB 0x005a4090 (was EXE)
// pdb: Script::GetFactionCombatReactionConditionFunction | TESConditionFunctions.obj | retail, object-file run extension, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pFaction, pFactionTarget
bool __cdecl Script_GetFactionCombatReactionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    ScriptFactionSubAccess* script = reinterpret_cast<ScriptFactionSubAccess*>(apParam1);
    TESForm* faction = reinterpret_cast<TESForm*>(apParam2);

    if (faction && script)
    {
        int combatReaction = script->factionSub.FUN_0048c1b0(faction);
        afReturnValue = combatReaction;
    }

    return true;
}

namespace fnv_005a4b60 {

struct VirtualActor
{
    virtual void f00()
    {}
    virtual void f01()
    {}
    virtual void f02()
    {}
    virtual void f03()
    {}
    virtual void f04()
    {}
    virtual void f05()
    {}
    virtual void f06()
    {}
    virtual void f07()
    {}
    virtual void f08()
    {}
    virtual void f09()
    {}
    virtual void f10()
    {}
    virtual void f11()
    {}
    virtual void f12()
    {}
    virtual void f13()
    {}
    virtual void f14()
    {}
    virtual void f15()
    {}
    virtual void f16()
    {}
    virtual void f17()
    {}
    virtual void f18()
    {}
    virtual void f19()
    {}
    virtual void f20()
    {}
    virtual void f21()
    {}
    virtual void f22()
    {}
    virtual void f23()
    {}
    virtual void f24()
    {}
    virtual void f25()
    {}
    virtual void f26()
    {}
    virtual void f27()
    {}
    virtual void f28()
    {}
    virtual void f29()
    {}
    virtual void f30()
    {}
    virtual void f31()
    {}
    virtual void f32()
    {}
    virtual void f33()
    {}
    virtual void f34()
    {}
    virtual void f35()
    {}
    virtual void f36()
    {}
    virtual void f37()
    {}
    virtual void f38()
    {}
    virtual void f39()
    {}
    virtual void f40()
    {}
    virtual void f41()
    {}
    virtual void f42()
    {}
    virtual void f43()
    {}
    virtual void f44()
    {}
    virtual void f45()
    {}
    virtual void f46()
    {}
    virtual void f47()
    {}
    virtual void f48()
    {}
    virtual void f49()
    {}
    virtual void f50()
    {}
    virtual void f51()
    {}
    virtual void f52()
    {}
    virtual void f53()
    {}
    virtual void f54()
    {}
    virtual void f55()
    {}
    virtual void f56()
    {}
    virtual void f57()
    {}
    virtual void f58()
    {}
    virtual void f59()
    {}
    virtual void f60()
    {}
    virtual void f61()
    {}
    virtual void f62()
    {}
    virtual void f63()
    {}
    virtual bool IsEssentialActor()
    {
        return true;
    }
};

struct ThreadLocalData
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

__declspec(thread) ThreadLocalData g_threadLocalData;

extern int Actor_GetFactionMajorCrime();

void __cdecl _DebugLog(const char* format, ...);

// Sets afReturnValue to the major crime count of apRefObject (via the player's own state or FUN_008b7f00) and logs it when debug logging is enabled; returns true.
// @fnv 0x005a4b60
// src: XBOX_PDB 0x005a4b60
// pdb: Script::GetMajorCrimeCountConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetMajorCrimeCountConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor;

    afReturnValue = 0.0;

    if (apRefObject && ((VirtualActor*)apRefObject)->IsEssentialActor())
    {
        pactor = (Actor*)apRefObject;

        if (pactor == (Actor*)g_thePlayer)
        {
            {
                int majorCrimeCount = (int)((const ConditionActorCrime*)pactor)->GetMaskedCrimeCount();
                afReturnValue = majorCrimeCount;
            }
        }
        else
        {
            {
                int majorCrimeCount = ((int(__thiscall*)(Actor*))Actor_GetFactionMajorCrime)(pactor);
                afReturnValue = majorCrimeCount;
            }
        }

        if (g_threadLocalData.enabled)
        {
            _DebugLog("The number of major crimes is %.2f", afReturnValue);
        }
    }

    return true;
}
}  // namespace fnv_005a4b60

namespace fnv_005a4c20 {
struct FUN_0089f4e0_shell
{
    TESObjectREFR* PlayerCharacter_GetGrabObject(void);
};

extern FUN_0089f4e0_shell* _g_thePlayer;

// Sets result to 1.0 when arg1 equals the player reference, otherwise leaves it at 0.0, and returns true.
// @fnv 0x005a4c20
// pdb: Script::IsPlayerGrabbedRefConditionFunction | TESConditionFunctions.obj | debug, call graph, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pref
bool IsPlayerReference(TESObjectREFR* reference, void* apReference, void* apUnused, double& result)
{
    TESObjectREFR* ref;
    result = 0.0;
    ref = (TESObjectREFR*)apReference;
    if (ref != 0)
    {
        if (_g_thePlayer->PlayerCharacter_GetGrabObject() == ref)
            result = 1.0;
    }
    return true;
}
}  // namespace fnv_005a4c20

namespace fnv_005a53e0 {
extern void __cdecl _DebugLog(const char* format, ...);
extern unsigned int __tls_index;

struct FUN_005a53e0_virtual_helper
{
    virtual void v00()
    {}
    virtual void v01()
    {}
    virtual void v02()
    {}
    virtual void v03()
    {}
    virtual void v04()
    {}
    virtual void v05()
    {}
    virtual void v06()
    {}
    virtual void v07()
    {}
    virtual void v08()
    {}
    virtual void v09()
    {}
    virtual void v10()
    {}
    virtual void v11()
    {}
    virtual void v12()
    {}
    virtual void v13()
    {}
    virtual void v14()
    {}
    virtual void v15()
    {}
    virtual void v16()
    {}
    virtual void v17()
    {}
    virtual void v18()
    {}
    virtual void v19()
    {}
    virtual void v20()
    {}
    virtual void v21()
    {}
    virtual void v22()
    {}
    virtual void v23()
    {}
    virtual void v24()
    {}
    virtual void v25()
    {}
    virtual void v26()
    {}
    virtual void v27()
    {}
    virtual void v28()
    {}
    virtual void v29()
    {}
    virtual void v30()
    {}
    virtual void v31()
    {}
    virtual void v32()
    {}
    virtual void v33()
    {}
    virtual void v34()
    {}
    virtual void v35()
    {}
    virtual void v36()
    {}
    virtual void v37()
    {}
    virtual void v38()
    {}
    virtual void v39()
    {}
    virtual void v40()
    {}
    virtual void v41()
    {}
    virtual void v42()
    {}
    virtual void v43()
    {}
    virtual void v44()
    {}
    virtual void v45()
    {}
    virtual void v46()
    {}
    virtual void v47()
    {}
    virtual void v48()
    {}
    virtual void v49()
    {}
    virtual void v50()
    {}
    virtual void v51()
    {}
    virtual void v52()
    {}
    virtual void v53()
    {}
    virtual void v54()
    {}
    virtual void v55()
    {}
    virtual void v56()
    {}
    virtual void v57()
    {}
    virtual void v58()
    {}
    virtual void v59()
    {}
    virtual void v60()
    {}
    virtual void v61()
    {}
    virtual void v62()
    {}
    virtual void v63()
    {}
    virtual bool GetBlockPostAnim()
    {
        return false;
    }
};

struct ConditionActorCombatTarget : Actor
{
    bool Actor_IsInCombatWithActor(Actor* actor);
};

struct FUN_005a53e0_tls_data
{
    unsigned char padding[0x268];
    unsigned char debugEnabled;
};

static __declspec(thread) FUN_005a53e0_tls_data FUN_005a53e0_tls;

// Sets afReturnValue to 1.0 if apRefObject blocks post-anim and its check against apParam1 succeeds, logs the result, and returns true.
// @fnv 0x005a53e0
// src: XBOX_PDB 0x005a53e0
// pdb: Script::IsCombatTargetConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool Script_IsCombatTargetConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    if (apRefObject && reinterpret_cast<FUN_005a53e0_virtual_helper*>(apRefObject)->GetBlockPostAnim())
    {
        Actor* pact = reinterpret_cast<Actor*>(apRefObject);
        if (reinterpret_cast<ConditionActorCombatTarget*>(pact)->Actor_IsInCombatWithActor(reinterpret_cast<Actor*>(apParam1)))
        {
            afReturnValue = 1.0;
        }
    }

    if (FUN_005a53e0_tls.debugEnabled)
    {
        _DebugLog("IsCombatTarget >> %.2f", afReturnValue);
    }

    return true;
}
}  // namespace fnv_005a53e0

extern void __cdecl _DebugLog(const char* format, double value);
extern int __tls_index;

__declspec(thread) unsigned char FUN_005a5460_tlsData[0x269];

struct ConditionActorVATSArea : Actor
{
    float Actor_GetVATSAreaFree(TESObjectREFR* apTarget, float afAngle);
};

// Computes a value from apRefObject against apParam1, stores it in afReturnValue, logs it when the TLS flag is set, and returns true.
// @fnv 0x005a5460
// src: XBOX_PDB 0x005a5460
// pdb: Script::GetVATSRightAreaFreeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSRightAreaFreeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESObjectREFR* ptargetRef;

    afReturnValue = 0.0;
    ptargetRef = (TESObjectREFR*)apParam1;

    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue = ((ConditionActorVATSArea*)apRefObject)->Actor_GetVATSAreaFree(ptargetRef, 1.5707963705062866f);
    }

    if (FUN_005a5460_tlsData[0x268])
        _DebugLog("VATSRightAreaFree >> %.2f", afReturnValue);

    return true;
}

extern int __tls_index;
extern __declspec(thread) unsigned char FUN_005a54f0_debug;

struct FUN_005a54f0_Object
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool FUN_005a54f0_check();
};

struct FUN_008bd830_Caller
{
    float Actor_GetVATSAreaFree(TESObjectREFR* apTarget, float afAngle);
};

void __cdecl _DebugLog(const char* format, double value);

// Computes the left-area-free value for the reference via FUN_008bd830 with 4.71238899f, stores it in afReturnValue, optionally logs it, and returns true.
// @fnv 0x005a54f0
// src: XBOX_PDB 0x005a54f0
// pdb: Script::GetVATSLeftAreaFreeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSLeftAreaFreeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESObjectREFR* ptargetRef;

    afReturnValue = 0.0;
    ptargetRef = (TESObjectREFR*)apParam1;

    if (apRefObject && ((FUN_005a54f0_Object*)apRefObject)->FUN_005a54f0_check())
    {
        afReturnValue = ((FUN_008bd830_Caller*)apRefObject)->Actor_GetVATSAreaFree(ptargetRef, 4.71238899f);
    }

    if (FUN_005a54f0_debug)
    {
        _DebugLog("VATSLeftAreaFree >> %.2f", afReturnValue);
    }

    return true;
}

namespace fnv_005a5610 {
extern int __tls_index;
extern __declspec(thread) unsigned char FUN_005a5610_tls[0x269];

void __cdecl _DebugLog(const char*, double, ...);

struct VirtualActor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();

    virtual bool IsEssentialActor();

    double Actor_GetVATSAreaFree(TESObjectREFR*, float);
};

// Computes the front-area-free value for apRefObject against ptargetRef, stores it in afReturnValue, optionally logs it, and returns true.
// @fnv 0x005a5610
// src: XBOX_PDB 0x005a5610
// pdb: Script::GetVATSFrontAreaFreeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSFrontAreaFreeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESObjectREFR* ptargetRef;

    afReturnValue = 0.0;
    ptargetRef = static_cast<TESObjectREFR*>(apParam1);

    if (apRefObject && reinterpret_cast<VirtualActor*>(apRefObject)->IsEssentialActor())
        afReturnValue = reinterpret_cast<VirtualActor*>(apRefObject)->Actor_GetVATSAreaFree(ptargetRef, 0.0f);

    if (FUN_005a5610_tls[0x268])
        _DebugLog("VATSFrontAreaFree >> %.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a5610

extern int __tls_index;

void __cdecl _DebugLog(const char* format, ...);

struct FUN_005a5720_TLS
{
    unsigned char padding[0x268];
    unsigned char enabled;
};

static __declspec(thread) FUN_005a5720_TLS FUN_005a5720_tls;



// Computes a value for apRefObject against apParam1 at 4.712389 radians, stores it in afReturnValue, logs it when TLS enabled, and returns true.
// @fnv 0x005a5720
// src: XBOX_PDB 0x005a5720
// pdb: Script::GetVATSLeftTargetVisibleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSLeftTargetVisibleConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    TESObjectREFR* ptargetRef = static_cast<TESObjectREFR*>(apParam1);

    if (apRefObject && apRefObject->IsActor())
    {
        afReturnValue =
            reinterpret_cast<ConditionActorVATSVisibility*>(apRefObject)->Actor_GetVATSTargetVisible(ptargetRef, 4.71238899230957f);
    }

    if (FUN_005a5720_tls.enabled)
        _DebugLog("VATSLeftTargetVisible >> %.2f", afReturnValue);

    return true;
}

namespace fnv_005a58c0 {
struct GlobalObject_0045cfe0
{
    int* Int();
};



struct ActorLevelAccess
{
    unsigned short GetLevel();
};

struct PlayerStatAccess
{
    virtual ~PlayerStatAccess();
    virtual int GetFirstStat();
    virtual int GetStat(int stat);
};

void __cdecl _DebugLog(const char* format, ...);

extern Actor* _g_thePlayer;
extern GlobalObject_0045cfe0 g_011d0c60;
extern int __tls_index;
extern __declspec(thread) unsigned char g_005a58c0_tlsFlag;

unsigned short ActorLevelAccess::GetLevel()
{
    return 0;
}

// Returns true and sets afReturnValue to the XP still needed for the next level, or 0 when the player is already at max level.
// @fnv 0x005a58c0
// src: XBOX_PDB 0x005a58c0
// pdb: Script::GetXPForNextLevelConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iplayerLevel, inextThreshold, icurrentXP
bool __cdecl Script_GetXPForNextLevelConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iplayerLevel;
    int inextThreshold;
    int icurrentXP;

    afReturnValue = 0.0;

    iplayerLevel = reinterpret_cast<ActorLevelAccess*>(_g_thePlayer)->GetLevel();

    if (iplayerLevel >= *g_011d0c60.Int())
    {
        if (g_005a58c0_tlsFlag)
            _DebugLog("Player already at maximum level.");

        return true;
    }

    icurrentXP =
        reinterpret_cast<PlayerStatAccess*>(reinterpret_cast<unsigned char*>(_g_thePlayer) + 0xa4)->GetStat(0x18);
    inextThreshold = ActorValueUtility_tesconditionfunctions::GamePlayFormulas_GetRequiredExperiencePoints(iplayerLevel + 1);
    afReturnValue = inextThreshold - icurrentXP;

    if (g_005a58c0_tlsFlag)
        _DebugLog("GetXPForNextLevel >> %.2f", afReturnValue);

    return true;
}
}  // namespace fnv_005a58c0

namespace fnv_005a59a0 {
struct FUN_0055d520_shell
{
    char* TESObjectREFR_GetFullName();
};

struct FUN_005a59a0_tls
{
    unsigned char padding[0x268];
    unsigned char value;
};

extern __declspec(thread) FUN_005a59a0_tls FUN_005a59a0_tls_data;

void __cdecl _DebugLog(const char* format, const char* value);

struct FUN_005a59a0_actor_view
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual void v64() = 0;
    virtual void v65() = 0;
    virtual void v66() = 0;
    virtual void v67() = 0;
    virtual void v68() = 0;
    virtual void v69() = 0;
    virtual void v70() = 0;
    virtual void v71() = 0;
    virtual void v72() = 0;
    virtual void v73() = 0;
    virtual void v74() = 0;
    virtual void v75() = 0;
    virtual void v76() = 0;
    virtual void v77() = 0;
    virtual void v78() = 0;
    virtual void v79() = 0;
    virtual void v80() = 0;
    virtual void v81() = 0;
    virtual void v82() = 0;
    virtual void v83() = 0;
    virtual void v84() = 0;
    virtual void v85() = 0;
    virtual void v86() = 0;
    virtual void v87() = 0;
    virtual void v88() = 0;
    virtual void v89() = 0;
    virtual void v90() = 0;
    virtual void v91() = 0;
    virtual void v92() = 0;
    virtual void v93() = 0;
    virtual void v94() = 0;
    virtual void v95() = 0;
    virtual void v96() = 0;
    virtual void v97() = 0;
    virtual void v98() = 0;
    virtual void v99() = 0;
    virtual void v100() = 0;
    virtual void v101() = 0;
    virtual void v102() = 0;
    virtual void v103() = 0;
    virtual void v104() = 0;
    virtual void v105() = 0;
    virtual void v106() = 0;
    virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void v109() = 0;
    virtual void v110() = 0;
    virtual void v111() = 0;
    virtual void v112() = 0;
    virtual void v113() = 0;
    virtual void v114() = 0;
    virtual void v115() = 0;
    virtual void v116() = 0;
    virtual void v117() = 0;
    virtual void v118() = 0;
    virtual void v119() = 0;
    virtual void v120() = 0;
    virtual void v121() = 0;
    virtual void v122() = 0;
    virtual void v123() = 0;
    virtual void v124() = 0;
    virtual void v125() = 0;
    virtual void v126() = 0;
    virtual void v127() = 0;
    virtual void v128() = 0;
    virtual void v129() = 0;
    virtual void v130() = 0;
    virtual void v131() = 0;
    virtual void v132() = 0;
    virtual void v133() = 0;
    virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void v136() = 0;
    virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void v139() = 0;
    virtual void v140() = 0;
    virtual void v141() = 0;
    virtual void v142() = 0;
    virtual void v143() = 0;
    virtual void v144() = 0;
    virtual void v145() = 0;
    virtual void v146() = 0;
    virtual void v147() = 0;
    virtual void v148() = 0;
    virtual void v149() = 0;
    virtual void v150() = 0;
    virtual void v151() = 0;
    virtual void v152() = 0;
    virtual void v153() = 0;
    virtual void v154() = 0;
    virtual void v155() = 0;
    virtual void v156() = 0;
    virtual void v157() = 0;
    virtual void v158() = 0;
    virtual void v159() = 0;
    virtual void v160() = 0;
    virtual void v161() = 0;
    virtual void v162() = 0;
    virtual void v163() = 0;
    virtual void v164() = 0;
    virtual void v165() = 0;
    virtual void v166() = 0;
    virtual void v167() = 0;
    virtual void v168() = 0;
    virtual void v169() = 0;
    virtual void v170() = 0;
    virtual void v171() = 0;
    virtual void v172() = 0;
    virtual void v173() = 0;
    virtual void v174() = 0;
    virtual void v175() = 0;
    virtual void v176() = 0;
    virtual void v177() = 0;
    virtual void v178() = 0;
    virtual void v179() = 0;
    virtual void v180() = 0;
    virtual void v181() = 0;
    virtual void v182() = 0;
    virtual void v183() = 0;
    virtual void v184() = 0;
    virtual void v185() = 0;
    virtual void v186() = 0;
    virtual void v187() = 0;
    virtual void v188() = 0;
    virtual void v189() = 0;
    virtual void v190() = 0;
    virtual void v191() = 0;
    virtual void v192() = 0;
    virtual void v193() = 0;
    virtual void v194() = 0;
    virtual void v195() = 0;
    virtual void v196() = 0;
    virtual void v197() = 0;
    virtual void v198() = 0;
    virtual void v199() = 0;
    virtual bool GetIgnoreCrime() = 0;
};

// Sets afReturnValue to 1.0 if apRefObject is an Actor whose GetIgnoreCrime is true, logs the result, and returns true.
// @fnv 0x005a59a0
// src: XBOX_PDB 0x005a59a0
// pdb: Script::GetIgnoreCrimeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetIgnoreCrimeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor;

    afReturnValue = 0.0;

    if (apRefObject != 0 && apRefObject->IsActor())
    {
        pactor = reinterpret_cast<Actor*>(apRefObject);
        if (reinterpret_cast<FUN_005a59a0_actor_view*>(pactor)->GetIgnoreCrime())
            afReturnValue = 1.0;
    }

    if (FUN_005a59a0_tls_data.value)
    {
        if (afReturnValue > 0.0)
            _DebugLog("%s is ignoring crime", reinterpret_cast<FUN_0055d520_shell*>(apRefObject)->TESObjectREFR_GetFullName());
        else
            _DebugLog("%s is not ignoring crime", reinterpret_cast<FUN_0055d520_shell*>(apRefObject)->TESObjectREFR_GetFullName());
    }

    return true;
}
}  // namespace fnv_005a59a0

struct FNVPosition3
{
    float x;
    float y;
    float z;
};
struct FNVPositionReference
{
    void** virtualFunctions;
};
typedef void(__thiscall* FNVReadPosition)(FNVPositionReference*, FNVPosition3*);
extern __declspec(thread) unsigned char gTracePositionConditions;
extern void __cdecl LogPositionCondition(const char* message, ...);

// @fnv 0x0059c230
// src: XBOX_PDB 0x0059c230
// pdb: Script::GetStartingPosConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iAxis, pos
bool __cdecl Script_GetStartingPosConditionFunction(FNVPositionReference* reference, int apParam1, void* apParam2, double& afReturnValue)
{
    int iCoordinate = apParam1;
    if (reference != 0)
    {
        FNVPosition3 position;
        (reinterpret_cast<FNVReadPosition>(reference->virtualFunctions[92]))(reference, &position);
        switch (iCoordinate)
        {
        case 'X':
            afReturnValue = position.x;
            break;
        case 'Y':
            afReturnValue = position.y;
            break;
        case 'Z':
            afReturnValue = position.z;
            break;
        }
        if (gTracePositionConditions)
            LogPositionCondition("GetStartingPos: %c >> %0.2f", iCoordinate, afReturnValue);
    }
    return true;
}

void DebugLog(const char* fmt, ...);

struct AudioTlsState
{
    int unk000, unk001, unk002, unk003, unk004, unk005, unk006, unk007;
    int unk008, unk009, unk010, unk011, unk012, unk013, unk014, unk015;
    int unk016, unk017, unk018, unk019, unk020, unk021, unk022, unk023;
    int unk024, unk025, unk026, unk027, unk028, unk029, unk030, unk031;
    int unk032, unk033, unk034, unk035, unk036, unk037, unk038, unk039;
    int unk040, unk041, unk042, unk043, unk044, unk045, unk046, unk047;
    int unk048, unk049, unk050, unk051, unk052, unk053, unk054, unk055;
    int unk056, unk057, unk058, unk059, unk060, unk061, unk062, unk063;
    int unk064, unk065, unk066, unk067, unk068, unk069, unk070, unk071;
    int unk072, unk073, unk074, unk075, unk076, unk077, unk078, unk079;
    int unk080, unk081, unk082, unk083, unk084, unk085, unk086, unk087;
    int unk088, unk089, unk090, unk091, unk092, unk093, unk094, unk095;
    int unk096, unk097, unk098, unk099, unk100, unk101, unk102, unk103;
    int unk104, unk105, unk106, unk107, unk108, unk109, unk110, unk111;
    int unk112, unk113, unk114, unk115, unk116, unk117, unk118, unk119;
    int unk120, unk121, unk122, unk123, unk124, unk125, unk126, unk127;
    int unk128, unk129, unk130, unk131, unk132, unk133, unk134, unk135;
    int unk136, unk137, unk138, unk139, unk140, unk141, unk142, unk143;
    int unk144, unk145, unk146, unk147, unk148, unk149, unk150, unk151;
    int unk152, unk153;
    bool bDebugOutput;
};

extern __declspec(thread) AudioTlsState g_threadData;

// Sets result to 0.0, logs an unimplemented GetDisease message when thread debug output is enabled, and returns true.
// @fnv 0x0059d250
// src: XBOX_PDB 0x0059d250
// pdb: Script::GetDiseaseConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetDiseaseConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (g_threadData.bDebugOutput)
    {
        DebugLog("UNIMPLEMENTED: GetDisease >> %0.2f", afReturnValue);
    }
    return true;
}

extern __declspec(thread) bool g_bShowConditionDebug;
void __cdecl DebugLog(char const*, ...);


// @fnv 0x0059d2a0
// src: XBOX_PDB 0x0059d2a0
// pdb: Script::GetVampireConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetVampireConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor() && reinterpret_cast<ConditionBipedModelForm*>(apRefObject)->IsLoading())
    {
        afReturnValue = 1.0;
    }
    if (g_bShowConditionDebug)
    {
        DebugLog("GetVampire >> %0.2f", afReturnValue);
    }
    return true;
}



extern __declspec(thread) unsigned char tlsBytes[];
extern const char str_010351ec[];
void __cdecl Interface_PrintLine(const char*, double);
// Reads the sky state, writes 1.0 or 0.0 to output depending on FUN_0059ea80, logs it when tlsBytes[0x268] is set, and returns true.
// @fnv 0x0059ea10
// src: XBOX_RETAIL_PDB 0x0059ea10 (was EXE)
// pdb: Script::GetIsSnowingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pSky
bool __cdecl Script_GetIsSnowingConditionFunction(int apRefObject, int apParam1, int apParam2, double* afReturnValue)
{
    ConditionSky* sky = reinterpret_cast<ConditionSky*>(Sky::GetInstance());
    *afReturnValue = sky->IsSnowing() ? 1.0f : 0.0f;
    if (tlsBytes[0x268])
        Interface_PrintLine(str_010351ec, *afReturnValue);
    return true;
}



extern __declspec(thread) unsigned char traceState[];
extern const char DAT_01035260[];
void __cdecl Interface_PrintLine(const char* text, double result);
// Sets result to 1.0 when reference's mode equals 0x2b, logs the result if traceState[0x268] is set, and returns true.
// @fnv 0x0059ecc0
// src: XBOX_PDB 0x0059ecc0
// pdb: Script::GetIsCreatureConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetIsCreatureConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject != 0)
    {
        if (apRefObject->BGSSaveFormBuffer_GetForm()->FUN_00401170() == 0x2b)
        {
            afReturnValue = 1.0;
        }
    }
    if (traceState[0x268] != 0)
    {
        Interface_PrintLine(DAT_01035260, afReturnValue);
    }
    return true;
}

class DispositionActor : public MobileObject
{
  public:
    virtual void Unk_C1(void);
    virtual void Unk_C2(void);
    virtual void Unk_C3(void);
    virtual void Unk_C4(void);
    virtual void Unk_C5(void);
    virtual void Unk_C6(void);
    virtual void Unk_C7(void);
    virtual void Unk_C8(void);
    virtual void Unk_C9(void);
    virtual void Unk_CA(void);
    virtual void Unk_CB(void);
    virtual void Unk_CC(void);
    virtual void Unk_CD(void);
    virtual void Unk_CE(void);
    virtual void Unk_CF(void);
    virtual void Unk_D0(void);
    virtual int GetDisposition(DispositionActor* target, int unk);
    const char* GetFullName();
};

void DebugLog(const char* fmt, ...);

extern __declspec(thread) bool bDebugConditions;

DispositionActor* pLastDispositionActor;
DispositionActor* pLastDispositionTarget;
float fLastDisposition;

// Computes the disposition of reference toward arg1 when both are actors, caching the last actor/target pair, and logs it when bDebugConditions is set.
// @fnv 0x0059fdb0
// src: XBOX_PDB 0x0059fdb0
// pdb: Script::GetDispositionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptarget, pactor, pRefTarget
bool __cdecl Script_GetDispositionConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    DispositionActor* actor = 0;
    if (reference && reference->IsActor())
        actor = (DispositionActor*)reference;
    TESObjectREFR* targetRef7 = (TESObjectREFR*)apParam1;
    DispositionActor* target = 0;
    if (targetRef7 && targetRef7->IsActor())
        target = (DispositionActor*)targetRef7;
    if (actor && target)
    {
        if (actor == pLastDispositionActor && target == pLastDispositionTarget)
        {
            afReturnValue = fLastDisposition;
        }
        else
        {
            afReturnValue = actor->GetDisposition(target, 0);
            pLastDispositionTarget = target;
            pLastDispositionActor = actor;
            fLastDisposition = afReturnValue;
        }
        if (bDebugConditions)
            DebugLog("%.20s disposition to %.20s is %.1f", actor->GetFullName(), target->GetFullName(), afReturnValue);
    }
    return true;
}

namespace fnv_005a0ab0 {
extern __declspec(thread) bool tls_conditionEcho;

struct P01ObjA
{
    TESForm* GetNext();
};

struct FUN_008d85e0_Obj
{
    int GetUnk15C();
};

int __fastcall FNV_GetFormType(TESForm* form);
void __cdecl DebugLog(char const* fmt, ...);

// @fnv 0x005a0ab0
// src: XBOX_RETAIL_PDB 0x005a0ab0
// pdb: Script::IsWeaponSkillTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pweap
bool __cdecl Script_IsWeaponSkillTypeConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    TESForm* weapon = 0;
    afReturnValue = 0.0;
    if (FNV_GetFormType(reinterpret_cast<P01ObjA*>(reference)->GetNext()) == 40)
    {
        weapon = reinterpret_cast<P01ObjA*>(reference)->GetNext();
    }
    if (weapon == 0 && reinterpret_cast<int>(apParam1) == 45)
    {
        afReturnValue = 1.0;
    }
    else if (weapon == 0)
    {
        return false;
    }
    if (weapon != 0 && reinterpret_cast<int>(apParam1) == reinterpret_cast<FUN_008d85e0_Obj*>(weapon)->GetUnk15C())
    {
        afReturnValue = 1.0;
    }
    if (tls_conditionEcho)
    {
        DebugLog("Is Weapon Skill Type >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a0ab0



struct ActorOps
{
    TESClass* __thiscall FUN_00502430();
};
struct ClassOps
{
    bool __thiscall FUN_005f6e60();
};
extern __declspec(thread) bool tls_conditionEcho;
void __cdecl Interface_PrintLine(const char* format, ...);
// Sets result to 1.0 when the reference's base form is type 42 and its class passes a check, then optionally logs the value and returns true.
// @fnv 0x005a10b0
// src: XBOX_PDB 0x005a10b0
// pdb: Script::IsGuardConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pNPC
bool __cdecl Script_IsGuardConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject)
    {
        TESForm* actorBase = 0;
        if (((TESForm*)((TESObjectREFR*)apRefObject)->BGSSaveFormBuffer_GetForm())->FUN_00401170() == 42)
            actorBase = ((TESObjectREFR*)apRefObject)->BGSSaveFormBuffer_GetForm();
        if (actorBase)
        {
            if (((ActorOps*)actorBase)->FUN_00502430() &&
                ((ClassOps*)((ActorOps*)actorBase)->FUN_00502430())->FUN_005f6e60())
                afReturnValue = 1.0;
        }
    }
    if (tls_conditionEcho)
        Interface_PrintLine("Is Guard >> %0.2f", afReturnValue);
    return true;
}

extern __declspec(thread) bool bPrintConditionDebug;
void __cdecl DebugLog(char const* fmt, ...);
bool __cdecl TESObjectREFR_HasAddonNodes(int apNode);

class FlameObjectLocal
{
  public:
    virtual void vf00()
    {}
    virtual void vf04()
    {}
    virtual void vf08()
    {}
    virtual int GetFlameState()
    {
        return 0;
    }
};

class SourceBaseLocal
{
  public:
    virtual void vf00()
    {}
    virtual void vf04()
    {}
    virtual void vf08()
    {}
    virtual void vf0C()
    {}
    virtual void vf10()
    {}
    virtual void vf14()
    {}
    virtual void vf18()
    {}
    virtual void vf1C()
    {}
    virtual void vf20()
    {}
    virtual void vf24()
    {}
    virtual void vf28()
    {}
    virtual void vf2C()
    {}
    virtual void vf30()
    {}
    virtual void vf34()
    {}
    virtual void vf38()
    {}
    virtual void vf3C()
    {}
    virtual void vf40()
    {}
    virtual void vf44()
    {}
    virtual void vf48()
    {}
    virtual void vf4C()
    {}
    virtual void vf50()
    {}
    virtual void vf54()
    {}
    virtual void vf58()
    {}
    virtual void vf5C()
    {}
    virtual void vf60()
    {}
    virtual void vf64()
    {}
    virtual void vf68()
    {}
    virtual void vf6C()
    {}
    virtual void vf70()
    {}
    virtual void vf74()
    {}
    virtual void vf78()
    {}
    virtual void vf7C()
    {}
    virtual void vf80()
    {}
    virtual void vf84()
    {}
    virtual void vf88()
    {}
    virtual void vf8C()
    {}
    virtual void vf90()
    {}
    virtual void vf94()
    {}
    virtual void vf98()
    {}
    virtual void vf9C()
    {}
    virtual void vfA0()
    {}
    virtual void vfA4()
    {}
    virtual void vfA8()
    {}
    virtual void vfAC()
    {}
    virtual void vfB0()
    {}
    virtual void vfB4()
    {}
    virtual void vfB8()
    {}
    virtual void vfBC()
    {}
    virtual void vfC0()
    {}
    virtual void vfC4()
    {}
    virtual void vfC8()
    {}
    virtual void vfCC()
    {}
    virtual void vfD0()
    {}
    virtual void vfD4()
    {}
    virtual void vfD8()
    {}
    virtual void vfDC()
    {}
    virtual void vfE0()
    {}
    virtual void vfE4()
    {}
    virtual void vfE8()
    {}
    virtual void vfEC()
    {}
    virtual void vfF0()
    {}
    virtual void vfF4()
    {}
    virtual void vfF8()
    {}
    virtual void vfFC()
    {}
    virtual void vf100()
    {}
    virtual void vf104()
    {}
    virtual void vf108()
    {}
    virtual void vf10C()
    {}
    virtual void vf110()
    {}
    virtual void vf114()
    {}
    virtual void vf118()
    {}
    virtual void vf11C()
    {}
    virtual void vf120()
    {}
    virtual void vf124()
    {}
    virtual void vf128()
    {}
    virtual void vf12C()
    {}
    virtual void vf130()
    {}
    virtual void vf134()
    {}
    virtual void vf138()
    {}
    virtual void vf13C()
    {}
    virtual void vf140()
    {}
    virtual void vf144()
    {}
    virtual void vf148()
    {}
    virtual void vf14C()
    {}
    virtual void vf150()
    {}
    virtual void vf154()
    {}
    virtual void vf158()
    {}
    virtual void vf15C()
    {}
    virtual void vf160()
    {}
    virtual void vf164()
    {}
    virtual void vf168()
    {}
    virtual void vf16C()
    {}
    virtual void vf170()
    {}
    virtual void vf174()
    {}
    virtual void vf178()
    {}
    virtual void vf17C()
    {}
    virtual void vf180()
    {}
    virtual void vf184()
    {}
    virtual void vf188()
    {}
    virtual void vf18C()
    {}
    virtual void vf190()
    {}
    virtual void vf194()
    {}
    virtual void vf198()
    {}
    virtual void vf19C()
    {}
    virtual void vf1A0()
    {}
    virtual void vf1A4()
    {}
    virtual void vf1A8()
    {}
    virtual void vf1AC()
    {}
    virtual void vf1B0()
    {}
    virtual void vf1B4()
    {}
    virtual void vf1B8()
    {}
    virtual void vf1BC()
    {}
    virtual void vf1C0()
    {}
    virtual void vf1C4()
    {}
    virtual void vf1C8()
    {}
    virtual void vf1CC()
    {}
};

class SourceLocal : public SourceBaseLocal
{
  public:
    virtual FlameObjectLocal* GetFlameObject();
};

FlameObjectLocal* SourceLocal::GetFlameObject()
{
    return 0;
}

// Sets *result to 1.0 if source has a flame object whose state passes FUN_00578400, else 0.0, logs it when debug printing is on, and returns true.
// @fnv 0x005a1b80
// src: XBOX_PDB 0x005a1b80
// pdb: Script::HasFlamesConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pav
bool __cdecl Script_HasFlamesConditionFunction(SourceLocal* source, unsigned int arg1, unsigned int arg2, double* result)
{
    *result = 0.0;
    if (source != 0)
    {
        if (source->GetFlameObject() != 0)
        {
            FlameObjectLocal* flame = source->GetFlameObject();
            if (flame != 0)
            {
                float value;
                if (TESObjectREFR_HasAddonNodes(flame->GetFlameState()))
                {
                    value = 1.0f;
                }
                else
                {
                    value = 0.0f;
                }
                *result = value;
            }
        }
    }
    if (bPrintConditionDebug)
    {
        DebugLog("HasFlames >> %0.2f", *result);
    }
    return true;
}

namespace fnv_005a1e70 {

void __cdecl _DebugLog(const char* format, ...);
__declspec(thread) bool g_DebugLogFlag;
// Sets result to 1.0 if the player is a murderer, otherwise 0.0, logs it when debug logging is enabled, and returns true.
// @fnv 0x005a1e70
// src: XBOX_PDB 0x005a1e70
// pdb: Script::IsPCAMurdererConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_IsPCAMurdererConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = ((ConditionPlayerCharacter*)g_thePlayer)->IsMurderer() ? 1.0f : 0.0f;
    if (g_DebugLogFlag)
        _DebugLog("IsPlayerAMurderer >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a1e70

namespace fnv_005a2050 {

extern "C" void __cdecl Interface_PrintLine(const char*, ...);
extern const char str_010359b4[];
__declspec(thread) unsigned char g_tlsFlag;

// Sets result to the value returned by the player's GetField6dc and logs it when g_tlsFlag is set, then returns true.
// @fnv 0x005a2050
// src: XBOX_RETAIL_PDB 0x005a2050 (was EXE)
// pdb: Script::GetAmountStolenSoldConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_GetAmountStolenSoldConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = (double)((ConditionPlayerCharacter*)g_thePlayer)->GetField6dc();
    if (g_tlsFlag)
        Interface_PrintLine(str_010359b4, afReturnValue);
    return true;
}
}  // namespace fnv_005a2050

bool __cdecl HotkeyWheelProbeA();
void __cdecl _DebugLog(const char* apFormat, ...);
__declspec(thread) unsigned char g_tlsFlags[0x269];
// Sets result to 1.0 if HotkeyWheelProbeA() is true, otherwise 0.0, logs it when g_tlsFlags[0x268] is set, and returns true.
// @fnv 0x005a37b0
// src: XBOX_RETAIL_PDB 0x005a37b0 (was EXE)
// pdb: Script::IsXboxConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Script_IsXboxConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    afReturnValue = HotkeyWheelProbeA() ? 1.0f : 0.0f;
    if (g_tlsFlags[0x268])
        _DebugLog("IsXBox >> %1.0f", afReturnValue);
    return true;
}

namespace fnv_005a3b20 {
class BGSAction;



extern PlayerCharacter* g_thePlayer;
extern __declspec(thread) bool tls_conditionEcho;

void DebugLog(const char* fmt, ...);

// Sets result to 0.0, then stores g_thePlayer->HasAction(action) into result, logs it if tls_conditionEcho is set, and returns true.
// @fnv 0x005a3b20
// src: XBOX_PDB 0x005a3b20
// pdb: Script::IsPlayerActionActiveConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iAction
bool __cdecl Script_IsPlayerActionActiveConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    void* action = apParam1;
    afReturnValue = g_thePlayer->HasAction(action);
    if (tls_conditionEcho)
    {
        DebugLog("IsActionInList >> %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a3b20

struct HitDataBoolFlag : BooleanFloatQuery
{
    bool Flag(unsigned int);
};

struct EssentialVirtualActor
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual bool IsEssentialActor();
};

// @fnv 0x005a3c90
// src: XBOX_PDB 0x005a3c90
// pdb: Script::GetLastHitCriticalConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetLastHitCriticalConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference)
    {
        if (reinterpret_cast<EssentialVirtualActor*>(reference)->IsEssentialActor())
        {
            Actor* actor = reinterpret_cast<Actor*>(reference);
            if (reinterpret_cast<Actor*>(actor)->RefreshActorRuntimeData())
            {
                afReturnValue = reinterpret_cast<HitDataBoolFlag*>(reinterpret_cast<Actor*>(actor)->RefreshActorRuntimeData())->Flag(4) ? 1.0f : 0.0f;
            }
        }
    }
    return true;
}

struct MeasuredValue
{
    unsigned int PathingSolution_GetVirtualNodeCount();
};
typedef bool(__thiscall* EligibilityMethod)(void*);
typedef MeasuredValue*(__thiscall* ValueMethod)(void*);
union ExtendedValue
{
    __int64 signedValue;
    struct
    {
        unsigned int low;
        unsigned int high;
    };
};
// Writes 0.0 to result, then if object passes its eligibility check and returns a value, stores that value's count as a double in result; always returns true.
// @fnv 0x005a42b0
// src: EXE 0x005a42b0
bool __cdecl Cmd_GetGroupTargetCount_Eval(void* object, void* unusedContext, void* unusedTarget, double* result)
{
    *result = 0.0;
    if (object && ((EligibilityMethod)(*(void***)object)[64])(object))
    {
        void* reference = object;
        MeasuredValue* item = ((ValueMethod)(*(void***)reference)[254])(reference);
        if (item)
        {
            ExtendedValue extCount;
            extCount.low = item->PathingSolution_GetVirtualNodeCount();
            extCount.high = 0;
            *result = static_cast<double>(extCount.signedValue);
        }
    }
    return true;
}

namespace fnv_005a4540 {
extern __declspec(thread) unsigned char DAT_tls_0268[0x269];
extern "C" void __cdecl Interface_PrintLine(const char* format, ...);
extern char str_01035ee4[];

// Sets result to 0.0, calls Unk_B6 on the reference if it is a mobile object, and logs result when the TLS flag is set; returns true.
// @fnv 0x005a4540
// src: XBOX_PDB 0x005a4540
// pdb: Script::GetDialogueEmotionValueConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pmob
bool __cdecl Script_GetDialogueEmotionValueConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference->IsMobileObject())
    {
        MobileObject* mobile = static_cast<MobileObject*>(reference);
        mobile->Unk_B6();
    }
    if (DAT_tls_0268[0x268])
    {
        Interface_PrintLine(str_01035ee4, afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a4540

extern "C" void __cdecl Interface_PrintLine(const char*, int);
extern "C" const char DAT_01035f64[];
struct RuntimeState
{
    unsigned char flag;
};
extern __declspec(thread) RuntimeState gRuntimeState;

// Sets *out to 0.0, then to 1.0 if the actor is active and FUN_00566950 returns true; logs *out when gRuntimeState flag is set; returns 1.
// @fnv 0x005a4820
// src: XBOX_PDB 0x005a4820
// pdb: Script::GetPlayerTeammateConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
unsigned char __cdecl Script_GetPlayerTeammateConditionFunction(Actor* apRefObject, unsigned int apParam1, unsigned int apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* p = apRefObject;
        if (p->IsPlayerTeammate())
            *afReturnValue = 1.0;
        if (*((unsigned char*)&gRuntimeState + 0x268))
            Interface_PrintLine(DAT_01035f64, (int)*afReturnValue);
    }
    return 1;
}

class FUN_0041cf00_shell
{
  public:
    void* ExtraDataList_GetPlayerCrimeList();
};

extern bool __fastcall _ref_008256d0(void*);
void DebugLog(const char*, ...);
extern __declspec(thread) bool g_bShowConditionDebug;

// Sets result to 1.0 when the reference is an actor whose extra data passes FUN_0041cf00 and fails _ref_008256d0, logging the outcome when condition debug is on.
// @fnv 0x005a4930
// src: XBOX_PDB 0x005a4930
// pdb: Script::GetActorCrimePlayerEnemyConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetActorCrimePlayerEnemyConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        TESObjectREFR* actor = apRefObject;
        if (((FUN_0041cf00_shell*)actor->GetExtraData())->ExtraDataList_GetPlayerCrimeList() &&
            !_ref_008256d0(((FUN_0041cf00_shell*)actor->GetExtraData())->ExtraDataList_GetPlayerCrimeList()))
        {
            afReturnValue = 1.0;
        }

        if (g_bShowConditionDebug)
        {
            if (afReturnValue != 0.0)
            {
                DebugLog("This actor is an enemy of player because of crime");
            }
            else
            {
                DebugLog("This actor is not an enemy of player because of crime");
            }
        }
    }

    return true;
}

namespace fnv_005a50f0 {
struct TlsData
{
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    int unk0d0;
    int unk0d4;
    int unk0d8;
    int unk0dc;
    int unk0e0;
    int unk0e4;
    int unk0e8;
    int unk0ec;
    int unk0f0;
    int unk0f4;
    int unk0f8;
    int unk0fc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    unsigned char debugLogging;
};
extern __declspec(thread) TlsData g_tls;







void __cdecl DebugLog(const char* fmt, ...);

// @fnv 0x005a50f0
// src: XBOX_PDB 0x005a50f0
// pdb: Script::GetRadiationLevelConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetRadiationLevelConditionFunction(TESObjectREFR* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference && reference->IsActor())
    {
        Actor* actor = (Actor*)reference;
        afReturnValue = 0.0;
        if (actor->GetCurrentProcess())
        {
            afReturnValue = actor->GetCurrentProcess()->GetControllerPhase() + actor->GetCurrentProcess()->GetAnimationElapsedTime() +
                     actor->GetCurrentProcess()->GetAnimationRemainingTime();
        }
        if (g_tls.debugLogging)
        {
            DebugLog("%s radiation level is %.2f", ((MobileObject*)reference)->GetFullName(), afReturnValue);
        }
    }
    return true;
}
}  // namespace fnv_005a50f0

extern PlayerCharacter* g_thePlayer;
extern __declspec(thread) bool tls_conditionEcho;

namespace ActorValue {
bool __cdecl IsSkill(Index aeSkill);
}
void __cdecl DebugLog(char const* fmt, ...);

class PC7d
{
  public:
    TESClass* GetClass();
};

// Sets result to 1.0 when reference is an actor and the given skill is one of the player's tag skills, then logs the result if tls_conditionEcho is set.
// @fnv 0x005a5e90
// src: XBOX_PDB 0x005a5e90
// pdb: Script::IsPlayerTagSkillConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: iActorValueIndex, pactor, eskill
bool __cdecl Script_IsPlayerTagSkillConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (apRefObject && apRefObject->IsActor())
    {
        void* skillArg = apParam1;
        TESObjectREFR* ref = apRefObject;
        ActorValue::Index skill = static_cast<ActorValue::Index>(reinterpret_cast<int>(skillArg));
        if (ActorValue::IsSkill(skill) && reinterpret_cast<PC7d*>(g_thePlayer)->GetClass()->IsTagSkill(skill))
        {
            afReturnValue = 1.0;
        }
    }
    if (tls_conditionEcho)
    {
        DebugLog("IsPlayerTagSkill >> %.0f", afReturnValue);
    }
    return true;
}

extern char* DAT_011dea3c;
extern double DAT_010290b0;
unsigned int __fastcall PlayerCharacter_GetCasinoDataList(char*);
extern "C" void* __fastcall FUN_006815c0(void*);
extern "C" unsigned int __fastcall GetHavokWorldObjectCountInSceneGraph_0084e3a0(void*);
extern "C" void* __fastcall TESCasino_GetData(void*);
extern "C" void* __fastcall FUN_00726070(void*);
struct Record
{
    unsigned int formId;
    int threshold;
};
struct EntryHolder
{
    Record* record;
};
struct SpellData
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, multiplier;
};
// Walks the entry list, matches the subject's form ID, and stores the highest tier whose scaled multiplier stays within the record threshold.
// @fnv 0x005a6170
// src: EXE 0x005a6170
bool __cdecl Cmd_GetCasinoWinningStage_Eval(int unused, void* subject, int unused2, double* result)
{
    void* target = subject;
    if (target != 0)
    {
        void* current = (void*)PlayerCharacter_GetCasinoDataList(DAT_011dea3c);
        while (current != 0 && ((EntryHolder*)FUN_006815c0(current))->record != 0)
        {
            if (((EntryHolder*)FUN_006815c0(current))->record->formId == GetHavokWorldObjectCountInSceneGraph_0084e3a0(target))
            {
                int limit;
                {
                    int multiplier = ((SpellData*)TESCasino_GetData(target))->multiplier;
                    limit = ((EntryHolder*)FUN_006815c0(current))->record->threshold;
                    *result = 0.0;
                    for (int i = 0; i < 4; i++)
                    {
                        if ((double)multiplier * ((double)(i + 1) * DAT_010290b0) <= (double)limit)
                        {
                            *result = (double)(i + 1);
                        }
                    }
                }
            }
            current = FUN_00726070(current);
        }
    }
    else
    {
        return false;
    }
    return true;
}

struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

class RefA
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void GetStartingAngle(NiPoint3*);
};
// Converts the starting angle of a reference on the given axis from radians to degrees and stores it in result.
// @fnv 0x0059c2d0
// src: XBOX_PDB 0x0059c2d0
// pdb: Script::GetStartingAngleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: cAxis, pos
bool Script_GetStartingAngleConditionFunction(RefA* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    int iAxis = (int)apParam1;
    if (reference)
    {
        // The original local point was an uninitialized aggregate.
        float kAngle[3];
        reference->GetStartingAngle(reinterpret_cast<NiPoint3*>(kAngle));
        switch (iAxis)
        {
        case 'X':
            afReturnValue = kAngle[0] * 57.2957763671875;
            break;
        case 'Y':
            afReturnValue = kAngle[1] * 57.2957763671875;
            break;
        case 'Z':
            afReturnValue = kAngle[2] * 57.2957763671875;
            break;
        }
        if (DAT_0126fd98.bDebug)
            Interface_PrintLine("GetStartingAngle: %c >> %0.2f", iAxis, afReturnValue);
    }
    return true;
}

namespace fnv_0059c680 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class AVOwner
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual float GetActorValue(int);
};
class BaseV
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    int unkD0;
    int unkD4;
    int unkD8;
    int unkDC;
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    int unkFC;
    AVOwner kOwner;
};
const char* ActorValue_GetActorValueScriptName(int);
class ActorV
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    AVOwner kAVOwner;
    bool FUN_00440da0();
    BaseV* FUN_004181e0();
};
// Gets the selected actor value from the actor or returned owner, stores it in result, and logs it when bDebug is set.
// @fnv 0x0059c680
// src: XBOX_PDB 0x0059c680
// pdb: Script::GetPermanentActorValueConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pActor, iActorValueIndex
bool Script_GetPermanentActorValueConditionFunction(ActorV* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    int eAV = (int)apParam1;
    ActorV* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    if (pActor)
    {
        if (!pActor->FUN_00440da0())
            afReturnValue = pActor->kAVOwner.GetActorValue(eAV);
        else
        {
            AVOwner* pOwner = &pActor->FUN_004181e0()->kOwner;
            afReturnValue = pOwner->GetActorValue(eAV);
        }
        if (DAT_0126fd98.bDebug)
            Interface_PrintLine("GetActorValue: %s >> %0.2f", ActorValue_GetActorValueScriptName(eAV), afReturnValue);
    }
    return true;
}
}  // namespace fnv_0059c680

namespace fnv_0059d320 {


__declspec(thread) bool g_DebugLogEnabled;
void __cdecl _DebugLog(const char* fmt, ...);

// Returns the clothing value of a Character via FUN_008d3110 when the TESObjectREFR is a form type 0x2a, otherwise leaves afReturnValue unchanged.
// @fnv 0x0059d320
// src: XBOX_PDB 0x0059d320
// pdb: Script::GetClothingValueConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetClothingValueConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Character* pactor = 0;
    if (apRefObject)
    {
        if (reinterpret_cast<TESObject*>(reinterpret_cast<TESObject*>(apRefObject)->GetNext())->FNV_GetFormType() ==
            0x2a)
            pactor = reinterpret_cast<Character*>(apRefObject);
    }
    if (pactor)
        afReturnValue = reinterpret_cast<ConditionCharacter*>(pactor)->GetClothingValue();
    if (g_DebugLogEnabled)
        _DebugLog("GetClothingValue >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059d320

namespace fnv_0059ea80 {
extern float DAT_01017d00;

// @fnv 0x0059ea80
// pdb: Sky::IsSnowing | TESConditionFunctions.obj | debug, call graph, medium
}  // namespace fnv_0059ea80

bool ConditionSky::IsSnowing()
{
    return (pCurrentWeather != 0 && static_cast<ConditionWeather*>(pCurrentWeather)->GetFlag() &&
            fCurrentWeatherPct > pCurrentWeather->GetWeatherData(6, 0.999000013f, 0.0f)) ||
           (pLastWeather != 0 && static_cast<ConditionWeather*>(pLastWeather)->GetFlag() &&
            fCurrentWeatherPct < pLastWeather->GetWeatherData(7, 1.0f, fnv_0059ea80::DAT_01017d00));
}


namespace fnv_0059eb60 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);


// Reads the current weather percent from the Sky object, logs it when bDebug is set, and returns true.
// @fnv 0x0059eb60
// src: XBOX_RETAIL_PDB 0x0059eb60 (was EXE)
// pdb: Script::GetWeatherPercentConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_GetWeatherPercentConditionFunction(void* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = reinterpret_cast<ConditionSky*>(Sky::GetInstance())->GetCurrentWeatherPercent();
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetCurrentWeatherPercent >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059eb60

namespace fnv_0059f540 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class RaceP
{
  public:
    bool TESRace_GetPlayable();
};

extern TESObjectREFR* DAT_011cab1c;
extern float DAT_011cab20;
// Caches the playable-race result by reference pointer, logs it when bDebug is set, and always returns true.
// @fnv 0x0059f540
// src: XBOX_PDB 0x0059f540
// pdb: Script::GetIsPlayableRaceConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pnpc, prace
bool Script_GetIsPlayableRaceConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    if (DAT_011cab1c == apRefObject)
        afReturnValue = DAT_011cab20;
    else
    {
        afReturnValue = 0;
        TESNPC* pForm = 0;
        if (apRefObject && apRefObject->BGSSaveFormBuffer_GetForm()->FUN_00401170() == 0x2a)
            pForm = static_cast<TESNPC*>(apRefObject->BGSSaveFormBuffer_GetForm());
        if (pForm)
        {
            RaceP* pRace = reinterpret_cast<RaceP*>(pForm->TESNPC_GetRace());
            if (pRace && pRace->TESRace_GetPlayable())
                afReturnValue = 1;
        }
        DAT_011cab1c = apRefObject;
        DAT_011cab20 = afReturnValue;
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetIsPlayableRace >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_0059f540

namespace fnv_0059f9b0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class ListRes
{
  public:
    bool BSSimpleList_TESLevSpell_IsInList();
};
class FormU
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual bool IsItem();
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual const char* GetName();
    int FUN_00401170();
    ListRes* FUN_00500940(FormU**);
};
FormU* FUN_006008f0();
// Sets result to 1 if the form is the current item or the two calls on it and the current item return true; logs the result.
// @fnv 0x0059f9b0
// src: XBOX_PDB 0x0059f9b0
// pdb: Script::GetIsUsedItemConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pform, plistform
bool Script_GetIsUsedItemConditionFunction(void* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    FormU* pForm = (FormU*)apParam1;
    if (pForm)
    {
        if (pForm->IsItem() && FUN_006008f0() == pForm)
            afReturnValue = 1;
        else if (pForm->FUN_00401170() == 0x55)
        {
            FormU* pList = pForm;
            FormU* pUsed = FUN_006008f0();
            if (pList->FUN_00500940(&pUsed)->BSSimpleList_TESLevSpell_IsInList())
                afReturnValue = 1;
        }
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetIsUsedItem '%s' >> %0.2f", pForm ? pForm->GetName() : "UNKNOWN", afReturnValue);
    return true;
}
}  // namespace fnv_0059f9b0

namespace fnv_005a0150 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class AVOwner
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetActorValue(int);
};
class ActorV
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    AVOwner kAVOwner;
};
// Stores actor value 0x12 in result for an actor and logs it when debug is enabled.
// @fnv 0x005a0150
// src: XBOX_PDB 0x005a0150
// pdb: Script::GetArmorRatingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_GetArmorRatingConditionFunction(ActorV* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    ActorV* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    if (pActor)
    {
        afReturnValue = pActor->kAVOwner.GetActorValue(0x12);
        if (DAT_0126fd98.bDebug)
            Interface_PrintLine("Armor Rating: %0.2f", afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a0150

namespace fnv_005a0e80 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class ActorW
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    bool Actor_IsWaiting();
};
// Checks if the given ActorW is waiting and stores the result in the output parameter, logging it in debug mode.
// @fnv 0x005a0e80
// src: XBOX_PDB 0x005a0e80
// pdb: Script::IsWaitingConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_IsWaitingConditionFunction(ActorW* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    ActorW* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    if (pActor && pActor->Actor_IsWaiting())
        afReturnValue = 1;
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("Is Waiting >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a0e80

namespace fnv_005a0f90 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

class ActorC
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
};
class CrimeC
{
  public:
    bool ProcessLists_IsCrimeinGlobalCrimeList(ActorC*, TESForm*, ActorC*, int, int, int);
};
extern CrimeC DAT_011e0e80;
// Checks if a crime exists between the actor and victim using the crime type index, storing the result in the output parameter.
// @fnv 0x005a0f90
// src: XBOX_PDB 0x005a0f90
// pdb: Script::GetCrimeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: icrime, ptarget, pcriminal
bool Script_GetCrimeConditionFunction(ActorC* apRefObject, TESForm* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    int e = (int)apParam2;
    TESForm* pVictim = 0;
    if (apParam1)
    {
        switch (static_cast<int>(apParam1->FUN_00401170()))
        {
        case 0x3a:
        case 0x3b:
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x69:
            pVictim = apParam1;
        }
    }
    ActorC* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    if (pActor && pVictim)
    {
        if (e > -1 && e < 5)
        {
            if (DAT_011e0e80.ProcessLists_IsCrimeinGlobalCrimeList(pActor, pVictim, pActor, e, 0, -1))
                afReturnValue = 1;
        }
        else
        {
            if (DAT_011e0e80.ProcessLists_IsCrimeinGlobalCrimeList(pActor, pVictim, pActor, -1, 0, -1))
                afReturnValue = 1;
        }
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetCrime >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a0f90

namespace fnv_005a1770 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

class ProcY
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual TESForm* GetY();
};
class ItemZ
{
  public:
    int FUN_0041ca90();
    int BGSProjectile_GetExplosion();
};

// Reads a numeric value from the actor's item or procedure-related form into result and logs it when debug is enabled.
// @fnv 0x005a1770
// src: XBOX_PDB 0x005a1770
// pdb: Script::GetTrespassWarningLevelConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pbasepack, ppack, pproc, pdata, pguardData
bool Script_GetTrespassWarningLevelConditionFunction(Actor* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = -1.0;
    Actor* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    if (pActor)
    {
        ItemZ* pItem = reinterpret_cast<ItemZ*>(pActor->FUN_009344a0());
        if (pItem)
        {
            switch (pItem->FUN_0041ca90())
            {
            case 0x17: {
                ItemZ* pZ = pItem;
                afReturnValue = pZ->BGSProjectile_GetExplosion();
                break;
            }
            case 0xe: {
                ProcY* pProc = reinterpret_cast<ProcY*>(pActor->FUN_008d8520());
                if (pProc)
                {
                    TESForm* pForm = pProc->GetY();
                    if (pForm)
                    {
                        TESForm* pF = pForm;
                        afReturnValue = static_cast<int>(pF->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
                    }
                }
                break;
            }
            }
        }
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("Procedure >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a1770

namespace fnv_005a25f0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
struct Pt
{
    float x, y, z;
    Pt& FUN_006815c0();
};
class NodeH
{
  public:
    Pt* NiAVObject_GetWorldBound();
};
class LimbH
{
  public:
    Pt* NiAVObject_GetWorldTranslate();
};
class BodyPartH
{
  public:
    int NiObjectNET_GetControllers();
};
class BPDataH
{
  public:
    BodyPartH* FUN_005e5130(int);
};
class BaseH
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual BPDataH* GetBPData();
};
class RefH
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual void w47();
    virtual void w48();
    virtual void w49();
    virtual void w50();
    virtual NodeH* Get3D();
    virtual void x0();
    virtual void x1();
    virtual void x2();
    virtual void x3();
    virtual void x4();
    virtual void x5();
    virtual void x6();
    virtual void x7();
    virtual Pt* GetPos();
    BaseH* FUN_004181e0();
};
LimbH* BSUtilities_GetObjectByName(NodeH*, int);
struct TgtH
{
    int m0;
    int m4;
    int m8;
    RefH* dst;
    int fB;
};
class VatsH
{
  public:
    int FUN_0044ddc0();
    TgtH* VATS_GetCurrentAction();
};
extern VatsH DAT_011f2250;
extern RefH* DAT_011dea3c;
bool ActionPoints_IsAttackAction(int);
// Returns the vertical height difference between the current VATS target's position and the player, using limb position when available.
// @fnv 0x005a25f0
// src: XBOX_PDB 0x005a25f0
// pdb: Script::GetVATSTargetHeightConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pcommand, etargetLimb, ptarget, ptarget3d, targetPos, btargetSet, pbodyPartData, pactor, pbodyPart
bool Script_GetVATSTargetHeightConditionFunction(void* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    if (DAT_011f2250.FUN_0044ddc0() == 4)
    {
        TgtH* pTarget = DAT_011f2250.VATS_GetCurrentAction();
        if (pTarget && ActionPoints_IsAttackAction(pTarget->m0))
        {
            bool f;
            Pt kPos;
            RefH* dst = pTarget->dst;
            int fB = pTarget->fB;
            if (dst)
            {
                NodeH* p3D = dst->Get3D();
                kPos.FUN_006815c0();
                f = false;
                if (fB != -1 && dst->IsActor())
                {
                    RefH* a = dst;
                    BPDataH* pBPData = a->FUN_004181e0()->GetBPData();
                    if (pBPData)
                    {
                        BodyPartH* pBodyPart = pBPData->FUN_005e5130(fB);
                        if (pBodyPart)
                        {
                            LimbH* pLimb = BSUtilities_GetObjectByName(a->Get3D(), pBodyPart->NiObjectNET_GetControllers());
                            if (pLimb)
                            {
                                kPos = *pLimb->NiAVObject_GetWorldTranslate();
                                f = true;
                            }
                        }
                    }
                }
                if (!f)
                {
                    if (p3D)
                        kPos = p3D->NiAVObject_GetWorldBound()->FUN_006815c0();
                    else
                        kPos = *dst->GetPos();
                }
                afReturnValue = kPos.z - DAT_011dea3c->GetPos()->z;
            }
        }
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("VATS Target Height >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a25f0

namespace fnv_005a2810 {
class PlayerS
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual bool IsInSandman();
};
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

extern PlayerS* DAT_011dea3c;
// Checks if the given PlayerS is the global player and in Sandman, logs the result in debug mode, and always returns true.
// @fnv 0x005a2810
// src: XBOX_PDB 0x005a2810
// pdb: Script::GetSandmanConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_GetSandmanConditionFunction(PlayerS* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    if (apRefObject == DAT_011dea3c)
        afReturnValue = DAT_011dea3c->IsInSandman();
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("Player is in Sandman action >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a2810

namespace fnv_005a2910 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

// 0x005a29b0 reads Actor's critical stage; the shared interface lacks this getter.
struct CriticalStageCondition : Actor
{
    int GetCriticalStage();
};
extern const char* DAT_0119bbb0[];
// Checks if the actor is in the given stage and logs the result when debug is enabled.
// @fnv 0x005a2910
// src: XBOX_RETAIL_PDB 0x005a2910 (was EXE)
// pdb: Script::IsInCritStageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: estage, pact
bool Script_IsInCritStageConditionFunction(Actor* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    int iStage = (int)apParam1;
    if (apRefObject->IsActor())
    {
        Actor* pActor = apRefObject;
        if (static_cast<CriticalStageCondition*>(pActor)->GetCriticalStage() == iStage)
            afReturnValue = 1;
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("Actor %s in stage %s.", afReturnValue == 1 ? "IS" : "IS NOT", DAT_0119bbb0[iStage]);
    return true;
}
}  // namespace fnv_005a2910

namespace fnv_005a2ce0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

class ArmorB
{
  public:
    bool GetArmorWeight();
};
struct FUN_004459e0
{
    int a, b;
    TESForm* FUN_0044ddc0();
    ~FUN_004459e0();
};
class InvB
{
  public:
    FUN_004459e0* InventoryChanges_GetWornItem(int, int);
};

InvB* FUN_004bf220(Actor*);
// Sets result to 1.0 for non-heavy armor or 2.0 for heavy armor when a type 0x18 entry is found; otherwise it remains 0.
// @fnv 0x005a2ce0
// src: XBOX_RETAIL_PDB 0x005a2ce0 (was EXE)
// pdb: Script::GetArmorRatingUpperConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pchange, pitem, parmo, eweight
bool Script_GetArmorRatingUpperConditionFunction(Actor* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    afReturnValue = 0;
    if (pActor)
    {
        InvB* pInv = FUN_004bf220(apRefObject);
        if (pInv)
        {
            FUN_004459e0* pInventoryEntry = pInv->InventoryChanges_GetWornItem(2, 0);
            if (pInventoryEntry)
            {
                ArmorB* pArmor = 0;
                if (pInventoryEntry->FUN_0044ddc0() && pInventoryEntry->FUN_0044ddc0()->FUN_00401170() == 0x18)
                    pArmor = (ArmorB*)pInventoryEntry->FUN_0044ddc0();
                if (pArmor)
                {
                    bool bHeavy = pArmor->GetArmorWeight();
                    if (!bHeavy)
                        afReturnValue = 1;
                    else
                        afReturnValue = 2.0;
                }
                delete pInventoryEntry;
            }
        }
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("Armor Rating upper body is %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a2ce0

namespace fnv_005a3390 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class ActorE
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    bool TESObjectREFR_IsPartofEvilFaction();
    const char* TESObjectREFR_GetFullName();
};
// Checks if the reference is an actor and sets result to 1 if it is evil, logging the actor name when debug is enabled.
// @fnv 0x005a3390
// src: XBOX_PDB 0x005a3390
// pdb: Script::IsActorEvilConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_IsActorEvilConditionFunction(ActorE* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    ActorE* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    afReturnValue = 0;
    if (pActor)
    {
        if (pActor->TESObjectREFR_IsPartofEvilFaction())
            afReturnValue = 1;
        if (DAT_0126fd98.bDebug && afReturnValue != 0)
            Interface_PrintLine("%s  is evil ", pActor->TESObjectREFR_GetFullName());
        else if (DAT_0126fd98.bDebug)
            Interface_PrintLine("%s  is not evil ", pActor->TESObjectREFR_GetFullName());
    }
    return true;
}
}  // namespace fnv_005a3390

namespace fnv_005a3460 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;

void Interface_PrintLine(const char*, ...);

// Checks if the reference actor is the current crime victim target and sets result to 1 or 0, logging the outcome in debug mode.
// @fnv 0x005a3460
// src: XBOX_RETAIL_PDB 0x005a3460 (was EXE)
// pdb: Script::IsActorVictimConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pNPC
bool Script_IsActorVictimConditionFunction(Actor* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pActor = 0;
    if (apRefObject && apRefObject->IsActor())
        pActor = apRefObject;
    afReturnValue = 0;
    if (pActor && pActor->IsCharacter())
    {
        void* pTarget = pActor->BGSSaveFormBuffer_GetForm();
        if (pTarget && pTarget == DAT_0126fd98.pTarget)
            afReturnValue = 1;
        if (DAT_0126fd98.bDebug && afReturnValue != 0)
            Interface_PrintLine("%s  crime victim ", pActor->TESObjectREFR_GetFullName());
        else if (DAT_0126fd98.bDebug)
            Interface_PrintLine("%s  is not a crime victim ", pActor->TESObjectREFR_GetFullName());
    }
    return true;
}
}  // namespace fnv_005a3460

namespace fnv_005a3870 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
bool Interface_Has360Controller();
// Stores a 0.0 or 1.0 value into result based on FUN_00709d40, logs it when bDebug is set, and returns true.
// @fnv 0x005a3870
// src: XBOX_RETAIL_PDB 0x005a3870 (was EXE)
// pdb: Script::IsPCConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_IsPCConditionFunction(void* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 1;
    afReturnValue = Interface_Has360Controller() ? 0.0f : 1.0f;
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("IsPC >> %1.0f", afReturnValue);
    return true;
}
}  // namespace fnv_005a3870





extern SettingT_GameSettingCollection_ DAT_011d0844;



// Sets result to 1 when the actor's vfn_344 value against g_thePlayer is at least the DAT_011d0844 setting; otherwise it remains 0.
// @fnv 0x005a3e90
// src: XBOX_PDB 0x005a3e90
// pdb: Script::HasFriendDispositionConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, idispos
bool __cdecl Script_HasFriendDispositionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        TESObjectREFR* actor = apRefObject;
        // The shared Actor slot 0x344 is still declared void with no arguments.
        typedef int (__thiscall* GetDispositionFunction)(TESObjectREFR*, PlayerCharacter*, int);
        int value = reinterpret_cast<GetDispositionFunction>((*reinterpret_cast<void***>(actor))[0x344 / 4])(actor, g_thePlayer, 0);
        if (value >= *reinterpret_cast<int*>(DAT_011d0844.Int()))
            afReturnValue = 1;
    }
    return true;
}

namespace fnv_005a3fa0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class KillerK
{
  public:
};
class ListRes
{
  public:
    bool BSSimpleList_TESLevSpell_IsInList();
};
class FormK
{
  public:
    ListRes* FUN_00500940(KillerK**);
};
class CombatK
{
  public:
    KillerK* FUN_00825c00();
};
class HolderK
{
  public:
    CombatK* FUN_0042e8c0();
};
class ActorK
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual void w32();
    virtual void w33();
    virtual void w34();
    virtual void w35();
    virtual void w36();
    virtual void w37();
    virtual void w38();
    virtual void w39();
    virtual void w40();
    virtual void w41();
    virtual void w42();
    virtual void w43();
    virtual void w44();
    virtual void w45();
    virtual void w46();
    virtual void w47();
    virtual void w48();
    virtual void w49();
    virtual void w50();
    virtual void w51();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual void w58();
    virtual void w59();
    virtual void w60();
    virtual void w61();
    virtual void w62();
    virtual void w63();
    virtual void w64();
    virtual void w65();
    virtual void w66();
    virtual void w67();
    virtual void w68();
    virtual void w69();
    virtual void w70();
    virtual void w71();
    virtual void w72();
    virtual void w73();
    virtual bool IsDead(int);
    void* FUN_008d8520();
    HolderK* BSFile_GetDevice();
};
// Sets result to 1 when the actor checks pass and the list call's returned object passes its boolean check.
// @fnv 0x005a3fa0
// src: XBOX_RETAIL_PDB 0x005a3fa0 (was EXE)
// pdb: Script::GetKillerObjectConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pformlist, pweap, pDeathStruct
bool Script_GetKillerObjectConditionFunction(ActorK* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    FormK* pList = (FormK*)apParam1;
    ActorK* pActor = 0;
    if (reference && reference->IsActor())
        pActor = reference;
    if (pActor && pActor->FUN_008d8520() && pActor->IsDead(0) && pList)
    {
        CombatK* pCombat = pActor->BSFile_GetDevice()->FUN_0042e8c0();
        KillerK* pKillerEntry = pCombat->FUN_00825c00();
        if (pKillerEntry && pList->FUN_00500940(&pKillerEntry)->BSSimpleList_TESLevSpell_IsInList())
            afReturnValue = 1;
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("IsKillerObject >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a3fa0

struct FUN_00990890_shell
{
    unsigned int CombatGroup_GetMemberCount();
};

class ActorA5 : public MobileObject
{
  public:
    virtual void vfn_c1();
    virtual void vfn_c2();
    virtual void vfn_c3();
    virtual void vfn_c4();
    virtual void vfn_c5();
    virtual void vfn_c6();
    virtual void vfn_c7();
    virtual void vfn_c8();
    virtual void vfn_c9();
    virtual void vfn_ca();
    virtual void vfn_cb();
    virtual void vfn_cc();
    virtual void vfn_cd();
    virtual void vfn_ce();
    virtual void vfn_cf();
    virtual void vfn_d0();
    virtual void vfn_d1();
    virtual void vfn_d2();
    virtual void vfn_d3();
    virtual void vfn_d4();
    virtual void vfn_d5();
    virtual void vfn_d6();
    virtual void vfn_d7();
    virtual void vfn_d8();
    virtual void vfn_d9();
    virtual void vfn_da();
    virtual void vfn_db();
    virtual void vfn_dc();
    virtual void vfn_dd();
    virtual void vfn_de();
    virtual void vfn_df();
    virtual void vfn_e0();
    virtual void vfn_e1();
    virtual void vfn_e2();
    virtual void vfn_e3();
    virtual void vfn_e4();
    virtual void vfn_e5();
    virtual void vfn_e6();
    virtual void vfn_e7();
    virtual void vfn_e8();
    virtual void vfn_e9();
    virtual void vfn_ea();
    virtual void vfn_eb();
    virtual void vfn_ec();
    virtual void vfn_ed();
    virtual void vfn_ee();
    virtual void vfn_ef();
    virtual void vfn_f0();
    virtual void vfn_f1();
    virtual void vfn_f2();
    virtual void vfn_f3();
    virtual void vfn_f4();
    virtual void vfn_f5();
    virtual void vfn_f6();
    virtual void vfn_f7();
    virtual void vfn_f8();
    virtual void vfn_f9();
    virtual void vfn_fa();
    virtual void vfn_fb();
    virtual void vfn_fc();
    virtual void vfn_fd();
    virtual FUN_00990890_shell* vfn_fe();
};

// Returns the value from the shell object obtained via vfn_fe on the actor reference, or 0 if the reference is null, not an actor, or has no shell.
// @fnv 0x005a4240
// src: EXE 0x005a4240
bool __cdecl Cmd_GetGroupMemberCount_Eval(TESObjectREFR* reference, void* apUnused1, void* apUnused2, double& result)
{
    result = 0;
    if (reference && reference->IsActor())
    {
        ActorA5* actor = (ActorA5*)reference;
        if (FUN_00990890_shell* p = actor->vfn_fe())
            result = p->CombatGroup_GetMemberCount();
    }
    return true;
}

namespace fnv_005a4410 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);


// Compares the reference's form type against arg1, stores 1 or 0 in result, and logs the value when bDebug is set.
// @fnv 0x005a4410
// src: XBOX_PDB 0x005a4410
// pdb: Script::GetIsObjectTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: formtype
bool Script_GetIsObjectTypeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    int iType = (int)apParam1;
    if (apRefObject->BGSSaveFormBuffer_GetForm()->FUN_00401170() == iType)
        afReturnValue = 1;
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetIsObjectType is  >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a4410

namespace fnv_005a45c0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class FormW
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void* GetWater();
};
FormW* FUN_006008f0();
// Sets result to 1 when FUN_006008f0 returns a form with nonnull GetWater(), logs result when bDebug is set, and returns true.
// @fnv 0x005a45c0
// src: XBOX_PDB 0x005a45c0
// pdb: Script::IsWaterObjectConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pobject
bool Script_IsWaterObjectConditionFunction(void* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    FormW* pForm = FUN_006008f0();
    if (pForm && pForm->GetWater())
        afReturnValue = 1;
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("IsWaterActivator >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a45c0

namespace fnv_005a4aa0 {
extern unsigned int DAT_0126fd98;
extern void __cdecl DebugLog(char const* fmt, ...);
extern PlayerCharacter* _g_thePlayer;

__declspec(thread) unsigned char tlsCrimeFlags[0x269];

static const char kMinorCrimesMsg[] = "The number of minor crimes is %.2f";

class FUN_005a4b40Class
{
  public:
    virtual void vf00()
    {}
    virtual void vf04()
    {}
    virtual void vf08()
    {}
    virtual void vf0C()
    {}
    virtual void vf10()
    {}
    virtual void vf14()
    {}
    virtual void vf18()
    {}
    virtual void vf1C()
    {}
    virtual void vf20()
    {}
    virtual void vf24()
    {}
    virtual void vf28()
    {}
    virtual void vf2C()
    {}
    virtual void vf30()
    {}
    virtual void vf34()
    {}
    virtual void vf38()
    {}
    virtual void vf3C()
    {}
    virtual void vf40()
    {}
    virtual void vf44()
    {}
    virtual void vf48()
    {}
    virtual void vf4C()
    {}
    virtual void vf50()
    {}
    virtual void vf54()
    {}
    virtual void vf58()
    {}
    virtual void vf5C()
    {}
    virtual void vf60()
    {}
    virtual void vf64()
    {}
    virtual void vf68()
    {}
    virtual void vf6C()
    {}
    virtual void vf70()
    {}
    virtual void vf74()
    {}
    virtual void vf78()
    {}
    virtual void vf7C()
    {}
    virtual void vf80()
    {}
    virtual void vf84()
    {}
    virtual void vf88()
    {}
    virtual void vf8C()
    {}
    virtual void vf90()
    {}
    virtual void vf94()
    {}
    virtual void vf98()
    {}
    virtual void vf9C()
    {}
    virtual void vfA0()
    {}
    virtual void vfA4()
    {}
    virtual void vfA8()
    {}
    virtual void vfAC()
    {}
    virtual void vfB0()
    {}
    virtual void vfB4()
    {}
    virtual void vfB8()
    {}
    virtual void vfBC()
    {}
    virtual void vfC0()
    {}
    virtual void vfC4()
    {}
    virtual void vfC8()
    {}
    virtual void vfCC()
    {}
    virtual void vfD0()
    {}
    virtual void vfD4()
    {}
    virtual void vfD8()
    {}
    virtual void vfDC()
    {}
    virtual void vfE0()
    {}
    virtual void vfE4()
    {}
    virtual void vfE8()
    {}
    virtual void vfEC()
    {}
    virtual void vfF0()
    {}
    virtual void vfF4()
    {}
    virtual void vfF8()
    {}
    virtual void vfFC()
    {}
    virtual bool vf100();

    unsigned int Actor_GetMinorCrimesNumber();
    int Actor_GetFactionMinorCrime();
};

bool FUN_005a4b40Class::vf100()
{
    return false;
}

// src: XBOX_PDB 0x005a4b40
unsigned int FUN_005a4b40Class::Actor_GetMinorCrimesNumber()
{
    return 0;
}

// src: XBOX_RETAIL_PDB 0x008b7e20
int FUN_005a4b40Class::Actor_GetFactionMinorCrime()
{
    return 0;
}

// Returns a true/false flag and sets result to the faction rank sum (or player value) of the actor, logging minor crimes when the crime flag is set.
// @fnv 0x005a4aa0
// src: XBOX_PDB 0x005a4aa0
// pdb: Script::GetMinorCrimeCountConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool __cdecl Script_GetMinorCrimeCountConditionFunction(int apRefObject, unsigned int apParam1, unsigned int apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;

    if (apRefObject != 0 && ((FUN_005a4b40Class*)apRefObject)->vf100())
    {
        FUN_005a4b40Class* object = (FUN_005a4b40Class*)apRefObject;

        if (object == (FUN_005a4b40Class*)_g_thePlayer)
        {
            int value = (int)object->Actor_GetMinorCrimesNumber();
            afReturnValue = (double)value;
        }
        else
        {
            int value = object->Actor_GetFactionMinorCrime();
            afReturnValue = (double)value;
        }

        if (tlsCrimeFlags[0x268] != 0)
        {
            DebugLog(kMinorCrimesMsg, afReturnValue);
        }
    }

    return true;
}
}  // namespace fnv_005a4aa0

namespace fnv_005a4cd0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

// Computes the ratio of reference's modified damage per second to arg1's, storing it in result and logging the outcome in debug mode.
// @fnv 0x005a4cd0
// src: XBOX_PDB 0x005a4cd0
// pdb: Script::GetThreatRatioConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetactor, pthisactor
bool Script_GetThreatRatioConditionFunction(Actor* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    Actor* pTarget = (Actor*)apParam1;
    if (reference && reference->IsActor() && pTarget)
    {
        Actor* pActor = reference;
        afReturnValue = pActor->GetCombatRating(-1.0f) / pTarget->GetCombatRating(-1.0f);
        if (DAT_0126fd98.bDebug)
            Interface_PrintLine("GetThreatRatio: '%s' to '%s' >> %.2f", pActor->GetName(), pTarget->GetName(), afReturnValue);
    }
    else if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetThreatRatio >> FAILED");
    return true;
}
}  // namespace fnv_005a4cd0

namespace fnv_005a4dd0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class AVOwner
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetActorValue(int);
};
class ActorV
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    AVOwner kAVOwner;
};
int TESActorBaseData_GetAlignmentForKarma(float);
extern const char* DAT_01186cf4[];
// Checks if the actor's alignment actor value matches the requested alignment index and logs the result in debug mode.
// @fnv 0x005a4dd0
// src: XBOX_PDB 0x005a4dd0
// pdb: Script::GetIsAlignmentConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: echeck, pactor
bool Script_GetIsAlignmentConditionFunction(ActorV* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    int iAlignment = (int)apParam1;
    if (apRefObject && apRefObject->IsActor())
    {
        ActorV* pActor = apRefObject;
        if (TESActorBaseData_GetAlignmentForKarma(pActor->kAVOwner.GetActorValue(0x17)) == iAlignment)
            afReturnValue = 1;
    }
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetIsAlignment '%s' >> %s", DAT_01186cf4[iAlignment], afReturnValue > 0 ? "true" : "false");
    return true;
}
}  // namespace fnv_005a4dd0

namespace fnv_005a4ea0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
void* FUN_006008f0();
int FUN_00479430(void*);
extern const char* DAT_011869bc[];
// Compares FUN_00479430(FUN_006008f0()) with arg1, stores 1 or 0 in result, and logs the indexed label in debug mode.
// @fnv 0x005a4ea0
// src: XBOX_PDB 0x005a4ea0
// pdb: Script::GetIsUsedItemEquipTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: echeck
bool Script_GetIsUsedItemEquipTypeConditionFunction(void* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    int iType = (int)apParam1;
    if (FUN_006008f0() && FUN_00479430(FUN_006008f0()) == iType)
        afReturnValue = 1;
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetIsUsedItemEquipType '%s' >> %s", DAT_011869bc[iType], afReturnValue > 0 ? "true" : "false");
    return true;
}
}  // namespace fnv_005a4ea0

namespace fnv_005a4f30 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class Pkg
{
  public:
    int FUN_0041ca90();
};
class Proc
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual Pkg* GetPkg();
};

// Sets result when the actor's package chain exists and the package method returns 0xe; logs a message when bDebug is set.
// @fnv 0x005a4f30
// src: XBOX_RETAIL_PDB 0x005a4f30 (was EXE)
// pdb: Script::GetAggroRadiusViolatedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pact
bool Script_GetAggroRadiusViolatedConditionFunction(Actor* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    if (apRefObject && apRefObject->IsActor())
    {
        Actor* pActor = apRefObject;
        if (reinterpret_cast<Proc*>(pActor->FUN_008d8520()) && reinterpret_cast<Proc*>(pActor->FUN_008d8520())->GetPkg() &&
            reinterpret_cast<Proc*>(pActor->FUN_008d8520())->GetPkg()->FUN_0041ca90() == 0xe)
            afReturnValue = 1;
        if (DAT_0126fd98.bDebug)
        {
            if (afReturnValue > 0)
                Interface_PrintLine("%s has his aggro radius violated ", apRefObject->TESObjectREFR_GetFullName());
            else
                Interface_PrintLine("%s does not have his aggro radius violated ", apRefObject->TESObjectREFR_GetFullName());
        }
    }
    return true;
}
}  // namespace fnv_005a4f30

namespace fnv_005a5020 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class ProcC
{
  public:
    bool MagicTarget_IsEffectTarget(int, int);
};
class ActorC
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bool IsActor();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    ProcC kProc;
    const char* TESObjectREFR_GetFullName();
};
bool ConcussionEffect_GetCheckingConcussions();
// When the reference passes the checks, tests for active effect archetype 0x21, stores 1 if present, and logs when bDebug is set.
// @fnv 0x005a5020
// src: XBOX_PDB 0x005a5020
// pdb: Script::GetConcussedConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_GetConcussedConditionFunction(ActorC* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    if (apRefObject && apRefObject->IsActor() && ConcussionEffect_GetCheckingConcussions())
    {
        ActorC* pActor = apRefObject;
        if (pActor->kProc.MagicTarget_IsEffectTarget(0x21, 0))
            afReturnValue = 1;
        if (DAT_0126fd98.bDebug)
        {
            if (afReturnValue > 0)
                Interface_PrintLine("%s is concussed", apRefObject->TESObjectREFR_GetFullName());
            else
                Interface_PrintLine("%s is not concussed ", apRefObject->TESObjectREFR_GetFullName());
        }
    }
    return true;
}
}  // namespace fnv_005a5020

class refv_a5580
{
  public:
    virtual void v00(void);
    virtual void v01(void);
    virtual void v02(void);
    virtual void v03(void);
    virtual void v04(void);
    virtual void v05(void);
    virtual void v06(void);
    virtual void v07(void);
    virtual void v08(void);
    virtual void v09(void);
    virtual void v10(void);
    virtual void v11(void);
    virtual void v12(void);
    virtual void v13(void);
    virtual void v14(void);
    virtual void v15(void);
    virtual void v16(void);
    virtual void v17(void);
    virtual void v18(void);
    virtual void v19(void);
    virtual void v20(void);
    virtual void v21(void);
    virtual void v22(void);
    virtual void v23(void);
    virtual void v24(void);
    virtual void v25(void);
    virtual void v26(void);
    virtual void v27(void);
    virtual void v28(void);
    virtual void v29(void);
    virtual void v30(void);
    virtual void v31(void);
    virtual void v32(void);
    virtual void v33(void);
    virtual void v34(void);
    virtual void v35(void);
    virtual void v36(void);
    virtual void v37(void);
    virtual void v38(void);
    virtual void v39(void);
    virtual void v40(void);
    virtual void v41(void);
    virtual void v42(void);
    virtual void v43(void);
    virtual void v44(void);
    virtual void v45(void);
    virtual void v46(void);
    virtual void v47(void);
    virtual void v48(void);
    virtual void v49(void);
    virtual void v50(void);
    virtual void v51(void);
    virtual void v52(void);
    virtual void v53(void);
    virtual void v54(void);
    virtual void v55(void);
    virtual void v56(void);
    virtual void v57(void);
    virtual void v58(void);
    virtual void v59(void);
    virtual void v60(void);
    virtual void v61(void);
    virtual void v62(void);
    virtual void v63(void);
    virtual bool BackAreaFree(void);
    double Actor_GetVATSAreaFree(unsigned int apTarget, float afAngle);
};

struct tls_a5580
{
    unsigned int f000;
    unsigned char f004;
};

extern __declspec(thread) tls_a5580 tlsdata_a5580;
void __cdecl DebugLog(const char* fmt, ...);

// If reference is non-null and BackAreaFree succeeds, writes FUN_008bd830's result; logs result when the TLS flag is set, then returns true.
// @fnv 0x005a5580
// src: XBOX_PDB 0x005a5580
// pdb: Script::GetVATSBackAreaFreeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool __cdecl Script_GetVATSBackAreaFreeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    unsigned int arg = (unsigned int)apParam1;
    if (apRefObject != 0)
    {
        if (((refv_a5580*)apRefObject)->BackAreaFree())
        {
            afReturnValue = ((refv_a5580*)apRefObject)->Actor_GetVATSAreaFree(arg, 3.14159274f);
        }
    }
    if (tlsdata_a5580.f004)
    {
        DebugLog("VATSBackAreaFree >> %.2f", afReturnValue);
    }
    return true;
}

namespace fnv_005a5690 {
// 0x008bdbd0 is the actor VATS visibility query; retain this call site's float result.
struct RightTargetVisibilityCondition : Actor
{
    float GetTargetVisibility(Actor* target, float afAngle);
};
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);

// Calls FUN_008bdbd0 on reference with arg1 and 1.5707964f, stores its return value, and logs it.
// @fnv 0x005a5690
// src: XBOX_PDB 0x005a5690
// pdb: Script::GetVATSRightTargetVisibleConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: ptargetRef
bool Script_GetVATSRightTargetVisibleConditionFunction(Actor* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    Actor* pTarget = (Actor*)apParam1;
    if (reference && reference->IsActor())
        afReturnValue = static_cast<RightTargetVisibilityCondition*>(reference)->GetTargetVisibility(pTarget, 1.5707964f);
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("VATSRightTargetVisible >> %.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a5690

namespace fnv_005a5ab0 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class ProcMgr
{
  public:
    int GetFieldPointer();
};
extern ProcMgr DAT_011e0e80;
// Stores the value returned by DAT_011e0e80.GetFieldPointer into result and logs it when bDebug is set.
// @fnv 0x005a5ab0
// src: XBOX_PDB 0x005a5ab0
// pdb: Script::GetActorsInHighConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool Script_GetActorsInHighConditionFunction(void* reference, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = DAT_011e0e80.GetFieldPointer();
    if (DAT_0126fd98.bDebug)
        Interface_PrintLine("GetActorsInHigh >> %0.2f", afReturnValue);
    return true;
}
}  // namespace fnv_005a5ab0

namespace fnv_005a5c40 {
struct TlsData
{
    char pad[0x268];
    bool bDebug;
    char p2[3];
    void* pTarget;
};
extern __declspec(thread) TlsData DAT_0126fd98;
void Interface_PrintLine(const char*, ...);
class NameR
{
  public:
    const char* TESModel_GetModel();
};
class RepR
{
  public:
    int unk00, unk04, unk08, unk0C, unk10, unk14;
    NameR kName;
    float TESReputation_GetReputationPct(int);
};
// When pRep is non-null, stores FUN_00616a60(iType) in result and logs it if bDebug is set.
// @fnv 0x005a5c40
// src: EXE 0x005a5c40
bool Cmd_GetReputationPct_Eval(void* reference, void* apRep, void* aiType, double& afReputation)
{
    RepR* pRep = (RepR*)apRep;
    int iType = (int)aiType;
    if (pRep)
    {
        afReputation = pRep->TESReputation_GetReputationPct(iType);
        if (DAT_0126fd98.bDebug)
            Interface_PrintLine("GetReputation: %s >> %0.2f", pRep->kName.TESModel_GetModel(), afReputation);
    }
    return true;
}
}  // namespace fnv_005a5c40

#include <xmmintrin.h>
namespace fnv_0059c990 {
struct SceneObject
{
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual SceneObject* GetSceneObject();
    NiPoint3& GetTranslate_0043c490();
};
struct CameraView
{
};
struct CameraRoot
{
    SceneObject* BSSceneGraph_GetCameraRoot();
    CameraView* FUN_006629f0();
};
extern CameraRoot* __cdecl Main_GetWorldSceneGraph();
struct VisibilityRef
{
    virtual void Slot000();
    virtual void Slot004();
    virtual void Slot008();
    virtual void Slot00c();
    virtual void Slot010();
    virtual void Slot014();
    virtual void Slot018();
    virtual void Slot01c();
    virtual void Slot020();
    virtual void Slot024();
    virtual void Slot028();
    virtual void Slot02c();
    virtual void Slot030();
    virtual void Slot034();
    virtual void Slot038();
    virtual void Slot03c();
    virtual void Slot040();
    virtual void Slot044();
    virtual void Slot048();
    virtual void Slot04c();
    virtual void Slot050();
    virtual void Slot054();
    virtual void Slot058();
    virtual void Slot05c();
    virtual void Slot060();
    virtual void Slot064();
    virtual void Slot068();
    virtual void Slot06c();
    virtual void Slot070();
    virtual void Slot074();
    virtual void Slot078();
    virtual void Slot07c();
    virtual void Slot080();
    virtual void Slot084();
    virtual void Slot088();
    virtual void Slot08c();
    virtual void Slot090();
    virtual void Slot094();
    virtual void Slot098();
    virtual void Slot09c();
    virtual void Slot0a0();
    virtual void Slot0a4();
    virtual void Slot0a8();
    virtual void Slot0ac();
    virtual void Slot0b0();
    virtual void Slot0b4();
    virtual void Slot0b8();
    virtual void Slot0bc();
    virtual void Slot0c0();
    virtual void Slot0c4();
    virtual void Slot0c8();
    virtual void Slot0cc();
    virtual void Slot0d0();
    virtual void Slot0d4();
    virtual void Slot0d8();
    virtual void Slot0dc();
    virtual void Slot0e0();
    virtual void Slot0e4();
    virtual void Slot0e8();
    virtual void Slot0ec();
    virtual void Slot0f0();
    virtual void Slot0f4();
    virtual void Slot0f8();
    virtual bool IsNPC();
    virtual bool IsActor();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10c();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11c();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12c();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13c();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14c();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15c();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16c();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17c();
    virtual void Slot180();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Slot18c();
    virtual void Slot190();
    virtual void Slot194();
    virtual void Slot198();
    virtual void Slot19c();
    virtual void Slot1a0();
    virtual void Slot1a4();
    virtual void Slot1a8();
    virtual void Slot1ac();
    virtual void Slot1b0();
    virtual void Slot1b4();
    virtual void Slot1b8();
    virtual void Slot1bc();
    virtual void Slot1c0();
    virtual void Slot1c4();
    virtual void Slot1c8();
    virtual void Slot1cc();
    virtual SceneObject* GetNiNode();
    virtual void Slot1d4();
    virtual NiPoint3* GetBoundsMinimum(NiPoint3*);
    virtual NiPoint3* GetBoundsMaximum(NiPoint3*);
    virtual void Slot1e0();
    virtual void Slot1e4();
    virtual void Slot1e8();
    virtual void Slot1ec();
    virtual void Slot1f0();
    virtual NiPoint3* GetPos();
    bool TESObjectREFR_IsMarker();
    bool Actor_LineOfSight(int, VisibilityRef*, int, int, int);
    char* TESObjectREFR_GetFullName();
    void FUN_00931ed0(unsigned int*);
};
struct SphereBound
{
    // Raw coordinate storage retains the original trivial construction.
    float center[3];
    float radius;
    void BGSPrimitive_EvaluateValue_006240d0();
    void FUN_0098ddd0(NiPoint3*);
    void FUN_0063f790(float);
};
extern bool __cdecl NodeInFrustum(SceneObject*, CameraView*);
extern bool __cdecl IsBoundVisible(SphereBound*, CameraView*);
struct __declspec(align(16)) RayQuery
{
    __m128 from;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    void FUN_004a3c20();
    void bhkPickData_SetClosestCollector(void*);
    void bhkPickData_SetFrom(NiPoint3*);
    void bhkPickData_SetFilter(unsigned int);
    void bhkPickData_SetTo(NiPoint3*);
};
struct __declspec(align(16)) FUN_0062a190
{
    __m128 from;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    FUN_0062a190(int, VisibilityRef*);
    ~FUN_0062a190();
};
struct Filter
{
    unsigned int bits;
    void FUN_008c71b0(int);
    void CFilter_SetLayer(int);
    unsigned int CFilter_GetGroup();
    void CFilter_SetGroup(unsigned int);
};
struct World
{
    void* TES_Pick(RayQuery*);
};
extern World* g_TES;
extern VisibilityRef* __cdecl TESObjectREFR_FindReferenceFor3D(void*);
extern __declspec(thread) unsigned char visibilityTls[];
extern void __cdecl DebugLog(const char*, ...);
static const char str_01034eb4[] = "%s sees %s";
static const char str_01034ea4[] = "%s can't see %s";
// Determines whether reference can see target, using a camera raycast for the player or a visibility check for other actors, and stores the result in result.
// @fnv 0x0059c990
// src: XBOX_DEBUG_PDB 0x0059c990 (was EXE)
// pdb: Script::GetLOSConditionFunction | TESConditionFunctions.obj | debug, unique string literal, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: bInSight, pTarget, pAttacker, pcamnode, bpick, pp, pcam, temp, collector, fltr, icolFilter, pickRes, fzs, pmob, position, destPoint, fTargetHeight, i, phitref, phit
bool __cdecl Script_GetLOSConditionFunction(TESObjectREFR* reference, void* apParam1, void*, double& afReturnValue)
{
    afReturnValue = 0.0;
    if (reference)
    {
        VisibilityRef* actor = 0;
        if (reference && reference->IsActor())
            actor = reinterpret_cast<VisibilityRef*>(reference);
        VisibilityRef* other = static_cast<VisibilityRef*>(apParam1);
        bool visible = false;
        if (actor && other)
        {
            if (actor == reinterpret_cast<VisibilityRef*>(g_thePlayer))
            {
                bool inView = false;
                SceneObject* cameraNode = Main_GetWorldSceneGraph()->BSSceneGraph_GetCameraRoot();
                CameraView* camera = Main_GetWorldSceneGraph()->FUN_006629f0();
                SceneObject* scene = other->GetNiNode() ? other->GetNiNode()->GetSceneObject() : 0;
                if (scene && NodeInFrustum(scene, camera))
                {
                    inView = true;
                }
                else if (other->TESObjectREFR_IsMarker())
                {
                    SphereBound sphereBound;
                    sphereBound.BGSPrimitive_EvaluateValue_006240d0();
                    sphereBound.FUN_0098ddd0(other->GetPos());
                    sphereBound.FUN_0063f790(1.0f);
                    if (IsBoundVisible(&sphereBound, camera))
                        inView = true;
                }
                if (inView)
                {
                    Pos3 origin = *reinterpret_cast<Pos3*>(&cameraNode->GetTranslate_0043c490());
                    RayQuery rayQuery;
                    rayQuery.FUN_004a3c20();
                    VisibilityRef* targetActor = 0;
                    if (other && other->IsNPC())
                        targetActor = other;
                    FUN_0062a190 rayCollector(0x25, targetActor);
                    rayQuery.bhkPickData_SetClosestCollector(&rayCollector);
                    Pos3 destination = *reinterpret_cast<Pos3*>(other->GetPos());
                    rayQuery.bhkPickData_SetFrom(reinterpret_cast<NiPoint3*>(&origin));
                    unsigned int playerFilter;
                    reinterpret_cast<VisibilityRef*>(g_thePlayer)->FUN_00931ed0(&playerFilter);
                    Filter rayFilter;
                    rayFilter.FUN_008c71b0(0);
                    rayFilter.CFilter_SetLayer(0x25);
                    rayFilter.CFilter_SetGroup(reinterpret_cast<Filter*>(&playerFilter)->CFilter_GetGroup());
                    rayQuery.bhkPickData_SetFilter(rayFilter.bits);
                    float maxBounds[3];
                    float minBounds[3];
                    float height = other->GetBoundsMaximum(reinterpret_cast<NiPoint3*>(maxBounds))->z - other->GetBoundsMinimum(reinterpret_cast<NiPoint3*>(minBounds))->z;
                    float heights[3] = {height * 0.75 + destination.z, height * 0.5 + destination.z,
                                        height * 0.25 + destination.z};
                    for (int i = 0; i < 3; i++)
                    {
                        destination.z = heights[i];
                        rayQuery.bhkPickData_SetTo(reinterpret_cast<NiPoint3*>(&destination));
                        void* hit = g_TES->TES_Pick(&rayQuery);
                        VisibilityRef* hitRef = hit ? TESObjectREFR_FindReferenceFor3D(hit) : 0;
                        if (!hit || hitRef == other)
                        {
                            visible = true;
                            break;
                        }
                    }
                    if (visible)
                        afReturnValue = 1.0;
                    else
                        afReturnValue = actor->Actor_LineOfSight(0, other, 1, 0, 0);
                }
            }
            else
            {
                afReturnValue = actor->Actor_LineOfSight(0, other, 1, 0, 0);
            }
            if (visibilityTls[0x268])
            {
                if (afReturnValue != 0.0)
                    DebugLog(str_01034eb4, actor->TESObjectREFR_GetFullName(), other->TESObjectREFR_GetFullName());
                else
                    DebugLog(str_01034ea4, actor->TESObjectREFR_GetFullName(), other->TESObjectREFR_GetFullName());
            }
        }
    }
    return true;
}
}  // namespace fnv_0059c990

namespace s59f890 {

extern __declspec(thread) bool tls_bEchoConsole;

void Interface_PrintLine(const char* pcFormat, ...);

struct Form
{
    int unk00;
};

struct BoundObject : Form
{
};

struct FormList
{
    bool BSSimpleList_TESLevSpell_IsInList(Form* const& pkForm);
};

struct ListForm
{
    FormList* FUN_00500940();
};

struct Process
{
    BoundObject* ExtraDataList_GetLevCreaOriginalBase();
};


static const char s_szIsInListFormat[] = "IsInList >> %0.2f";

// Checks if the actor's bound object is in the given form list, writing 1.0 or 0.0 to pdResult and echoing the result to the console when enabled.
// @fnv 0x0059f890
// src: XBOX_PDB 0x0059f890
// pdb: Script::IsInListConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pformlist, pobj
bool Script_IsInListConditionFunction(Actor* apRefObject, ListForm* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    ListForm* pkList = apParam1;
    if (apRefObject && pkList)
    {
        BoundObject* pkObject = reinterpret_cast<Process*>(apRefObject->BSFile_GetDevice())->ExtraDataList_GetLevCreaOriginalBase();
        if (!pkObject)
            pkObject = reinterpret_cast<BoundObject*>(apRefObject->BGSSaveFormBuffer_GetForm());
        if (pkObject && pkList->FUN_00500940()->BSSimpleList_TESLevSpell_IsInList(pkObject))
            *afReturnValue = 1.0;
    }
    if (tls_bEchoConsole)
        Interface_PrintLine(s_szIsInListFormat, *afReturnValue);
    return true;
}

}


struct S981990
{
    bool IsFleeing_00981990();
};
struct ProcedureTarget
{
    unsigned int flags;
    int type;
    unsigned int GetFlags();
};


extern int* DAT_011a3ff0[];
extern __declspec(thread) bool bPrintConditionDebug;
void DebugLog(const char*, ...);
static const float targetTypeResults[4] = {45.0f, 21.0f, 0.0f, -1.0f};
static const float flagResults[7] = {45.0f, 48.0f, 8.0f, 10.0f, 7.0f, 46.0f, 4.0f};

// Maps the actor's current procedure code to a result value via a switch, adjusting for target type and flags when the procedure is 42.
// @fnv 0x005a1210
// src: XBOX_PDB 0x005a1210
// pdb: Script::GetCurrentAIProcedureConditionFunction | TESConditionFunctions.obj | retail, upstream name already matches, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, iprocIndex, pproc, eproc, iprocType, ppack, pcombatController, psandData, esandState, uiproc
bool __cdecl Script_GetCurrentAIProcedureConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    afReturnValue = 0.0;
    Actor* actor = 0;
    if (apRefObject && apRefObject->IsActor())
        actor = (Actor*)apRefObject;
    {
        TESPackage* package;
        {
            int procedureType;
            {
                int procedure;
                {
                    BaseProcess* process;
                    {
                        int procedureIndex;
                        if (actor && actor->GetCurrentProcess() && actor->MobileObject::GetCurrentPackage())
                        {
                            package = actor->MobileObject::GetCurrentPackage();
                            process = actor->GetCurrentProcess();
                            procedureType = package->GetProcedureType();
                            procedureIndex = static_cast<const BaseProcess*>(process)->GetPackageInfoValue();
                            procedure = DAT_011a3ff0[procedureType][procedureIndex];
                            if (package->GetPackType() == 18)
                            {
                                S981990* specialPackage = (S981990*)package;
                                if (specialPackage->IsFleeing_00981990())
                                    procedure = 10;
                            }
                            switch (procedure)
                            {
                            case 0:
                                afReturnValue = 0.0;
                                break;
                            case 2:
                                afReturnValue = 1.0;
                                break;
                            case 3:
                                afReturnValue = 2.0;
                                break;
                            case 13:
                                afReturnValue = 3.0;
                                break;
                            case 12:
                                afReturnValue = 4.0;
                                break;
                            case 16:
                                afReturnValue = 5.0;
                                break;
                            case 20:
                                afReturnValue = 6.0;
                                break;
                            case 1:
                                afReturnValue = 7.0;
                                break;
                            case 4:
                                afReturnValue = 8.0;
                                break;
                            case 18:
                                afReturnValue = 9.0;
                                break;
                            case 5:
                                afReturnValue = 10.0;
                                break;
                            case 6:
                                afReturnValue = 11.0;
                                break;
                            case 7:
                                afReturnValue = 12.0;
                                break;
                            case 9:
                                afReturnValue = 13.0;
                                break;
                            case 8:
                                afReturnValue = 14.0;
                                break;
                            case 15:
                                afReturnValue = 15.0;
                                break;
                            case 10:
                                afReturnValue = 16.0;
                                break;
                            case 54:
                                afReturnValue = 17.0;
                                break;
                            case 11:
                                afReturnValue = 18.0;
                                break;
                            case 14:
                                afReturnValue = 19.0;
                                break;
                            case 17:
                                afReturnValue = 20.0;
                                break;
                            case 22:
                                afReturnValue = 21.0;
                                break;
                            case 23:
                                afReturnValue = 22.0;
                                break;
                            case 24:
                                afReturnValue = 23.0;
                                break;
                            case 25:
                                afReturnValue = 24.0;
                                break;
                            case 27:
                                afReturnValue = 27.0;
                                break;
                            case 28:
                                afReturnValue = 28.0;
                                break;
                            case 29:
                                afReturnValue = 29.0;
                                break;
                            case 30:
                                afReturnValue = 30.0;
                                break;
                            case 31:
                                afReturnValue = 31.0;
                                break;
                            case 32:
                                afReturnValue = 32.0;
                                break;
                            case 33:
                                afReturnValue = 33.0;
                                break;
                            case 34:
                                afReturnValue = 34.0;
                                break;
                            case 35:
                                afReturnValue = 35.0;
                                break;
                            case 36:
                                afReturnValue = 36.0;
                                break;
                            case 37:
                                afReturnValue = 37.0;
                                break;
                            case 38:
                                afReturnValue = 38.0;
                                break;
                            case 39:
                                afReturnValue = 39.0;
                                break;
                            case 40:
                                afReturnValue = 40.0;
                                break;
                            case 44:
                                afReturnValue = 41.0;
                                break;
                            case 50:
                                afReturnValue = 42.0;
                                break;
                            case 49:
                                afReturnValue = 43.0;
                                break;
                            case 47:
                                afReturnValue = 44.0;
                                break;
                            case 42: {
                                ProcedureTarget* target = reinterpret_cast<ProcedureTarget*>(process->GetCurrentPackageData());
                                afReturnValue = 45.0;
                                if (target)
                                {
                                    int targetType = target->type;
                                    if (targetType == 3)
                                    {
                                        unsigned int flagIndex = target->GetFlags() + 1;
                                        if (flagIndex < 7)
                                            afReturnValue = flagResults[flagIndex];
                                    }
                                    else if (targetType >= 0 && (unsigned int)targetType < 4)
                                    {
                                        afReturnValue = targetTypeResults[targetType];
                                    }
                                }
                                break;
                            }
                            case 43:
                                afReturnValue = 46.0;
                                break;
                            case 41:
                                afReturnValue = 47.0;
                                break;
                            case 51:
                                afReturnValue = 49.0;
                                break;
                            case 52:
                                afReturnValue = 50.0;
                                break;
                            default:
                                afReturnValue = -1.0;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (bPrintConditionDebug)
        DebugLog("Procedure >> %0.2f", afReturnValue);
    return true;
}

namespace fnv_005a0b60 {
struct Sub
{
    int Index();
};

struct Obj
{
    int Pred();
    Sub* GetSub();
};

struct AudioTlsState
{
    char unk0000[0x268];
    unsigned char logEnabled;
};

extern __declspec(thread) AudioTlsState g_threadData;

void Log(const char* fmt, ...);

// Maps sel->GetSub()->Index() to a numeric value in out when the object checks pass, then logs out when enabled.
// @fnv 0x005a0b60
// src: XBOX_PDB 0x005a0b60
// pdb: Script::GetCurrentAIPackageConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_GetCurrentAIPackageConditionFunction(Obj* apRefObject, int apParam1, int apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    Obj* sel = 0;
    typedef unsigned char(__thiscall * VFn)(Obj*);
    if (apRefObject != 0 && ((VFn)((void**)(*(void**)apRefObject))[64])(apRefObject))
    {
        sel = apRefObject;
    }
    if (sel != 0)
    {
        if (sel->Pred() != 0)
        {
            if (sel->GetSub() != 0)
            {
                switch (sel->GetSub()->Index())
                {
                case 0:
                    *afReturnValue = 0.0;
                    break;
                case 1:
                    *afReturnValue = 1.0;
                    break;
                case 2:
                    *afReturnValue = 2.0;
                    break;
                case 3:
                    *afReturnValue = 3.0;
                    break;
                case 4:
                    *afReturnValue = 4.0;
                    break;
                case 18:
                    *afReturnValue = 5.0;
                    break;
                case 28:
                    *afReturnValue = 6.0;
                    break;
                case 20:
                    *afReturnValue = 7.0;
                    break;
                case 21:
                    *afReturnValue = 8.0;
                    break;
                case 24:
                    *afReturnValue = 9.0;
                    break;
                case 22:
                    *afReturnValue = 10.0;
                    break;
                case 23:
                    *afReturnValue = 11.0;
                    break;
                case 25:
                    *afReturnValue = 12.0;
                    break;
                case 5:
                    *afReturnValue = 13.0;
                    break;
                case 6:
                    *afReturnValue = 14.0;
                    break;
                case 7:
                    *afReturnValue = 15.0;
                    break;
                case 8:
                    *afReturnValue = 16.0;
                    break;
                case 9:
                    *afReturnValue = 17.0;
                    break;
                case 10:
                    *afReturnValue = 18.0;
                    break;
                case 11:
                    *afReturnValue = 19.0;
                    break;
                case 19:
                    *afReturnValue = 20.0;
                    break;
                case 26:
                    *afReturnValue = 21.0;
                    break;
                case 27:
                    *afReturnValue = 24.0;
                    break;
                case 29:
                    *afReturnValue = 28.0;
                    break;
                case 30:
                    *afReturnValue = 29.0;
                    break;
                case 31:
                    *afReturnValue = 32.0;
                    break;
                case 16:
                    *afReturnValue = 33.0;
                    break;
                case 15:
                    *afReturnValue = 34.0;
                    break;
                case 14:
                    *afReturnValue = 35.0;
                    break;
                case 12:
                    *afReturnValue = 36.0;
                    break;
                case 13:
                    *afReturnValue = 37.0;
                    break;
                default:
                    *afReturnValue = -1.0;
                    break;
                }
            }
        }
    }
    if (g_threadData.logEnabled)
    {
        Log("Current Process >> %0.2f", *afReturnValue);
    }
    return true;
}
}  // namespace fnv_005a0b60

void __cdecl DebugLog(char const*, ...);
int __fastcall _FNV_GetFormType(TESForm*);
extern __declspec(thread) bool bPrintConditionDebug;
struct GetInFactionCache_0059f630
{
    static int DAT_011cab00;
    static int DAT_011cab04;
    static float DAT_011cab08;
};
// Checks if apRefObject is in the faction apParam1, using a static cache to avoid repeated HasFaction calls, and writes the result to afReturnValue.
// @fnv 0x0059f630
// src: XBOX_PDB 0x0059f630
// pdb: Script::GetInFactionConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pfac, pact
bool Script_GetInFactionConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    TESForm* pfac = 0;
    if (apParam1 && _FNV_GetFormType((TESForm*)apParam1) == 8)
        pfac = (TESForm*)apParam1;
    if ((int)apRefObject == GetInFactionCache_0059f630::DAT_011cab04 &&
        (int)pfac == GetInFactionCache_0059f630::DAT_011cab00)
    {
        *afReturnValue = GetInFactionCache_0059f630::DAT_011cab08;
    }
    else
    {
        Actor* pact = 0;
        if (apRefObject && apRefObject->IsActor())
            pact = (Actor*)apRefObject;
        if (!pact)
            return true;
        if (pact->HasFaction(pfac))
            *afReturnValue = 1.0;
        GetInFactionCache_0059f630::DAT_011cab04 = (int)apRefObject;
        GetInFactionCache_0059f630::DAT_011cab00 = (int)pfac;
        GetInFactionCache_0059f630::DAT_011cab08 = *afReturnValue;
    }
    if (bPrintConditionDebug)
        DebugLog("GetInFaction >> %0.2f", *afReturnValue);
    return true;
}

static bool __cdecl InFactionConditionForPlayerCallee(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    return false;
}

// @fnv 0x0059f790
// src: EXE 0x0059f790
// pdb: Script::GetPCInFactionConditionFunction | TESConditionFunctions.obj | debug, object-file gap fill, medium
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
bool __cdecl Cmd_GetPCInFaction_Eval(TESObjectREFR* reference, void* arg1, void* arg2, double& result)
{
    return InFactionConditionForPlayerCallee((TESObjectREFR*)g_thePlayer, arg1, arg2, result);
}

class ActorBarterGoldEntry5A : public Actor
{
  public:
    unsigned int Actor_GetBarterGoldBase();
};

extern void __cdecl _DebugLog(const char* format, ...);
extern int __tls_index;

static __declspec(thread) unsigned char tlsBuffer[0x269];

// Stores FUN_00884320() in afReturnValue for an actor and logs the value when tlsBuffer[0x268] is set.
// @fnv 0x005a2ba0
// src: XBOX_PDB 0x005a2ba0
// pdb: Script::GetBarterGoldConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor
bool Script_GetBarterGoldConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double& afReturnValue)
{
    Actor* pactor = 0;

    if (apRefObject)
    {
        if (apRefObject->IsActor())
        {
            pactor = reinterpret_cast<Actor*>(apRefObject);
        }
    }

    if (pactor)
    {
        afReturnValue = reinterpret_cast<ActorBarterGoldEntry5A*>(pactor)->Actor_GetBarterGoldBase();

        if (tlsBuffer[0x268])
        {
            _DebugLog("%s  has %d barter gold currently", pactor,
                      reinterpret_cast<ActorBarterGoldEntry5A*>(pactor)->Actor_GetBarterGoldBase());
        }
    }

    return true;
}

struct TESFormList;


// Voice lookup is not yet declared by BGSTalkingActivator.
struct ConditionTalkingActivator : BGSTalkingActivator
{
    BGSVoiceType* FUN_009185e0();
};
struct VoiceCondition59f450Thread
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00c;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01c;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02c;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03c;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04c;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05c;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06c;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07c;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08c;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09c;
    unsigned int unk0a0;
    unsigned int unk0a4;
    unsigned int unk0a8;
    unsigned int unk0ac;
    unsigned int unk0b0;
    unsigned int unk0b4;
    unsigned int unk0b8;
    unsigned int unk0bc;
    unsigned int unk0c0;
    unsigned int unk0c4;
    unsigned int unk0c8;
    unsigned int unk0cc;
    unsigned int unk0d0;
    unsigned int unk0d4;
    unsigned int unk0d8;
    unsigned int unk0dc;
    unsigned int unk0e0;
    unsigned int unk0e4;
    unsigned int unk0e8;
    unsigned int unk0ec;
    unsigned int unk0f0;
    unsigned int unk0f4;
    unsigned int unk0f8;
    unsigned int unk0fc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24c;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25c;
    unsigned int unk260;
    unsigned int unk264;
    bool bLog;
};
extern __declspec(thread) VoiceCondition59f450Thread voiceCondition59f450Thread;

// Compares the selected voice type with apParam1 and stores the reference and voice type in two globals for reuse.
// @fnv 0x0059f450
// src: XBOX_PDB 0x0059f450
// pdb: Script::GetIsVoiceTypeConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pcompvoice, pab, pta
bool __cdecl Script_GetIsVoiceTypeConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    if (apRefObject)
    {
        BGSVoiceType* pcompvoice = 0;
        if (apRefObject == reinterpret_cast<TESObjectREFR*>(::fnv_005a38e0::DAT_011cab18))
        {
            pcompvoice = reinterpret_cast<BGSVoiceType*>(::fnv_005a38e0::DAT_011cab14);
        }
        else
        {
            switch (::_FNV_GetFormType(reinterpret_cast< ::TESForm*>(apRefObject->GetObjectReference())))
            {
            case 0x2a:
            case 0x2b: {
                TESActorBase* pab =
                    reinterpret_cast<TESActorBase*>(apRefObject->GetObjectReference());
                // The original actor-base component starts at 0x30; TESBoundObject
                // currently carries extra trailing padding in the shared hierarchy.
                pcompvoice = reinterpret_cast<const TESActorBaseData*>(
                    reinterpret_cast<const char*>(pab) + 0x30)->GetVoiceType();
            }
            break;
            case 0x16: {
                ConditionTalkingActivator* pta =
                    reinterpret_cast<ConditionTalkingActivator*>(apRefObject->GetObjectReference());
                pcompvoice = pta->FUN_009185e0();
            }
            break;
            }
            ::fnv_005a38e0::DAT_011cab18 = reinterpret_cast<int>(apRefObject);
            ::fnv_005a38e0::DAT_011cab14 = reinterpret_cast<int>(pcompvoice);
        }
        if (pcompvoice == apParam1)
            *afReturnValue = 1.0;
    }
    if (voiceCondition59f450Thread.bLog)
        ::DebugLog("GetIsVoiceType >> %0.2f", *afReturnValue);
    return true;
}


extern __declspec(thread) bool bPrintConditionDebug;

struct P01Proc
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual int StopIdleAnimation();
};
// Returns 1.0 if the actor's process reports an idle-animation stop state of 3 or 4, otherwise 0.0.
// @fnv 0x005a08c0
// src: XBOX_PDB 0x005a08c0
// pdb: Script::GetKnockedStateConditionFunction | TESConditionFunctions.obj | retail, string-set bridge, high
// pdb params: apRefObject, apParam1, apParam2, afReturnValue
// pdb locals: pactor, pprocess
bool Script_GetKnockedStateConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, double* afReturnValue)
{
    *afReturnValue = 0.0;
    Actor* pactor = 0;
    if (apRefObject && apRefObject->IsActor())
        pactor = (Actor*)apRefObject;
    if (pactor)
    {
        MiddleHighProcess* pprocess = dynamic_cast<MiddleHighProcess*>((BaseProcess*)((TES*)pactor)->GetLogDate());
        if (pprocess)
        {
            switch (((P01Proc*)pprocess)->StopIdleAnimation())
            {
            case 0:
            case 5:
            case 6:
                *afReturnValue = 0.0;
                break;
            case 3:
            case 4:
                *afReturnValue = 1.0;
                break;
            }
        }
    }
    if (bPrintConditionDebug)
        DebugLog("Get Knocked State >> %0.2f", *afReturnValue);
    return true;
}
