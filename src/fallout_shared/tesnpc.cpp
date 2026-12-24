#include "../../include/SettingT.h"
// fallout_shared/tesnpc.cpp: TESNPC, ActorValue, TESActorBaseData, FR2MatrixVTCData and more (114 functions)

// Shared geometry and pointer dependencies use their checked layouts.
#include "../../include/NiPointer.h"
// include/TESFile.h needs the Windows types before layout_support.h stubs them.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../include/BGSDefaultObjectManager.h"
#include "../../include/BGSSaveFormBuffer.h"
#include "../../include/DialoguePackage.h"
#include "../../include/GameSettingCollection.h"
#include "../../include/NP.h"
#include "../../include/NiNode.h"
#include "../../include/NiUpdateData.h"
#include "../../include/TESForm.h"
#include "../../include/TESPackage.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiSkinInstance.h"
#include "../../include/NiTriBasedGeom.h"
#include "../../include/TESObject.h"
#include "../../include/BGSDestructibleObjectForm.h"
#include "../../include/BGSHeadPart.h"
#include "../../include/BGSSaveLoadGame.h"
#include "../../include/BGSLoadFormBuffer.h"
#include "../../include/BSFaceGenAnimationData.h"
#include "../../include/BSFaceGenManager.h"
#include "../../include/BSFaceGenNiNode.h"
#include "../../include/CombatController.h"
#include "../../include/ExtraDismemberedLimbs.h"
#include "../../include/NiControllerManager.h"
#include "../../include/TESAttributes.h"
#include "../../include/TESBipedModelForm.h"
#include "../../include/TESBoundObject.h"
#include "../../include/TESClass.h"
#include "../../include/TESHair.h"
#include "../../include/TESHealthForm.h"
#include "../../include/TESModel.h"
#include "../../include/TESObjectARMO.h"
#include "../../include/TESObjectWEAP.h"
#include "../../include/TESObjectREFR.h"
#include "../../include/TESScriptableForm.h"
#include "../../include/TESActorBaseData.h"
#include "../../include/TESActorBase.h"
#include "../../include/TESNPC.h"
#include "../../include/TESRace.h"
#include "../../include/TESRaceForm.h"
#include "../../include/DialogueItem.h"
#include "../../include/InventoryChanges.h"
#include "../../include/InventoryStackRecord.h"
#include "../../include/TESSaveLoadGame.h"
#include "../../include/FormChangeMask.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiMatrix3.h"

// Unit-specific call-site declarations follow; every game class with a shared header comes from include/.

#include "../../include/ENUM_FORM_ID.h"
#include "../../include/BaseFormComponent.h"
#include "../../include/BaseProcess.h"
#include "../../include/ActorValueOwner.h"
#include "../../include/AutoMemContext.h"
#include "../../include/SETTING_VALUE.h"
#include "../../include/BSAudio.h"
#include "../../include/TESFile.h"
class TESFullName;
class TESFullNameLoader
{
  public:
    static void LoadFullNameChunk(TESFullName* apName, TESFile* apFile);
};
class QuestDialogueInfo;
class TESTopic;
class ExtraDataList;
class TESDialoguePackage;
#include "../../include/ActorValue.h"
namespace ActorValue {
Index GetActorValueForSectionIndex(Section, unsigned char);
bool GetFlag(Index, unsigned int);
bool IsSkill(Index);
}

#include "../../include/NiPoint3.h"
class InventoryStackRecord;
class ActorAnimData;
class NiDefaultAVObjectPalette;
class NiAVObject;
class TESEyes;
class TESCombatStyle;
class BipedAnim;
class BaseProcess;
class PlayerQuestData;
#include "../../include/SEX.h"
#include "../../include/ActorBaseAttributes.h"
#include "../../include/ActorSkillData.h"
#include "../../include/BGSBipedModelList.h"
#include "../../include/BGSListForm.h"
#include "../../include/BGSTouchSpellForm.h"
#include "../../include/ExtraDataList.h"
#include "../../include/MagicCaster.h"
#include "../../include/TESAIForm.h"
#include "../../include/TESAnimation.h"
#include "../../include/TESCombatStyle.h"
#include "../../include/TESContainer.h"
#include "../../include/TESEyes.h"
#include "../../include/TESFullName.h"
#include "../../include/TESSpellList.h"
#include "../../include/TESTopic.h"
#include "../../include/Actor.h"
#include "../../include/PlayerCharacter.h"
#include "../../include/bhkRagdollController.h"
class TESDialoguePackage;
class TESDialoguePackage : public TESPackage
{
};
// pdb: class Calendar, size 0x1c (here 0x1), 7 members
class Calendar
{
  public:
    unsigned char GetDayOfMonth();
    float GetGameTime();
};
extern Calendar g_calendar;
class SettingActivationText
{
  public:
    const char* IsContentAvailable();
};
extern SettingActivationText DAT_011d210c, DAT_011d2538, DAT_011d2394, DAT_011cf594;
class ActivationMenuState
{
  public:
    void SetEquipmentState(int, int);
};
extern ActivationMenuState DAT_011f2250;
BSAudio* GetAudioSystem();
extern PlayerCharacter* g_thePlayer;
bool CompanionWheelMenu_GetShouldCompanionWheelOpen(Actor*);
void OpenDialogueMenu(int, TESObjectREFR*, TESTopic*, void*, int, bool);
bool ShowMessage(const char*, int, const char*, const char*, float, bool);
int Interface_GetMenuModeType();
extern "C" int sprintf(char*, const char*, ...);
// pdb: class ContainerItemExtra, size 0xc, 5 members
class ContainerItemExtra
{
  public:
    TESForm* m_pForm;
    int m_cRank;
    float m_fHealth;
    ContainerItemExtra();
    bool Load(TESFile*);
};
struct InventoryItemEntry
{
    int iCount;
    TESForm* pForm;
    ContainerItemExtra* pExtra;
    void TwoValues_Endian();
};
struct ContainerItem
{
    int iCount;
    unsigned int iFormID;
    void TwoValues_Endian();
};
extern InventoryItemEntry* DAT_011cb7d8;
struct PackedRecordData
{
    unsigned char m_ucField00, m_ucField01, m_ucField02, m_ucField03;
    unsigned char m_ucField04;
    unsigned int m_uiField08;
    unsigned char m_ucField0C, m_ucField0D, m_ucField0E;
    bool m_bField0F;
    unsigned int m_uiField10;
    void SwapEndianFields();
};
struct FactionReaction
{
    TESFaction* pFaction;
    char m_ucRank;
    void Endian();
};

struct FaceGenCoordinateValue
{
    float* value;
    unsigned int offset;
    const float* NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
};
class FaceGenCoordinateBasis
{
  public:
    FaceGenCoordinateValue ForwardCall_0060b370(unsigned int, unsigned int);
};
class NiTexture;
class FaceGenUndo;
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 197
typedef char TESNPC_unit_actorbase_size_check[(sizeof(TESActorBase) == 0x10c) ? 1 : -1];
#endif
#line 198
typedef char TESNPC_unit_class_offset_check[(offsetof(TESNPC, m_pClass) == 0x130) ? 1 : -1];
typedef char TESNPC_unit_hair_offset_check[(offsetof(TESNPC, m_pHair) == 0x1b8) ? 1 : -1];
typedef char TESNPC_unit_weight_offset_check[(offsetof(TESNPC, fWeight) == 0x1f8) ? 1 : -1];
class TESFileChunkData16 : public TESFile
{
  public:
    bool GetChunkData(unsigned short*);
};
class TESFileFormVersion : public TESFile
{
  public:
    unsigned short GetFormVersion();
};
// The shared TESFile declaration lacks these methods, so use a private extension.
class TESNPCFileAccess : public TESFileFormVersion
{
  public:
    unsigned int GetOffset();
    const char* GetFilename();
};

extern "C" void* __cdecl _alloca(size_t);
extern "C" void* __cdecl memset(void*, int, size_t);
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);
void __cdecl operator delete[](void*);
template <int N> struct EndianSizeTag
{
};
void BSEndian(float*, EndianSizeTag<4>);
void BSEndian(unsigned short*, EndianSizeTag<2>);
TESForm* GetFormByID(unsigned int);
int Warning(const char*, ...);


bool Actor_AreReferencedValuesEqual(BGSHeadPart*&, BGSHeadPart*&);
extern unsigned char DAT_011a9448;
extern "C" const NiPoint3 NiPoint3_ZERO;
class ActorAnimData
{
  public:
    class NiControllerManager* GetControllerManager_00496940();
};
struct BIPED_OBJECT_DATA
{
    TESBoundObject* pObject;
    void* pItem;
    NiAVObject* p3D;
    NiNode* pBone;
};
#include "../../include/BIPED_BONE.h"
// pdb: class BipedAnim, size 0x2b4, 6 members
class BipedAnim
{
  public:
    BipedAnim(TESObjectREFR*, bool);
    void SetBipedWeapon(TESObjectWEAP*, unsigned char);
    unsigned char root[0x2b4]; // src: XBOX_RETAIL_PDB +0x0 (old: bipedData)
    NiNode* GetBoneNode(BIPED_BONE);
    BIPED_OBJECT_DATA* BipedAnim_QBufferedObjects();
    void UpdateRaceSex(TESRace*, SEX);
};
void AddObjectToPalette(NiNode*, NiDefaultAVObjectPalette*);
void BSFaceGenAnimationData_GetTrackEyeXYMinMax(float*, float*);
void ClampMinMaxFromSetting(float*, float*);
void BSFaceGenAnimationData_GetTrackDeadZoneXYMinMax(float*, float*);
void GetEyeAngleLimits(float*, float*);

extern BGSSaveLoadGame* g_BGSSaveLoadGame;
extern SettingT_GameSettingCollection_ DAT_011d0e7c, DAT_011cd6c0;
class GameSettingCollection;
using ::SettingT;
extern SettingT<GameSettingCollection> originalRuntimeFloatSetting327;
int TruncateFloatToInt(float);
double FloatFloor(float);
int ComputeIntelligenceResult(int, bool);
void GetSkillAttributeAndBase(ActorValue::Index, int*, float*);
class AIFormulas
{
  public:
    static float CalculateSkillValue(float, float, float);
};
struct NPCDefaultSelection
{
    bool useClassDefaults;
    bool isPlayer;
};
struct DismembermentPart
{
    bool bIsBody, bDismembered;
};
bool FUN_004abfa0();
extern BSSimpleList<TESNPC*> DAT_011cb764;
TESCombatStyle* TESCombatStyle_GetDefaultCombatStyle();
class SceneObjectLookup
{
  public:
    static NiAVObject* GetObjectByName(NiNode*, const char*);
};
const char* TESRace_GetHeadPartNodeName(bool);
extern TESSaveLoadGame* g_TESSaveLoadGame;
extern "C" void* __cdecl memcpy(void*, const void*, size_t);
extern const char* DAT_01188b98[];


#include "../../include/FurnitureMark.h"
#include "../../include/GO.h"
#include "../../include/TES.h"

// @fnv 0x00601170
// pdb: TESNPC::TESNPC | TESNPC.obj | retail, upstream name already matches, high
TESNPC::TESNPC() : m_pkPrimaryFaceGenNode(0), m_pkSecondaryFaceGenNode(0), m_pkFaceGenTexture(0), undoStates(0, true)
{
    SetFormType(ENUM_FORM_ID_NPC__ID);
    ResetFormData();
    TESAIForm::TESAIForm_SetResponsibility(50, false);
    TESAIForm::TESAIForm_SetAggression(0, false);
    TESAIForm::TESAIForm_SetConfidence(2, false);
    TESAIForm::TESAIForm_SetEnergy(50, false);
    m_ulTopicFlags = 0;
}

// @fnv 0x00601570
// pdb: TESNPC::InitializeData | TESNPC.obj | retail, vtable slot, high
// pdb locals: etype, esymm, iskill
void TESNPC::ResetFormData()
{
    fWeight = 0.0f;
    m_fGlyphExtent = 0.0f;
    m_pHair = 0;
    m_fHairLength = 0.0f;
    m_pEyes = 0;
    if (!g_TESSaveLoadGame->GetLoading())
    {
        m_pkPrimaryFaceGenNode = m_pkSecondaryFaceGenNode = 0;
        m_pkFaceGenTexture = 0;
    }
    m_usLastRace = 255;
    m_pClass = 0;
    m_pCombatStyle = 0;
    iHairColor = 0x19324b;
    m_pOffsetFaceCoordinates = 0;
    BSFaceGenManager::CopyFaceGenCoordinates(
        reinterpret_cast<FaceGenMatrix<float>(*)[2]>(BSFaceGenManager::GetFaceGenCoordinates()), GetOffsetFaceCoord(),
        0, 0);
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c < 2; ++c)
            if (m_kFaceGenCoordinates[r][c].NiAVObject_GetParent())
                m_kFaceGenCoordinates[r][c].FillMemory_0060b3b0();
    for (int i = 0; i < 14; ++i)
    {
        data.skills[i] = 5;
        data.skillOffsets[i] = 0;
    }
    m_eImpactMaterial = 6;
    m_pAssignedRace = 0;
    m_pTemplateNPC = 0;
    TESActorBaseData::UpdateFlagBit(1, false);
    TESHealthForm::SetFormHealth(50);
}

// @fnv 0x00601750
// pdb: TESNPC::ClearData | TESNPC.obj | retail, upstream name already matches, high
void TESNPC::ClearData()
{
    if (!g_TESSaveLoadGame->GetLoading())
    {
        m_pkSecondaryFaceGenNode = m_pkPrimaryFaceGenNode = 0;
        m_pkFaceGenTexture = 0;
    }
    m_usLastRace = 255;
    m_kHeadPartList.RemoveAll();
    delete[] m_pOffsetFaceCoordinates;
    m_pOffsetFaceCoordinates = 0;
}

// @fnv 0x00602190
// pdb: TESNPC::Load | TESNPC.obj | retail, string-set bridge, high
// pdb params: apFile
// pdb locals: pfloats, skipnext, chunkid, goodchunk, bfacewarned, formid, esymm, etype, pMessage, tempint, cfile, stempval, kAIData, temp, itempint, idatasize, isize, imemsize, i, iid, ppart, phair, flen, peyes ...
bool TESNPC::Load(TESFile* file)
{
    unsigned char formType = file->GetTESForm();
    if (formType != 42)
        return false;
    m_ulTopicFlags = static_cast<TESNPCFileAccess*>(file)->GetOffset();
    LoadRecordHeader(file);
    SetInitializationState(false);
    bool validRecord;
    bool bTextureWarning = false;
    while (int chunk = file->GetChunkID())
    {
        bool chunkAdvanced;
        {
            struct FaceCoordReadCursor
            {
                int column, row;
                float* values;
            } cursor;
            cursor.row = -1;
            cursor.column = -1;
            validRecord = true;
            chunkAdvanced = false;
            switch (chunk)
            {
            case 'DIDE': {
                char* editorID = static_cast<char*>(_alloca(file->GetChunkSize()));
                file->GetChunkData(editorID, 512);
                SetEditorID_AtRuntime(editorID);
                break;
            }
            case 'DNBO':
                readOBNDSubRecord(file);
                break;
            case 'LLUF':
                TESFullNameLoader::LoadFullNameChunk(static_cast<TESFullName*>(this), file);
                break;
            case 'LDOM':
            case 'TDOM':
                TESModel::LoadModelData(static_cast<TESModel*>(this), file);
                break;
            case 'IRCS': {
                unsigned int scriptID = 0;
                file->GetChunkData(&scriptID);
                TESScriptableForm::Initialize(scriptID);
                TESScriptableForm::InitItem(this);
                break;
            }
            case 'OTNC':
            case 'DEOC':
                switch (file->GetChunkID())
                {
                case 'OTNC': {
                    ContainerItem item;
                    memset(&item, 0, 8);
                    file->GetChunkData(&item, 8);
                    if (file->IsEndianConversionRequired())
                        item.TwoValues_Endian();
                    DAT_011cb7d8 = TESContainer::AddContainerObject(&item);
                    break;
                }
                case 'DEOC':
                    if (DAT_011cb7d8)
                    {
                        DAT_011cb7d8->pExtra = new ContainerItemExtra;
                        DAT_011cb7d8->pExtra->Load(file);
                        DAT_011cb7d8 = 0;
                    }
                    break;
                }
                break;
            case 'OLPS': {
                unsigned int spell = 0;
                file->GetChunkData(&spell);
                TESSpellList::TESSpellList_AddSpell_0048d290(spell);
                break;
            }
            case 'MTIE': {
                unsigned int spell = 0;
                file->GetChunkData(&spell);
                BGSTouchSpellForm::Initialize(spell);
                break;
            }
            case 'TMAE': {
                unsigned short value = 0;
                static_cast<TESFileChunkData16*>(file)->GetChunkData(&value);
                BGSTouchSpellForm::FUN_00483170(value);
                break;
            }
            case 'TDIA': {
                PackedRecordData ai;
                memset(&ai, 0, 20);
                file->GetChunkData(&ai, 20);
                if (file->IsEndianConversionRequired())
                    ai.SwapEndianFields();
                if (static_cast<TESFileFormVersion*>(file)->GetFormVersion() < 4 && ai.m_ucField00 > 1)
                    ++ai.m_ucField00;
                if (static_cast<TESFileFormVersion*>(file)->GetFormVersion() < 6)
                    switch (ai.m_ucField00)
                    {
                    case 0:
                        ai.m_ucField0E = 0;
                        break;
                    case 1:
                        ai.m_ucField00 = 0;
                        ai.m_ucField0E = 1;
                        break;
                    case 2:
                        ai.m_ucField00 = 1;
                        ai.m_ucField0E = 1;
                        break;
                    case 3:
                        ai.m_ucField00 = 1;
                        ai.m_ucField0E = 2;
                        break;
                    case 4:
                        ai.m_ucField00 = 2;
                        ai.m_ucField0E = 2;
                        break;
                    case 5:
                        ai.m_ucField00 = 3;
                        ai.m_ucField0E = 0;
                        break;
                    }
                if (static_cast<TESFileFormVersion*>(file)->GetFormVersion() < 7)
                    ai.m_ucField01 = 4 - ai.m_ucField01;
                TESAIForm::FUN_0047f0b0(&ai);
                break;
            }
            case 'DIKP': {
                unsigned int package = 0;
                file->GetChunkData(&package);
                TESAIForm::TESAIForm_AddPackage(package);
                break;
            }
            case 'MANS': {
                FactionReaction rank;
                memset(&rank, 0, 8);
                file->GetChunkData(&rank, 8);
                if (file->IsEndianConversionRequired())
                    rank.Endian();
                SetFactionRank(rank.pFaction, rank.m_ucRank);
                break;
            }
            case 'MANI': {
                unsigned int deathItem = 0;
                file->GetChunkData(&deathItem);
                pDeathItem = reinterpret_cast<TESLevItem*>(deathItem);
                break;
            }
            case 'KCTV': {
                unsigned int voice;
                file->GetChunkData(&voice);
                pVoiceType = reinterpret_cast<BGSVoiceType*>(voice);
                break;
            }
            case 'TLPT': {
                unsigned int templateID;
                file->GetChunkData(&templateID);
                pTemplateForm = reinterpret_cast<TESForm*>(templateID);
                break;
            }
            case 'SBCA':
                file->GetChunkData(&actorData, 24);
                if (file->IsEndianConversionRequired())
                    actorData.ACTOR_BASE_DATA_Endian();
                if (static_cast<TESFileFormVersion*>(file)->GetFormVersion() < 8)
                    actorData.m_usField16 = 0;
                actorData.m_usField06 = 0;
                break;
            case 'MANR': {
                unsigned int race = 0;
                file->GetChunkData(&race);
                TESRaceForm::Initialize(race);
                break;
            }
            case 'ZFFK':
                TESAnimation::BaseFormRecord(static_cast<TESAnimation*>(this), file);
                break;
            case 'TSED':
            case 'DTSD':
                BGSDestructibleObjectForm::LoadDestructibleData(static_cast<BGSDestructibleObjectForm*>(this), file);
                break;
            case 'ATAD': {
                unsigned int added = file->GetChunkSize() - GetDataSizeAdjustment();
                if (added)
                {
                    if (added != 28 && added * 2 != 28)
                        Warning("NPC '%s' (%08X) has invalid data format.", GetName(), GetFormID());
                    ReadTypedData(file, &data, (unsigned short)added);
                }
                else
                    ReadTypedData(file, 0, 0);
                break;
            }
            case 'MAND':
                file->GetChunkData(&data, 28);
                break;
            case 'SGGF':
                if (cursor.row == -1)
                {
                    cursor.row = 0;
                    cursor.column = 0;
                }
            case 'AGGF':
                if (cursor.row == -1)
                {
                    cursor.row = 0;
                    cursor.column = 1;
                }
            case 'STGF': {
                if (cursor.row == -1)
                {
                    cursor.row = 1;
                    cursor.column = 0;
                }
                struct FaceCoordReadCounts
                {
                    unsigned int floatCount, byteCount;
                } counts;
                counts.byteCount = file->GetChunkSize();
                counts.floatCount = counts.byteCount >> 2;
                m_kFaceGenCoordinates[cursor.row][cursor.column].SetDimensions(counts.floatCount, 1);
                cursor.values = static_cast<float*>(_alloca(counts.byteCount));
                memset(cursor.values, 0, counts.byteCount);
                file->GetChunkData(cursor.values, counts.byteCount);
                for (unsigned int index = 0; index < counts.floatCount; ++index)
                {
                    if (file->IsEndianConversionRequired())
                        BSEndian(&cursor.values[index], EndianSizeTag<4>());
                    *const_cast<float*>(
                        reinterpret_cast<FaceGenCoordinateBasis*>(&m_kFaceGenCoordinates[cursor.row][cursor.column])->ForwardCall_0060b370(index, 0).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt()) =
                        cursor.values[index];
                }
                break;
            }
            case 'MANP': {
                struct FormResolution
                {
                    unsigned int formID;
                    BGSHeadPart* part;
                } resolved;
                file->GetChunkData(&resolved.formID);
                RemapFormIDForFile(resolved.formID, file);
                resolved.part = dynamic_cast<BGSHeadPart*>(TESForm::GetFormByID(resolved.formID));
                if (resolved.part)
                    InterfaceManager_GetVATSEffect()->AddHead(resolved.part);
                else
                    Warning("MASTERFILE: Could not find headpart (%08X) on NPC '%s' (%08X).", resolved.formID,
                            GetName(), GetFormID());
                break;
            }
            case 'MANH': {
                struct FormResolution
                {
                    unsigned int formID;
                    TESHair* hair;
                } resolved;
                file->GetChunkData(&resolved.formID);
                RemapFormIDForFile(resolved.formID, file);
                resolved.hair = dynamic_cast<TESHair*>(TESForm::GetFormByID(resolved.formID));
                if (resolved.hair)
                    SetHair(resolved.hair);
                else
                    Warning("MASTERFILE: Could not find hair (%08X) on NPC '%s' (%08X).", resolved.formID, GetName(),
                            GetFormID());
                break;
            }
            case 'MANL': {
                float length;
                file->GetChunkData(reinterpret_cast<unsigned int*>(&length));
                if (length < 0.0)
                    length = 0.0f;
                if (length > 1.0)
                    length = 1.0f;
                SetHairLength(length);
                break;
            }
            case 'MANE': {
                struct FormResolution
                {
                    unsigned int formID;
                    TESEyes* eyes;
                } resolved;
                file->GetChunkData(&resolved.formID);
                RemapFormIDForFile(resolved.formID, file);
                resolved.eyes = dynamic_cast<TESEyes*>(TESForm::GetFormByID(resolved.formID));
                if (resolved.eyes)
                    SetEyes(resolved.eyes);
                else
                    Warning("MASTERFILE: Could not find eyes (%08X) on NPC '%s' (%08X).", resolved.formID, GetName(),
                            GetFormID());
                break;
            }
            case 'RLCH':
            case '9MAN':
                file->GetChunkData(&iHairColor);
                break;
            case 'MANC': {
                unsigned int classID = 0;
                file->GetChunkData(&classID);
                m_pClass = reinterpret_cast<TESClass*>(classID);
                break;
            }
            case 'MANZ': {
                unsigned int combatStyle;
                file->GetChunkData(&combatStyle);
                SetCombatStyle(reinterpret_cast<TESCombatStyle*>(combatStyle));
                break;
            }
            case 'MANF':
                if (file->GetChunkSize() >= 2)
                {
                    static_cast<TESFileChunkData16*>(file)->GetChunkData(&m_usLastRace);
                    if (file->IsEndianConversionRequired())
                        BSEndian(&m_usLastRace, EndianSizeTag<2>());
                }
                break;
            case '0MAN':
            case '1MAN':
            case '2MAN':
            case '3MAN':
                if (!bTextureWarning)
                {
                    Warning("MASTERFILE: Found face texture for NPC '%s' (%08X) in file '%s'", GetName(), GetFormID(),
                            static_cast<TESNPCFileAccess*>(file)->GetFilename());
                    bTextureWarning = true;
                }
                break;
            case '4MAN': {
                unsigned int race;
                file->GetChunkData(&race);
                m_eImpactMaterial = (int)race;
                break;
            }
            case '6MAN':
                file->GetChunkData(reinterpret_cast<unsigned int*>(&m_fGlyphExtent));
                break;
            case '7MAN':
                file->GetChunkData(reinterpret_cast<unsigned int*>(&fWeight));
                break;
            default:
                break;
            }
            if (!validRecord)
                break;
            if (!chunkAdvanced && !file->NextChunk())
                break;
        }
    }
    if (GetFormID() == 7 && g_thePlayer && !g_thePlayer->GetObjectReference())
        g_thePlayer->ClearReferenceState(this);
    if (!TESActorBaseData::GetShortAtOffset12())
        Warning("MASTERFILE: Speed multiplier is zero on NPC '%s' (%08X).", GetName(), GetFormID());
    return true;
}

// @fnv 0x00603370
// pdb: TESNPC::InitItem | TESNPC.obj | retail, string-set bridge, high
// pdb locals: tempID, tempint, pforcerace
void TESNPC::InitItem()
{
    unsigned int classID, combatID;
    if (IsFormInitialized())
        return;
    if (TESActorBaseData::GetFlag(4))
    {
        TESNPC* npc = this;
        DAT_011cb764.AddHead(npc);
    }
    TESScriptableForm::InitItem(this);
    TESContainer::InitItem(this);
    TESAIForm::InitItem(this);
    TESRaceForm::InitItem(this);
    TESActorBaseData::InitItem(this);
    TESSpellList::InitItem(this);
    BGSTouchSpellForm::InitItem(this);
    BGSDestructibleObjectForm::InitItem(this);
    if (m_pClass)
    {
        classID = reinterpret_cast<unsigned int>(m_pClass);
        RemapFormIDForFile(classID, GetFile(-1));
        m_pClass = dynamic_cast<TESClass*>(TESForm::GetFormByID(classID));
    }
    if (static_cast<const TESObject*>(this)->IsAutoCalculated())
        UpdateActorBaseData(false);
    if (m_pCombatStyle)
    {
        combatID = reinterpret_cast<unsigned int>(TESNPC::GetCombatStyle());
        if (combatID)
        {
            RemapFormIDForFile(combatID, GetFile(-1));
            m_pCombatStyle = dynamic_cast<TESCombatStyle*>(TESForm::GetFormByID(combatID));
            if (!m_pCombatStyle)
                Warning("MASTERFILE: Combat Style (%08X) not found in InitItem for NPC (%08X) '%s'.", combatID,
                        GetFormID(), GetName());
        }
    }
    if (!TESNPC::GetCombatStyle())
        SetCombatStyle(TESCombatStyle_GetDefaultCombatStyle());
    if (TESHealthForm::GetBaseHealth() <= 0)
        SetEssentialState(true);
    if (m_fGlyphExtent == 0.0)
        m_fGlyphExtent = GetDefaultHeight();
    SetInitializationState(true);
}

// @fnv 0x006035e0
// pdb: TESNPC::Copy | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apCopy
// pdb locals: npc
void TESNPC::Copy(TESForm* apCopy)
{
    if (apCopy->GetFormType() != ENUM_FORM_ID_NPC__ID)
        return;
    TESNPC* npc = static_cast<TESNPC*>(apCopy);
    TESAIForm::BaseFormRecord(apCopy);
    TESSpellList::BaseFormRecord(apCopy);
    BGSTouchSpellForm::BaseFormRecord(apCopy);
    TESRaceForm::BaseFormRecord(apCopy);
    TESActorBaseData::BaseFormRecord(apCopy);
    TESHealthForm::BaseFormRecord(apCopy);
    TESAttributes::BaseFormRecord(apCopy);
    TESFullName::BaseFormRecord(apCopy);
    TESModel::BaseFormRecord(apCopy);
    TESScriptableForm::BaseFormRecord(apCopy);
    TESContainer::BaseFormRecord(apCopy);
    TESAnimation::BaseFormRecord(apCopy);
    BGSDestructibleObjectForm::BaseFormRecord(apCopy);
    memcpy(&data, npc->GetTextureManager(), 28);
    m_pClass = npc->TESActorBase::GetClass();
    SetCombatStyle(static_cast<const TESActorBase*>(npc)->GetCombatStyle());
    SetBloodImpactMaterial(static_cast<const TESNPC*>(npc)->GetBloodImpactMaterial());
    CopyActorBaseData(npc);
    m_fGlyphExtent = npc->m_fGlyphExtent;
    fWeight = npc->fWeight;
}

// @fnv 0x00603790
// pdb: TESNPC::CopyHeadData | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: apNPC
// pdb locals: phplist
void TESNPC::CopyActorBaseData(TESNPC* apNPC)
{
    InterfaceManager_GetVATSEffect()->RemoveAll();
    m_pHair = apNPC->GetHair();
    m_fHairLength = apNPC->GetHairLength();
    m_pEyes = apNPC->FUN_00602150();
    iHairColor = apNPC->TESDataHandler_GetRegionList();
    BSSimpleList<BGSHeadPart*>* node = apNPC->InterfaceManager_GetVATSEffect();
    while (node && !node->IsEmpty())
    {
        InterfaceManager_GetVATSEffect()->AddTail(node->GetItem());
        node = node->GetNext();
    }
    BSFaceGenManager::CopyFaceGenCoordinates(apNPC->GetOffsetFaceCoord(), GetOffsetFaceCoord(), 0, 0);
    if (!g_thePlayer || this != g_thePlayer->GetObjectReference())
        SetField1F0(apNPC);
}

// Fills coords with the mean face coordinates for the NPC's race and sex, or with the default face coordinates when no race is set.
// @fnv 0x00603ad0
// pdb: TESNPC::GetFaceCoord | TESNPC.obj | retail, call graph, high
// pdb params: aOutCoord
void TESNPC::GetFaceGenCoords(FaceGenMatrix<float> (&aOutCoord)[2][2])
{
    BSFaceGenManager::InitializeFaceGenCoordinates(aOutCoord);
    if (!GetFormRace())
        BSFaceGenManager::CopyFaceGenCoordinates(
            reinterpret_cast<FaceGenMatrix<float>(*)[2]>(BSFaceGenManager::GetFaceGenCoordinates()), aOutCoord, 0, 0);
    else
        BSFaceGenManager::BlendFaceGenCoordinates(GetFormRace()->GetMeanFaceCoord(TESActorBase::GetSex()), GetOffsetFaceCoord(),
                                                  aOutCoord, false, 0.0f);
}

// Returns the NPC's hair form, using the race's hair for the current sex unless this is the player's object reference.
// @fnv 0x00603b50
// pdb: TESNPC::GetHair | TESNPC.obj | retail, upstream name already matches, high
// pdb locals: prethair
TESHair* TESNPC::GetHair()
{
    TESHair* hair = m_pHair;
    if (m_pAssignedRace && this != g_thePlayer->GetObjectReference())
        hair = GetFormRace()->TESRace_GetDefaultHair(TESActorBase::GetSex());
    return hair;
}

// @fnv 0x00603be0
// pdb: TESNPC::InitValues | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: abPC
// pdb locals: bUseclass, isPC, fvalue, ftagSkillBonus, ilevelBonus, itagSkillCount, fextraBonus, ucluck, ilevel, iattribute, eattribute, iskill, eskill, eprimaryAttribute
void TESNPC::UpdateActorBaseData(bool abPC)
{
    float fValue = 0.0f;
    if (!TESRaceForm::GetFormRace() || !m_pClass)
        return;
    bool m_bFaceGenDataValid = false;
    if (GetFormID() == 7)
        m_bFaceGenDataValid = true;
    bool bUseDefaults = true;
    if (m_bFaceGenDataValid && DAT_011d0e7c.Int()->i == TESActorBase::GetClass()->GetFormID())
        bUseDefaults = false;
    if (static_cast<const TESObject*>(this)->IsAutoCalculated())
    {
        int iLevel;
        {
            unsigned char luck;
            {
                struct SkillInitializationBudget
                {
                    float fPointsPerSkill;
                    int iSkillPoints;
                    int iRemainingTagSkills;
                    float overflow;
                } budget;
                for (int iIndex = 0; iIndex < 7; ++iIndex)
                {
                    ActorValue::Index eAttribute =
                        ActorValue::GetActorValueForSectionIndex(ActorValue::ATTRIBUTE, (unsigned char)iIndex);
                    if (bUseDefaults)
                        fValue = TESActorBase::GetClass()->TESAttributes::GetAttributeValue(iIndex + 5);
                    if (fValue > 10.0)
                        fValue = 10.0f;
                    TESAttributes::SetAttributeValue(eAttribute, (unsigned char)TruncateFloatToInt(fValue), false);
                }
                luck = TESAttributes::GetAttributeValue(11);
                budget.iSkillPoints = ComputeIntelligenceResult(TESAttributes::GetAttributeValue(9), true);
                iLevel = TESActorBaseData::TESActorBaseData_GetLevel();
                budget.iSkillPoints = (iLevel - 1) * budget.iSkillPoints;
                budget.iRemainingTagSkills = (abPC ? 1 : 0) + 3;
                budget.fPointsPerSkill =
                    FloatFloor((float)budget.iSkillPoints / budget.iRemainingTagSkills) * DAT_011cd6c0.Int()->i;
                budget.overflow = 0.0f;
                --budget.iRemainingTagSkills;
                for (int iIndex = 0; iIndex < 14; ++iIndex)
                {
                    ActorValue::Index eAttribute =
                        ActorValue::GetActorValueForSectionIndex(ActorValue::SKILL, (unsigned char)iIndex);
                    if (!ActorValue::GetFlag(eAttribute, 0x2000) && ActorValue::IsSkill(eAttribute))
                    {
                        fValue = 0.0f;
                        int iAttribute = -1;
                        GetSkillAttributeAndBase(eAttribute, &iAttribute, &fValue);
                        fValue =
                            AIFormulas::CalculateSkillValue(fValue, (float)cAttribute[iAttribute - 5], (float)luck);
                        if (bUseDefaults && m_pClass && m_pClass->IsTagSkill(eAttribute))
                        {
                            fValue = fValue + (budget.fPointsPerSkill + budget.overflow +
                                               *originalRuntimeFloatSetting327.Float());
                            budget.overflow = 0.0f;
                            if (fValue > 100.0)
                            {
                                budget.overflow = (float)(fValue - 100.0);
                                if (budget.iRemainingTagSkills)
                                    budget.overflow /= budget.iRemainingTagSkills;
                            }
                            --budget.iRemainingTagSkills;
                        }
                        if (fValue > 100.0)
                            fValue = 100.0f;
                        data.skills[iIndex] = (unsigned char)TruncateFloatToInt(fValue);
                    }
                }
                if (m_pClass)
                {
                    if (static_cast<const TESNPC*>(this)->GetNoHeadTracking())
                        TESAIForm::SetServiceFlags(m_pClass->FUN_006286d0(), false);
                }
                else
                    TESAIForm::SetServiceFlags(0, false);
                MarkAsModified(0x20c);
            }
        }
    }
}

// @fnv 0x006041d0
// pdb: TESNPC::GetRaceHeight | TESNPC.obj | retail, call graph (shared callers), medium
float TESNPC::GetDefaultHeight()
{
    if (TESNPC_GetRace())
        return TESNPC_GetRace()->GetHeight(TESActorBase::GetSex());
    return 0.0f;
}

// Removes worn items, equips best armor and weapon for the given refr, and updates the actor's process state.
// @fnv 0x006047c0
// pdb: TESNPC::InitDefaultWorn | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apRef, abArmor, abWeapon, abOnlyifClothes, abAllowChanges
// pdb locals: pinv, brestoreAllowChanges, pitemChange, pextra, pactor, pupperModel, n, bwear, pobj, pmodel, pweapon, fval, bdelete, pact
void TESNPC::UpdateModel3D(TESObjectREFR* apRef, bool armor, bool weapon, bool update, bool allowChanges)
{
    struct DefaultEquipmentState
    {
        InventoryStackRecord* pArmorItem;
        ExtraDataList* pExtraData;
        Actor* pActorRefr;
        TESBipedModelForm* pBodyModel;
    } equipment;
    bool bPreviousChanges = true;
    if (!allowChanges)
        bPreviousChanges = g_BGSSaveLoadGame->SetThreadAllowChanges(false);
    if (apRef->IsActor())
        apRef->FUN_00571b50();
    InventoryChanges* inventory = InventoryChanges::GetOrAddInventoryChanges(apRef);
    inventory->RemoveWornItems(true, apRef);
    equipment.pActorRefr = static_cast<Actor*>(apRef);
    if (equipment.pActorRefr->GetProcess())
    {
        equipment.pActorRefr->GetProcess()->SetCurrentAmmunition(0);
        equipment.pActorRefr->GetProcess()->SetCurrentShield(0);
        equipment.pActorRefr->GetProcess()->SetCurrentTorch(0);
        equipment.pActorRefr->GetProcess()->SetCurrentArmor(0, 0, false);
    }
    equipment.pBodyModel = 0;
    equipment.pExtraData = 0;
    for (int iBipedObject = 0; iBipedObject < 20; ++iBipedObject)
    {
        equipment.pArmorItem = inventory->FindBestArmor(this, iBipedObject, true);
        if (equipment.pArmorItem)
        {
            bool bShouldEquip = true;
            TESBoundObject* pItemObject = equipment.pArmorItem->FUN_0044ddc0();
            if ((!equipment.pBodyModel || !equipment.pBodyModel->HasBipedModel(iBipedObject, false, 0)) &&
                !apRef->TESObjectREFR_WearingObject(pItemObject))
            {
                if (equipment.pArmorItem->Modelloader_GetReferencedThis())
                    equipment.pExtraData = equipment.pArmorItem->Modelloader_GetReferencedThis()->GetItem();
                else
                    equipment.pExtraData = 0;
                if (iBipedObject == 2)
                    equipment.pBodyModel = dynamic_cast<TESBipedModelForm*>(pItemObject);
                else
                {
                    TESBipedModelForm* pBipedModel = TESBipedModelForm::GetFormAsBipedModel(pItemObject);
                    if (pBipedModel->HasBipedModel(2, false, 0))
                        bShouldEquip = false;
                }
                if (bShouldEquip)
                    apRef->EquipItem(pItemObject, 1, equipment.pExtraData, false);
            }
            delete equipment.pArmorItem;
            equipment.pArmorItem = 0;
        }
    }
    if (weapon && !apRef->HasHealth(false))
    {
        float fValue = 0.0f;
        InventoryStackRecord* pArmorItem = inventory->GetBestWeapon(this, &fValue, 6, true);
        if (pArmorItem)
        {
            bool bDeleteItem = true;
            if (!apRef->TESObjectREFR_WearingObject(pArmorItem->FUN_0044ddc0()))
            {
                ExtraDataList* pExtraData = 0;
                if (pArmorItem->Modelloader_GetReferencedThis())
                {
                    pExtraData = pArmorItem->Modelloader_GetReferencedThis()->GetItem();
                    bDeleteItem = false;
                }
                else
                    pExtraData = 0;
                Actor* pActorRefr = static_cast<Actor*>(apRef);
                pActorRefr->EquipObject(pArmorItem->FUN_0044ddc0(), pArmorItem->FUN_00726070(), pExtraData, true, false,
                                        true);
                if (bDeleteItem)
                    delete pArmorItem;
            }
            else if (static_cast<Actor*>(apRef)->GetProcess() &&
                     pArmorItem->FUN_0044ddc0() != static_cast<Actor*>(apRef)->GetActiveWeapon())
                static_cast<Actor*>(apRef)->GetProcess()->SetCurrentArmor(pArmorItem, apRef->GetNiNode(), false);
        }
    }
    if (!allowChanges)
        g_BGSSaveLoadGame->SetThreadAllowChanges(bPreviousChanges);
    if (equipment.pActorRefr->GetProcess())
        equipment.pActorRefr->Actor_CastPermanentMagic(true);
}

// @fnv 0x006055f0


// @fnv 0x006061b0


// @fnv 0x006062e0
// pdb: TESNPC::FixDisplayedHeadParts | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: apRef, apNode
// pdb locals: pinv, pitem, pheadBiped, pheadSkinned, bhideHair, bhideHatHair, phairObj, tempHairName, pearsObj, ehairPart
void TESNPC::AttachHeadParts(TESObjectREFR* apRef, NiNode* apNode)
{
    if (!apNode)
        apNode = reinterpret_cast<NiNode*>(apRef->Get3DSimple());
    if (!apNode)
        return;
    struct HeadDisplayContext
    {
        NiAVObject* hair;
        InventoryChanges* inventory;
        InventoryStackRecord* wornItem;
        NiAVObject* biped;
        NiAVObject* skinned;
    } context;
    context.biped = SceneObjectLookup::GetObjectByName(apNode, "BSFaceGenNiNodeBiped");
    context.skinned = SceneObjectLookup::GetObjectByName(apNode, "BSFaceGenNiNodeSkinned");
    if (!context.biped || !context.skinned)
        return;
    context.inventory = InventoryChanges::GetOrAddInventoryChanges(apRef);
    context.wornItem = context.inventory->GetInventoryEntryData(0, false);
    if (context.wornItem)
    {
        context.biped->FUN_00450f90(true);
        context.skinned->FUN_00450f90(true);
        delete context.wornItem;
        context.wornItem = 0;
        return;
    }
    context.biped->FUN_00450f90(false);
    context.skinned->FUN_00450f90(false);
    context.hair = SceneObjectLookup::GetObjectByName(apNode, TESRace_GetHeadPartNodeName(true));
    {
        char hairName[32];
        NiAVObject* hair[2];
        for (int i = 0; i < 2; ++i)
            hair[i] = SceneObjectLookup::GetObjectByName(apNode, BSFaceGenManager::GetHairName(hairName, i));
        bool bHairHidden = false;
        bool bHatVisible = true;
        context.wornItem = context.inventory->GetInventoryEntryData(1, false);
        if (context.wornItem)
        {
            delete context.wornItem;
            context.wornItem = 0;
            bHairHidden = true;
        }
        if (hair[1])
        {
            context.wornItem = context.inventory->GetInventoryEntryData(10, false);
            if (context.wornItem)
            {
                delete context.wornItem;
                context.wornItem = 0;
                bHatVisible = false;
                bHairHidden = true;
            }
        }
        if (context.hair)
            context.hair->FUN_00450f90(bHairHidden);
        for (int i = 0; i < 2; ++i)
            if (hair[i])
            {
                if (i == 0)
                    hair[i]->FUN_00450f90(bHairHidden);
                else
                    hair[i]->FUN_00450f90(bHatVisible);
            }
    }
}

// @fnv 0x00606540
// pdb: TESNPC::InitParts | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apRef, apBipedAnim, abForceInitDefaultWorn
// pdb locals: bfix, pactor, n, brunInitDefaultWorn, pinv, i, pitem, pPack, bwearweapon
void TESNPC::RebuildHeadModel(TESObjectREFR* apRef, BipedAnim* apBipedAnim, bool abForceInitDefaultWorn)
{
    Actor* pActorRefr;
    {
        bool bFixHead;
        if (apBipedAnim)
        {
            if (!abForceInitDefaultWorn)
                for (unsigned int i = 0; i < 20; ++i)
                    if (apBipedAnim->BipedAnim_QBufferedObjects()[i].pObject)
                        return;
            apBipedAnim->UpdateRaceSex(TESRaceForm::GetFormRace(), (SEX)((actorData.m_uiActorFlags & 1) != 0));
        }
        pActorRefr = dynamic_cast<Actor*>(apRef);
        if (pActorRefr && pActorRefr->GetProcess())
        {
            bool intact = true;
            ExtraDismemberedLimbs* limbs = pActorRefr->GetExtraData()->GetDismemberedLimbs();
            if (limbs && limbs->parts.GetSize() && limbs->GetDismemberedLimb(0))
            {
                for (unsigned int i = 0; i < limbs->parts.GetSize(); ++i)
                {
                    DismembermentPart* part = limbs->GetDismemberedLimb(i);
                    if (!part->bIsBody && part->bDismembered)
                        intact = false;
                }
            }
            if (intact)
                pActorRefr->GetProcess()->ResetActorModel((RESET_3D_FLAGS)1);
        }
        if (!apRef->Get3DSimple() || abForceInitDefaultWorn)
        {
            bool defaults = ShouldUseDefaultAppearance(apRef) | abForceInitDefaultWorn;
            if (this == g_thePlayer->GetObjectReference())
            {
                InventoryChanges* inventory = InventoryChanges::GetOrAddInventoryChanges(apRef);
                if (inventory)
                    for (int i = 0; i < 20; ++i)
                    {
                        InventoryStackRecord* item = inventory->GetInventoryEntryData(i, false);
                        if (item)
                        {
                            defaults = false;
                            delete item;
                            item = 0;
                            break;
                        }
                    }
            }
            if (defaults)
            {
                bool bShouldEquipWeapon = true;
                TESPackage* pActorPackage = pActorRefr->MobileObject::GetCurrentPackage();
                if (pActorPackage && pActorPackage->FUN_00441b00())
                    bShouldEquipWeapon = false;
                UpdateModel3D(apRef, true, bShouldEquipWeapon, false, false);
            }
        }
        if (!FUN_004abfa0())
            UpdateBodyModel(apRef, apBipedAnim);
        UpdateHeadParts(apRef, apBipedAnim);
        bFixHead = true;
        if (apBipedAnim == g_thePlayer->GetBipedAnim(true))
            bFixHead = false;
        if (bFixHead)
            AttachHeadParts(apRef, 0);
    }
}

// @fnv 0x00607370
// src: XBOX_RETAIL_PDB 0x00607370
// pdb: TESNPC::InitHead | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: apOutNodeBiped, apOutNodeSkinned
void TESNPC::InitHead(BSFaceGenNiNode*& headBiped, BSFaceGenNiNode*& headSkinned)
{
    m_pkPrimaryFaceGenNode = 0;
    m_pkSecondaryFaceGenNode = 0;
    if (!m_pkPrimaryFaceGenNode && !m_pkSecondaryFaceGenNode && GetFormRace())
    {
        GetFormRace()->BuildFaceGenHead(headBiped, headSkinned, this, true, false, (SEX)0);
        m_usLastRace = GetFormRace()->GetFaceCoordNum_00607350();
    }
}

// @fnv 0x00607420


// @fnv 0x00607950
TESCombatStyle* TESNPC::GetCombatStyle() const
{
    return m_pCombatStyle;
}

// @fnv 0x00607970
void TESNPC::SetCombatStyle(TESCombatStyle* style)
{
    m_pCombatStyle = style;
}

// @fnv 0x006099f0
// pdb: TESNPC::Revert | TESNPC.obj | retail, upstream name already matches, high
// pdb params: aiFlags



// @fnv 0x004169d0
// src: COMMUNITY 0x004169d0
unsigned int TESNPC::TESDataHandler_GetRegionList()
{
    return *(unsigned int*)((char*)this + 0x1d8);
}


void __cdecl NiSinCos_004169a0(float, float&, float&);

// Computes the sine and cosine of the angle and writes a 3x3 rotation matrix about Z into the object's fields.
// @fnv 0x004a0c90
// pdb: NiMatrix3::MakeZRotation | BGSDecalManager.obj | retail, upstream name already matches, high
// pdb params: fAngle
// pdb locals: cs, sn
void NiMatrix3::MakeZRotation(float fAngle)
{
    float fSin, fCos;
    NiSinCos_004169a0(fAngle, fSin, fCos);

    *(float*)((char*)this + 0x00) = fCos;
    *(float*)((char*)this + 0x04) = fSin;
    *(float*)((char*)this + 0x08) = 0.0f;

    *(float*)((char*)this + 0x0c) = -fSin;
    *(float*)((char*)this + 0x10) = fCos;
    *(float*)((char*)this + 0x14) = 0.0f;

    *(float*)((char*)this + 0x18) = 0.0f;
    *(float*)((char*)this + 0x1c) = 0.0f;
    *(float*)((char*)this + 0x20) = 1.0f;
}


struct Calendar_DaysPassed_Helper : public Calendar
{
    unsigned int GetDaysPassed();
};



// Returns the pointer stored at offset 0x1b4 if non-null, otherwise returns this plus 0x134.
// @fnv 0x00601800
FaceGenMatrix<float> (*TESNPC::GetOffsetFaceCoord())[2]
{
    if (*(void**)((char*)this + 0x1b4))
    {
        return m_pOffsetFaceCoordinates;
    }
    else
    {
        return m_kFaceGenCoordinates;
    }
}


// @fnv 0x00601c10
// src: COMMUNITY 0x00601c10
void TESNPC::SetHairLength(float afHairLength)
{
    *(float*)((char*)this + 0x1bc) = afHairLength;
}


// @fnv 0x00602130
// src: COMMUNITY 0x00602130
float TESNPC::GetHairLength()
{
    return *(float*)((char*)this + 0x1bc);
}


// @fnv 0x00602170
// src: XBOX_PDB 0x00602170
BSSimpleList<BGSHeadPart*>* TESNPC::InterfaceManager_GetVATSEffect()
{
    return &m_kHeadPartList;
}


// @fnv 0x006031e0
void TESNPC::SetHair(TESHair* apHair)
{
    *(TESHair**)((char*)this + 0x1b8) = apHair;
}


// @fnv 0x00603200
void TESNPC::SetEyes(TESEyes* apEyes)
{
    *(TESEyes**)((char*)this + 0x1c0) = apEyes;
}




// @fnv 0x00604210
// pdb: TESNPC::GetRaceHeight | TESNPC.obj | debug, object-file run extension, low
float TESRace::GetHeight(SEX aeSex)
{
    return (aeSex >= 0 && aeSex < 2) ? reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x60)[aeSex]
                                     : 0.0f;
}


// @fnv 0x006044c0
// src: COMMUNITY 0x006044c0
TESNPC* TESNPC::GetCopyFrom()
{
    return *(TESNPC**)((char*)this + 0x1f0);
}

struct FUN_006047a0_shell : public PlayerCharacter
{
    bool PlayerCharacter_IsPCYoung();
};

// @fnv 0x006047a0
// src: XBOX_PDB 0x006047a0
bool FUN_006047a0_shell::PlayerCharacter_IsPCYoung()
{
    return *((bool*)((char*)this + 0x7c5));
}

struct VN_00605d70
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
    virtual void* v47();
};
struct PC_00605d70 : PlayerCharacter
{
    bool PlayerCharacter_Is3rdPerson();
    NiNode* GetNode(bool);
};
void FUN_004ac1e0_x();
struct BA_00605d70
{
    void BipedAnim_LoadBipedParts(int);
};
struct TESNPCSceneUpdates : TESNPC
{
    void TESNPC_ReplaceRefModel(TESObjectREFR* apRef);
};
// @fnv 0x00605d70
// src: XBOX_PDB 0x00605d70
// pdb: TESNPC::ReplaceRefModel | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apRef
// pdb locals: ibipedCount, pbiped, pobj, UpdateData
void TESNPCSceneUpdates::TESNPC_ReplaceRefModel(TESObjectREFR* apRef)
{
    int iPasses;
    BipedAnim* pbiped;
    NiAVObject* pobj;
    pbiped = reinterpret_cast<BipedAnim*>(apRef->GetValidBip01Names());
    pobj = reinterpret_cast<NiAVObject*>(apRef->Get3DSimple());
    iPasses = 1;
    if (apRef == g_thePlayer)
        iPasses = 2;
    while (iPasses != 0)
    {
        if (apRef == g_thePlayer && iPasses == 1)
        {
            pbiped = g_thePlayer->GetBipedAnim(((PC_00605d70*)g_thePlayer)->PlayerCharacter_Is3rdPerson());
            pobj = reinterpret_cast<NiAVObject*>(((PC_00605d70*)g_thePlayer)->GetNode(true));
        }
        RebuildHeadModel(apRef, pbiped, false);
        ((BA_00605d70*)pbiped)->BipedAnim_LoadBipedParts(0);
        if (pobj)
        {
            pobj->UpdateSceneObject();
            ((VN_00605d70*)pobj)->v47();
            NiUpdateData UpdateData(0.0f, false, false);
            reinterpret_cast<NiNode*>(pobj)->Update(static_cast<const NiUpdateData&>(UpdateData));
        }
        iPasses--;
    }
}


bool __fastcall FUN_006061b0(TESNPC*, int, TESObjectREFR*, BipedAnim*, TESBoundObject*);

struct FUN_006061b0_caller
{
    bool FUN_006061b0_call(TESObjectREFR*, BipedAnim*, TESBoundObject*);
};

// The shared NPC interface does not yet declare InitWornObjects.
struct TESNPCWornObjectUpdates : TESNPC
{
    void InitWornObjects(TESObjectREFR*, BipedAnim*);
};
// @fnv 0x00606050
// pdb: TESNPC::InitWorn | TESNPC.obj | retail, string-set bridge, high
// pdb params: apRef, apBipedAnim
// pdb locals: pinv, pitem, pshield, ptorch, pobj, apactor, i
void TESNPCWornObjectUpdates::InitWornObjects(TESObjectREFR* apRef, BipedAnim* apBipedAnim)
{
    InventoryChanges* pinv = InventoryChanges::GetOrAddInventoryChanges(apRef);
    InventoryStackRecord* pitem;
    InventoryStackRecord* pshield;
    InventoryStackRecord* ptorch = 0;
    pshield = 0;
    TESBoundObject* pobj;
    Actor* apactor = dynamic_cast<Actor*>(apRef);
    if (!apRef || !apBipedAnim)
        return;

    for (int i = 0; i <= 21; ++i)
    {
        if (i == 3 || i == 5)
        {
            ++i;
        }
        else if (i == 20)
        {
            i = 3;
        }
        else if (i == 21)
        {
            i = 5;
        }

        pitem = pinv->GetInventoryEntryData(i, false);
        if (pitem)
        {
            pobj = pitem->FUN_0044ddc0();
            delete pitem;
            if (pobj)
            {
                if (!((bool(__thiscall*)(TESNPC*, TESObjectREFR*, BipedAnim*, TESBoundObject*))FUN_006061b0)(
                        this, apRef, apBipedAnim, pobj))
                {
                    Warning(
                        "MODELS: Need to add support for BipedObject '%s' object name '%s' in TESNPC::InitWornObject.",
                        DAT_01188b98[i], TESFullName::GetFullName(pobj));
                }
            }
        }

        if (i == 3)
        {
            i = 20;
        }
        else if (i == 5)
        {
            i = 21;
        }
    }
}


bool __fastcall _ref_008256d0(BSSimpleList<TESForm*>*);
TESForm** __fastcall _ref_006815c0(BSSimpleList<TESForm*>*);

// Attaches the given object's biped model (or weapon) to the biped anim, then attaches models from the object's race form list.
// @fnv 0x006061b0
// pdb: TESNPC::InitWornObject | TESNPC.obj | retail, string-set bridge, high
// pdb params: apRef, apBipedAnim, apObject
// pdb locals: pformList, pbipedModel, tempAutoEvent, bresult, pweap, plist, plistItem
bool TESNPC::InitWornObject(TESObjectREFR* apRef, BipedAnim* apBipedAnim, TESBoundObject* apObject)
{
    bool bresult = true;
    TESBipedModelForm* pbipedModel = TESBipedModelForm::GetFormAsBipedModel(apObject);
    if (apObject->GetFormType() == 0x28)
    {
        TESObjectWEAP* pweap = reinterpret_cast<TESObjectWEAP*>(apObject);
        apBipedAnim->SetBipedWeapon(pweap, 0);
    }
    else if (pbipedModel)
    {
        pbipedModel->AddToBiped(
            apBipedAnim,
            static_cast<SEX>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x34) & 1) != 0), -1);
    }
    else
    {
        Warning("MODELS: Bad part '%s' in TESNPC::InitWornObject.", TESFullName::GetFullName(apObject));
    }

    BGSBipedModelList* pformList = BGSBipedModelList::GetFormAsBipedModelList(apObject);
    if (pformList && reinterpret_cast<TESRaceForm*>(pformList)->GetFormRace())
    {
        BSSimpleList<TESForm*>* pCurrentElementNext =
            reinterpret_cast<BGSListForm*>(reinterpret_cast<TESRaceForm*>(pformList)->GetFormRace())->GetList();
        while (pCurrentElementNext && !_ref_008256d0(pCurrentElementNext))
        {
            TESForm* plistItem = *_ref_006815c0(pCurrentElementNext);
            pbipedModel = TESBipedModelForm::GetFormAsBipedModel(plistItem);
            if (pbipedModel)
            {
                pbipedModel->AddToBiped(
                    apBipedAnim,
                    static_cast<SEX>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x34) & 1) != 0),
                    -1);
            }
            pCurrentElementNext = reinterpret_cast<BSSimpleList<TESForm*>*>(reinterpret_cast<TESRaceForm*>(pCurrentElementNext)->GetFormRace());
        }
    }
    return bresult;
}

struct BipedAnimObject;
struct FUN_00606800_shell : public BipedAnim
{
    BipedAnimObject* BipedAnim_QBufferedObjects();
};

// @fnv 0x00606800
// src: XBOX_PDB 0x00606800
BipedAnimObject* FUN_00606800_shell::BipedAnim_QBufferedObjects()
{
    return reinterpret_cast<BipedAnimObject*>(reinterpret_cast<char*>(this) + 0x16c);
}

struct FourComponentFloatVector;
struct NiAdditionalGeometryData;
struct NiBound;
struct CloningProcess;
struct NiColorA;
struct NiCullingProcess;
struct NiGeometryData;
struct NiObject;
struct NiPoint2;
struct NiPropertyState;
struct NiRenderer;
struct NiShader;
struct NiStream;

class NiExtraData;
class NiFixedString;

const NiFixedString& __cdecl BSFaceGenModelExtraData_GetTag();


// Returns the extra data named by FUN_00607340 from apGeom, or null if apGeom is null.
// @fnv 0x00607310
// src: XBOX_DEBUG_PDB 0x00607310
// pdb: BSFaceGenManager::GetFaceGenModelExtraData | TESNPC.obj | debug, call graph, high
// pdb params: apGeom
NiExtraData* __cdecl BSFaceGenManager_GetFaceGenModelExtraData(NiTriBasedGeom* apGeom)
{
    return apGeom ? apGeom->GetExtraData(BSFaceGenModelExtraData_GetTag()) : 0;
}


// @fnv 0x00607350
// src: COMMUNITY 0x00607350
unsigned short TESRace::GetFaceCoordNum_00607350()
{
    return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0x4f8);
}




// Stores afMaxAngle into the per-bone entry of the array at offset 0xf8 indexed by aeBone.
// @fnv 0x00607810
void bhkRagdollController::SetBoneMaxAngle(int aeBone, float afMaxAngle)
{
    *(float*)(reinterpret_cast<char*>(this) + 0xf8 + aeBone * 0x50) = afMaxAngle;
}


// @fnv 0x00607830
// src: COMMUNITY 0x00607830
void bhkRagdollController::SetMaxEyePitch(float afAngle)
{
    *(float*)(reinterpret_cast<char*>(this) + 0x1a8) = afAngle;
}

struct FUN_00608d80_shell : public Actor
{
    bool Actor_IsReanimated();
};


// @fnv 0x00608d80
// src: XBOX_PDB 0x00608d80
// pdb: Actor::IsReanimated | TESNPC.obj | debug, upstream name already matches, high
bool FUN_00608d80_shell::Actor_IsReanimated()
{
    return (int)((GameSettingCollection*)this)->GameSettingCollection_File() == 4 ? true : false;
}


// @fnv 0x006099f0
// pdb: TESNPC::Revert | TESNPC.obj | retail, upstream name already matches, high
// pdb params: aiFlags
void TESNPC::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESActorBase::Revert(apLoadGameBuffer);
    unsigned char cresetFlags = 0;
    bool bfixHeight = false;
    if (m_fGlyphExtent == GetDefaultHeight())
        bfixHeight = true;
    if (reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetOldChangeFlags(0x2000000)) && !reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetChangeFlags(0x2000000)) &&
        m_pAssignedRace)
    {
        TESRaceForm::Initialize(reinterpret_cast<unsigned int>(m_pAssignedRace));
        m_pAssignedRace = 0;
        cresetFlags |= 0x1b;
    }
    if (bfixHeight)
        m_fGlyphExtent = GetDefaultHeight();
    if (reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetOldChangeFlags(0x800)) && !reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetChangeFlags(0x800)))
    {
        delete[] m_pOffsetFaceCoordinates;
        m_pOffsetFaceCoordinates = 0;
        cresetFlags |= 8;
        reinterpret_cast<BSSimpleList<int>*>(&m_kHeadPartList)->RemoveAll();
    }
    if (reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetOldChangeFlags(0x1000000)) && !reinterpret_cast<const FormChangeMask&>(apLoadGameBuffer->GetChangeFlags(0x1000000)))
    {
        UpdateFlagBit(1, !TESActorBaseData::GetFlag(1), true);
        cresetFlags |= 0x1b;
    }
    if (cresetFlags & 8)
        ResetFaceGen();
    if (cresetFlags)
        Reset3DForLoadedActors(cresetFlags);
}

struct S_0060af60
{
    void SetMaskedBits(unsigned short, int, int);
    void NiTexturingProperty_Map_SetFilterMode(unsigned short eFilterMode);
};
// Calls SetMaskedBits with the given unsigned short, 0xf00 and 8.
// @fnv 0x0060af60
// src: XBOX_PDB 0x0060af60
// pdb: NiTexturingProperty::Map::SetFilterMode | TESNPC.obj | debug, upstream name already matches, high
// pdb params: eFilterMode
void S_0060af60::NiTexturingProperty_Map_SetFilterMode(unsigned short eFilterMode)
{
    SetMaskedBits(eFilterMode, 0xf00, 8);
}

struct FR2MatrixVTCData
{
    void SetElementCount(unsigned int);
    void SetDimensions(int nr, int nc);
};

// @fnv 0x0060b340
// pdb: FR2MatrixVTC<float>::resize | TESNPC.obj | debug, call graph, medium
// pdb params: nr, nc
void FR2MatrixVTCData::SetDimensions(int aiRows, int aiCols)
{
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x18) = aiRows;
    *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x1c) = aiCols;
    SetElementCount(aiRows * aiCols);
}

struct H_0060b3b0
{
    char pad[0x18];
    unsigned int a;
    unsigned int b;
    float* GetElementPointerChecked(unsigned int) const;
    void FillMemory_0060b3b0();
};
// Zeroes the buffer returned by FUN_006578b0(0), clearing a*b*4 bytes.
// @fnv 0x0060b3b0
// src: GUESS 0x0060b3b0 (confidence: medium)
// pdb: FR2MatrixVTC<float>::setZero | TESNPC.obj | debug, call graph (shared callers), low
void H_0060b3b0::FillMemory_0060b3b0()
{
    memset(GetElementPointerChecked(0), 0, a * b * 4);
}

struct S_0060b3f0
{
    void std_vector_float_std_allocator_float_resize_0060b410(unsigned int, float);
    void std_vector_float_std_allocator_float_resize(unsigned int a);
};
// @fnv 0x0060b3f0
// src: COMMUNITY 0x0060b3f0
void S_0060b3f0::std_vector_float_std_allocator_float_resize(unsigned int auiValue)
{
    std_vector_float_std_allocator_float_resize_0060b410(auiValue, 0.0f);
}

struct S_0060ba10
{
    char pad[0xa];
    unsigned short s;
    void NiTObjectArray_NiPointer_NiTexture_SetAtGrow(unsigned short, int);
    void NiTObjectArray_NiPointer_NiTexture_Add(int a);
};
// Forwards the stored short s and the given int to FUN_0060bd90.
// @fnv 0x0060ba10
// src: COMMUNITY 0x0060ba10
void S_0060ba10::NiTObjectArray_NiPointer_NiTexture_Add(int aiValue)
{
    NiTObjectArray_NiPointer_NiTexture_SetAtGrow(s, aiValue);
}

struct FUN_00629ab0_shell
{
    float* p;
    float& NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt(unsigned int i);
};

// @fnv 0x00629ab0
// src: XBOX_PDB 0x00629ab0
// pdb: FR2MatrixVTC<float>::RowT::operator[] | TESNPC.obj | debug, call graph, medium
// pdb params: i
float& FUN_00629ab0_shell::NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt(unsigned int uiIndex)
{
    return p[uiIndex];
}

struct GlobalObject_00528cb0
{
    GlobalObject_00528cb0(int);
    ~GlobalObject_00528cb0();
    int v;
};
struct QueueHelper
{
    void QueueTaskByKey(int, GlobalObject_00528cb0*, int, int, int, bool, bool, bool);
    void ModelLoader_QueueModel_00444040(int, int, int, int, bool, bool, bool);
};
// Constructs a GlobalObject_00528cb0 with 0 and forwards it with the remaining arguments to QueueTaskByKey.
// @fnv 0x00444040
// src: XBOX_PDB 0x00444040
// pdb: ModelLoader::QueueModel | ModelLoader.obj | retail, call graph (shared callers), high
// pdb params: apModel, aePriority, apParent, aeLODFadeMult, abPrepareAfterLoad, abAddRefCount, abFaceGenModel
// pdb locals: spqueuedModel
void QueueHelper::ModelLoader_QueueModel_00444040(int apModelFileName, int aePriority, int apParent, int aiArg4, bool abFlag1, bool abFlag2, bool abFlag3)
{
    GlobalObject_00528cb0 obj(0);
    QueueTaskByKey(apModelFileName, &obj, aePriority, apParent, aiArg4, abFlag1, abFlag2, abFlag3);
}

extern BSFaceGenManager* DAT_011d59e8;
// Returns FUN_00559450() of the NP at offset 0x119c of DAT_011d59e8, or of a default NP(0) when DAT_011d59e8 is null.
// @fnv 0x006045f0
// pdb: BSFaceGenManager::GetDefaultBaseModulationTexture | TESNPC.obj | debug, object-file run extension, low
int __cdecl GetFaceGenManagerValue()
{
    return static_cast<const NP&>(DAT_011d59e8 ? *reinterpret_cast<NP*>(&DAT_011d59e8->m_spBaseTexture) : NP(0)).Modelloader_GetReferencedThis();
}


int __cdecl Warning(const char*, ...);
// Returns the reference's existing BipedAnim, warning if already set, otherwise creates one and assigns it to the reference.
// @fnv 0x006055f0
// src: XBOX_RETAIL_PDB 0x006055f0
// pdb: TESNPC::CreateBipedAnim | TESNPC.obj | retail, unique string literal, high
// pdb params: apRef
// pdb locals: pBipedAnim, tempMemContext
BipedAnim* TESNPC::CreateBipedAnim(TESObjectREFR* apRef)
{
    BipedAnim* pExistingBipedAnim;
    AutoMemContext tempMemContext((MEM_CONTEXT)0x33, true,
                                  "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESNPC.cpp", 0x15d1);
    pExistingBipedAnim = reinterpret_cast<BipedAnim*>(apRef->GetValidBip01Names());
    if (pExistingBipedAnim)
    {
        Warning("ANIMATION: This npc \"%s\" has already been used.\r\nOnly the first reference will be used.\r\n",
                ((TESForm*)this)->GetName());
    }
    else
    {
        pExistingBipedAnim = new BipedAnim(apRef, false);
        // Shared SetValidBip01Names declares an incomplete value; this slot takes a pointer.
        reinterpret_cast<void (__thiscall*)(TESObjectREFR*, BipedAnim*)>(
            (*reinterpret_cast<void***>(apRef))[0x7c])(apRef, pExistingBipedAnim);
    }
    return pExistingBipedAnim;
}

struct FUN_005d9f70_shell
{
    void SetField1B4(int value);
};

// @fnv 0x005d9f70
void FUN_005d9f70_shell::SetField1B4(int value)
{
    *(int*)((char*)this + 0x1b4) = value;
}


// @fnv 0x005f1230
// pdb: TESAttributes::GetEndurance | TESActorBase.obj | debug, call graph, high
unsigned char TESAttributes::GetAttributeValue7()
{
    return GetAttributeValue(7);
}


// Stores param at offset 0x130 of this and calls the virtual function at vtable offset 0x48 with 0x400.
// @fnv 0x00601c70
// src: COMMUNITY 0x00601c70
// pdb: TESNPC::SetClass | TESNPC.obj | debug, upstream name already matches, high
// pdb params: apClass
void TESNPC::SetClass(TESClass* apClass)
{
    m_pClass = apClass;
    ((void(__thiscall*)(void*, int)) * (int**)(*(int*)this + 0x48))(this, 0x400);
}


struct TESNPCRaceQueries : TESRaceForm
{
    TESRace* GetRaceOrNull();
};
// Returns GetFormRace(), replacing a negative result with null.
// @fnv 0x00603f90
// pdb: TESNPC::GetFormHealth | TESNPC.obj | debug, object-file run extension, low
// pdb locals: health
TESRace* TESNPCRaceQueries::GetRaceOrNull()
{
    TESRace* race = GetFormRace();
    if ((long)race < 0)
        race = 0;
    return race;
}

extern NiFixedString* DAT_011c6210;

// @fnv 0x006041c0
// src: GUESS 0x006041c0 (confidence: low)
NiFixedString* __cdecl NiFixedString_GetDAT_011c6210_006041c0()
{
    return DAT_011c6210;
}

struct TESRaceVoiceQueries : TESRace
{
    int __thiscall TESRace_GetDefaultVoiceType(int index);
};

// @fnv 0x00604780
// src: COMMUNITY 0x00604780
int __thiscall TESRaceVoiceQueries::TESRace_GetDefaultVoiceType(int index)
{
    return *(int*)((char*)this + 0x4FC + index * 4);
}

class BSFadeNode;
namespace fnv_00607340 {
extern BSFadeNode* DAT_011d5b50;

// @fnv 0x00607340
// src: COMMUNITY 0x00607340
BSFadeNode* __cdecl BSFaceGenModelExtraData_GetTag()
{
    return DAT_011d5b50;
}
}  // namespace fnv_00607340

extern unsigned char DAT_011871f8;
struct FileH
{
    bool OpenTESFile(int, bool);
    bool SetOffset(unsigned int);
    unsigned int GetFormID();
};
struct FUN_00472660_shell
{
    int FUN_00472660();
};
struct TESNPCFileQueries : TESNPC
{
    bool TESNPC_FindInFileFast(TESFile* apFile);
};
// Checks apFile and the offset at this+0x1e8, seeks there, compares the read value to DAT_011871f8 and the form ID to GetFormID.
// @fnv 0x00609bf0
// src: COMMUNITY 0x00609bf0
// pdb: TESNPC::FindInFileFast | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apFile
bool TESNPCFileQueries::TESNPC_FindInFileFast(TESFile* apFile)
{
    if (apFile && *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1e8) &&
        reinterpret_cast<FileH*>(apFile)->OpenTESFile(0, false) &&
        reinterpret_cast<FileH*>(apFile)->SetOffset(
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x1e8)) &&
        reinterpret_cast<FUN_00472660_shell*>(apFile)->FUN_00472660() == DAT_011871f8 &&
        reinterpret_cast<FileH*>(apFile)->GetFormID() == GetFormID())
        return true;
    return false;
}

// Local helpers extend the shared interfaces without copying their storage or virtual tables.
struct TESNPCActorFlag800Queries : TESActorBaseData
{
    bool GetFlag800();
};

// @fnv 0x0060b1d0
bool TESNPCActorFlag800Queries::GetFlag800()
{
    return GetFlag(0x800);
}

struct TESNPCActorFlag1000Queries : TESActorBaseData
{
    bool GetFlag1000();
};

// @fnv 0x0060b1f0
// pdb: TESNPC::GetNoBloodDecal | TESNPC.obj | debug, object-file run extension, low
bool TESNPCActorFlag1000Queries::GetFlag1000()
{
    return GetFlag(0x1000);
}

struct TESNPCActorFlag1000Updates : TESActorBaseData
{
    void SetFlag1000(bool bArg);
};

// @fnv 0x0060b210
// pdb: TESNPC::SetNoBloodDecal | TESNPC.obj | debug, object-file run extension, low
// pdb params: abVal
void TESNPCActorFlag1000Updates::SetFlag1000(bool bArg)
{
    UpdateFlagBit(0x1000, bArg, true);
}

struct Crime;
struct TESNPCActorBaseQueries : public TESActorBase
{
    void RevertFormOnly(BGSLoadFormBuffer*);
};

// @fnv 0x009dace0
void TESNPCActorBaseQueries::RevertFormOnly(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::Revert((unsigned int)apLoadGameBuffer);
}



struct TESNPCSaveSizeQueries : TESNPC
{
    unsigned short __thiscall TESNPC_GetSaveSize(unsigned int aiFlags);
};

// Accumulates the base size from FUN_005f16f0 and adds 0xe when aiFlags has 0x200 set, returning the total.
// @fnv 0x00608da0
// src: XBOX_PDB 0x00608da0
// pdb: TESNPC::GetSaveSize | TESNPC.obj | retail, upstream name already matches, high
// pdb params: aiFlags
// pdb locals: isize
unsigned short __thiscall TESNPCSaveSizeQueries::TESNPC_GetSaveSize(unsigned int aiFlags)
{
    unsigned short isize = 0;
    isize += TESActorBase::GetSaveSize_005f16f0(aiFlags);
    if (aiFlags & 0x200)
        isize += 0xe;
    if (aiFlags & 0)
        isize += 4;
    return isize;
}

struct TESNPCDeleteAccess : TESNPC
{
    void* FUN_00601370(unsigned int);
};
void __cdecl _Deallocate(void*);
// Calls FUN_006013c0, then frees this with _Deallocate when flags has bit 1 set, and returns this.
// @fnv 0x00601370
// pdb: TESNPC::`scalar deleting destructor' | TESNPC.obj | retail, vtable slot, high
void* TESNPCDeleteAccess::FUN_00601370(unsigned int flags)
{
    this->TESNPC::~TESNPC();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

struct FUN_006013a0_shell
{
    void __thiscall SetVtableAndProcessState_0060b9b0();
    void __thiscall ForwardCall_006013a0();
};

// @fnv 0x006013a0
// src: GUESS 0x006013a0 (confidence: low)
// pdb: NiTPrimitiveArray<FaceGenUndo *>::~NiTPrimitiveArray<FaceGenUndo *> | TESNPC.obj | debug, call graph (shared callers), medium
void __thiscall FUN_006013a0_shell::ForwardCall_006013a0()
{
    SetVtableAndProcessState_0060b9b0();
}

extern SettingT_GameSettingCollection_ g_011d2718;
extern SettingT_GameSettingCollection_ g_011d3e44;
struct Struct00601c30
{
    const char* GetSexBasedString();
};
// Returns the string from one of two game setting collections depending on whether the actor base at this-0xDC has sex 1.
// @fnv 0x00601c30
// pdb: TESNPC::GetModel | TESNPC.obj | retail, vtable slot, high
const char* Struct00601c30::GetSexBasedString()
{
    if (((TESActorBase*)((char*)this - 0xDC))->GetSex() == 1)
        return g_011d2718.String();
    return g_011d3e44.String();
}

struct FUN_00603bb0_Owner
{
    char pad[0x1C4];
    GO a;
    GO b;
    void TESNPC_ClearFaceGenModels();
};
// @fnv 0x00603bb0
// src: COMMUNITY 0x00603bb0
void FUN_00603bb0_Owner::TESNPC_ClearFaceGenModels()
{
    a = 0;
    b = 0;
}

namespace fnv_006072c0 {
int __fastcall Modelloader_GetReferencedThis(int*);
struct Inner6072
{
    char _c[16];
    int _v;
};
struct Outer6072
{
    char _pad[8];
    Inner6072* p;
    NiSkinInstance* BSFaceGenModel_GetSkinInstance();
};
// @fnv 0x006072c0
// src: COMMUNITY 0x006072c0
// pdb: BSFaceGenModel::GetSkinInstance | TESNPC.obj | debug, upstream name already matches, high
NiSkinInstance* Outer6072::BSFaceGenModel_GetSkinInstance()
{
    return (p && Modelloader_GetReferencedThis(&p->_v)) ? ((NiTriBasedGeom*)Modelloader_GetReferencedThis(&p->_v))->GetSkinInstance() : 0;
}
}  // namespace fnv_006072c0

struct FUN_008b78c0_shell
{
    void Actor_QueueReplacementLocomotions(int);
};
struct TESNPCRaceUpdates : public TESNPC
{
    void SetRace(TESRace* race, FUN_008b78c0_shell* actor);
};
// @fnv 0x0060b240
// pdb: TESNPC::SwitchRace | TESNPC.obj | debug, object-file run extension, low
// pdb params: apRace, apActor
// pdb locals: pcurrentRace, bfixheight
void TESNPCRaceUpdates::SetRace(TESRace* race, FUN_008b78c0_shell* actor)
{
    TESRace* current = TESRaceForm::GetFormRace();
    if (race != current)
    {
        bool fixHeight = false;
        if (GetDefaultHeight() == m_fGlyphExtent)
            fixHeight = true;
        if (m_pAssignedRace == race)
        {
            TESRaceForm::Initialize((unsigned int)race);
            m_pAssignedRace = 0;
            MarkAsUnmodified(0x2000000);
        }
        else
        {
            TESRaceForm::Initialize((unsigned int)race);
            MarkAsModified(0x2000000);
            if (m_pAssignedRace == 0)
                m_pAssignedRace = current;
        }
        if (fixHeight)
            m_fGlyphExtent = GetDefaultHeight();
        if (actor)
            actor->Actor_QueueReplacementLocomotions(0);
    }
}

struct S8
{
    int v0;
    int v1;
    S8* FaceGenDataBufferUnk000_SetUnk004toSelfPlusOffsetMultByFour_(int);
    S8* FaceGenDataBuffer_SetsBufferUnk000Unk004toSelfPlusOffsetMultByFour(S8*, int);
};
// @fnv 0x0060b820
// src: COMMUNITY 0x0060b820
S8* S8::FaceGenDataBuffer_SetsBufferUnk000Unk004toSelfPlusOffsetMultByFour(S8* out, int arg)
{
    S8 tmp = *this;
    *out = *tmp.FaceGenDataBufferUnk000_SetUnk004toSelfPlusOffsetMultByFour_(arg);
    return out;
}

void __cdecl FillRange(int, int, int, void*);
struct Unk060b8a0
{
    int ProcessAndReturnValue_0060b8a0(int, int, int);
};
// Calls FillRange with the three arguments and this+8, then returns a + b*4.
// @fnv 0x0060b8a0
// src: GUESS 0x0060b8a0 (confidence: low)
int Unk060b8a0::ProcessAndReturnValue_0060b8a0(int aiFirst, int aiSecond, int aiThird)
{
    FillRange(aiFirst, aiSecond, aiThird, (char*)this + 8);
    return aiFirst + aiSecond * 4;
}

struct FUN_0060b8e0_shell
{
    void Advance(int);
    void* FaceGenDataBufferUnk000_SetUnk004toSelfPlusOffsetMultByFour_(int);
};

// @fnv 0x0060b8e0
// src: COMMUNITY 0x0060b8e0
void* FUN_0060b8e0_shell::FaceGenDataBufferUnk000_SetUnk004toSelfPlusOffsetMultByFour_(int a)
{
    Advance(a);
    return this;
}

int __fastcall Modelloader_GetReferencedThis(int*);
struct S_0060b980
{
    int* p;
    int FaceGenData_Iterator_FaceGenData_GetUnk00();
};
// Returns the result of FUN_00559450 on the stored pointer, or 0 when the pointer is null.
// @fnv 0x0060b980
// src: COMMUNITY 0x0060b980
int S_0060b980::FaceGenData_Iterator_FaceGenData_GetUnk00()
{
    return p ? Modelloader_GetReferencedThis(p) : 0;
}

extern int DAT_0104aae0;
void __cdecl NiTMallocInterface_unsigned_int_Deallocate(void*);
struct Holder_FUN_0060b9b0
{
    void* vfptr;
    void* m_data;
    void SetVtableAndProcessState_0060b9b0();
};
// Sets the vtable pointer to DAT_0104aae0 and calls FUN_004ede70 on m_data.
// @fnv 0x0060b9b0
// src: GUESS 0x0060b9b0 (confidence: low)
// pdb: NiTArray<FaceGenUndo *,NiTMallocInterface<FaceGenUndo *> >::~NiTArray<FaceGenUndo *,NiTMallocInterface<FaceGenUndo *> > | TESNPC.obj | debug, call graph (shared callers), medium
void Holder_FUN_0060b9b0::SetVtableAndProcessState_0060b9b0()
{
    vfptr = (void*)&DAT_0104aae0;
    NiTMallocInterface_unsigned_int_Deallocate(m_data);
}

// Returns the element of _arr at index a1 when a1 is in [0,2), otherwise returns 0.0f.
// @fnv 0x006042d0
float TESRace::GetWeight(SEX aiIndex)
{
    return (aiIndex >= 0 && aiIndex < 2) ? Data.fWeight[aiIndex] : 0.0f;
}

struct FUN_0060b860_Cls
{
    char _pad0[12];
    int _c;
    char _pad1[4];
    int _t;
    int FaceGenData_GetUnk014MinusMinDivBy4();
};
// @fnv 0x0060b860
// src: COMMUNITY 0x0060b860
int FUN_0060b860_Cls::FaceGenData_GetUnk014MinusMinDivBy4()
{
    return _c == 0 ? 0 : (_t - _c) >> 2;
}

struct STR_0060b9e0
{
    void FUN_0060bd20(unsigned int, unsigned int);
    void* NiTPrimitiveArray_FaceGenUndo_NiTPrimitiveArray(unsigned int, unsigned int);
};
extern int DAT_0104aae8;
// @fnv 0x0060b9e0
// src: EXE 0x0060b9e0
// pdb: NiTPrimitiveArray<FaceGenUndo *>::NiTPrimitiveArray<FaceGenUndo *> | TESNPC.obj | retail, call graph (shared callers), medium
// pdb params: uiMaxSize, uiGrowBy
void* STR_0060b9e0::NiTPrimitiveArray_FaceGenUndo_NiTPrimitiveArray(unsigned int arg1, unsigned int arg2)
{
    FUN_0060bd20(arg1, arg2);
    *(void**)this = &DAT_0104aae8;
    return this;
}

struct NpcList_t
{
    void RemoveMatchingItem(TESNPC* const&);
};

// @fnv 0x006013c0
// pdb: TESNPC::~TESNPC | TESNPC.obj | retail, upstream name already matches, high
TESNPC::~TESNPC()
{
    TESNPC::ClearData();
    if (TESActorBaseData::GetFlag(4))
    {
        ((NpcList_t*)&DAT_011cb764)->RemoveMatchingItem(this);
    }
}

namespace fnv_006044e0 {
struct TESNPCPartTextures : public TESNPC
{
    void CreatePartTexture(int, void*);
};

struct GlobalObject_0045cf30
{
    unsigned char* Bool();
};
extern GlobalObject_0045cf30 g_011d5adc;
struct Helper62d0
{
    void* operator=(void const*);
};
extern TES* g_TES;
struct FUN_00604310_shell
{
    bool TESNPC_GetHeadPartModTextureFileName(int, char*, unsigned int);
};
void* GetFaceGenManagerValue();

// @fnv 0x006044e0
// pdb: TESNPC::GetHeadPartModTexture | TESNPC.obj | retail, call graph (shared callers), low
// pdb params: aePart, aspTexture
// pdb locals: filename, sptex
void TESNPCPartTextures::CreatePartTexture(int aePart, void* aspTexture)
{
    if (*g_011d5adc.Bool() || (TESObject*)this == ((TESObject*)g_thePlayer)->GetNext())
    {
        *(GO*)aspTexture = 0;
        return;
    }
    if (aePart >= 1)
    {
        *(GO*)aspTexture = GetFaceGenManagerValue();
        return;
    }
    char filename[260];
    if (!((FUN_00604310_shell*)this)->TESNPC_GetHeadPartModTextureFileName(aePart, filename, 0x104))
    {
        *(GO*)aspTexture = 0;
        return;
    }
    GO sTexture(0);
    g_TES->CreateTextureImage(filename, sTexture, true, false);
    *(Helper62d0*)aspTexture = &sTexture;
}
}  // namespace fnv_006044e0

int __cdecl BSstrcmp(char const*, char const*);

// @fnv 0x00603220
// src: COMMUNITY 0x00603220
// pdb: NiTArray<NiPointer<NiTexture>,NiTNewInterface<NiPointer<NiTexture> > >::Add | TESNPC.obj | retail, object-file run extension, low
// pdb note: debug build links it to PresetIndexSortFunction
// pdb params: element
int PresetIndexSortFunction(char** apFirst, char** apSecond)
{
    char** localA = apFirst;
    char** localB = apSecond;
    if (!localA || !*localA || !localB || !*localB)
        return 0;
    return BSstrcmp(reinterpret_cast<TESFullName*>(reinterpret_cast<char*>(*localA) + 0xd0)->GetFullName(),
                        reinterpret_cast<TESFullName*>(reinterpret_cast<char*>(*localB) + 0xd0)->GetFullName());
}

struct PC7d
{
    void TESForm_SaveGameDataOLD(unsigned int, int);
};
struct FUN_00484d20_Class
{
    void ForwardToSaveLoadGame(int*, int);
};
struct FUN_00608e00_shell
{
    void SaveGame_005f18c0(unsigned int);
    void TESNPC_SaveGame(unsigned int aiFlags);
};

// @fnv 0x00608e00
// src: XBOX_PDB 0x00608e00
// pdb: TESNPC::SaveGame | TESNPC.obj | retail, vtable slot, high
// pdb params: aiFlags
// pdb locals: icombatstyleID
void FUN_00608e00_shell::TESNPC_SaveGame(unsigned int aiFlags)
{
    SaveGame_005f18c0(aiFlags);
    if (aiFlags & 0x200)
        reinterpret_cast<PC7d*>(this)->TESForm_SaveGameDataOLD(
            reinterpret_cast<unsigned int>(reinterpret_cast<char*>(this) + 0x114), 0xe);
    if (aiFlags & 0)
    {
        int icombatstyleID = 0;
        if (*reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x1d4))
            icombatstyleID =
                reinterpret_cast<TESForm*>(*reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x1d4))
                    ->GetFormID();
        reinterpret_cast<FUN_00484d20_Class*>(this)->ForwardToSaveLoadGame(&icombatstyleID, 4);
    }
}

struct TESCombatStyle;
TESForm* __cdecl GetFormByID(unsigned int);
struct STR00
{
    void TESForm_LoadGameDataOLD(void*, unsigned int);
};
struct FUN_00484d40_Host
{
    void TESForm_LoadNumericID(unsigned int*, int);
};
struct FUN_00608e80_shell
{
    void LoadGame_005f1b30(unsigned int, unsigned int);
    void TESNPC_LoadGame(unsigned int aiFlags, unsigned int aiCurrentFlags);
};
// @fnv 0x00608e80
// src: XBOX_PDB 0x00608e80
// pdb: TESNPC::LoadGame | TESNPC.obj | retail, vtable slot, high
// pdb params: aiFlags, aiCurrentFlags
// pdb locals: icombatstyleID
void FUN_00608e80_shell::TESNPC_LoadGame(unsigned int aiFlags, unsigned int aiCurrentFlags)
{
    LoadGame_005f1b30(aiFlags, aiCurrentFlags);
    if (aiFlags & 0x200)
        ((STR00*)this)->TESForm_LoadGameDataOLD((char*)this + 0x114, 0xe);
    if (aiFlags & 0)
    {
        unsigned int icombatstyleID;
        ((FUN_00484d40_Host*)this)->TESForm_LoadNumericID(&icombatstyleID, 4);
        *(TESCombatStyle**)((char*)this + 0x1d4) =
            (TESCombatStyle*)dynamic_cast<TESCombatStyle*>(GetFormByID(icombatstyleID));
    }
}

namespace fnv_006046a0 {

struct FUN_006047a0_shell : public TESObject
{
    bool PlayerCharacter_IsPCYoung();
};

struct TESRaceVoiceQueries : TESRace
{
    int TESRace_GetDefaultVoiceType(int);
};


struct FUN_006046a0_shell
{
    TESForm* GetHeadPartForm();
};

extern FUN_006047a0_shell* _g_thePlayer;

// For the player actor, picks a default head part form by sex and FUN_006047a0 state, then returns the stored form or resolves one from the list at +0xdc.
// @fnv 0x006046a0
// pdb: TESNPC::GetVoiceType | TESNPC.obj | retail, vtable slot, high
// pdb locals: prace
TESForm* FUN_006046a0_shell::GetHeadPartForm()
{
    if (reinterpret_cast<TESObject*>(reinterpret_cast<char*>(this) - 0x30) == _g_thePlayer->GetNext())
    {
        if (reinterpret_cast<TESActorBase*>(reinterpret_cast<char*>(this) - 0x30)->GetSex() == 0)
        {
            if (!_g_thePlayer->PlayerCharacter_IsPCYoung())
                *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20) =
                    reinterpret_cast<TESForm*>(BGSDefaultObjectManager::GetDefaultObjectByIndex(0x0e));
            else
                *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20) =
                    reinterpret_cast<TESForm*>(BGSDefaultObjectManager::GetDefaultObjectByIndex(0x0f));
        }
        else
        {
            if (!_g_thePlayer->PlayerCharacter_IsPCYoung())
                *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20) =
                    reinterpret_cast<TESForm*>(BGSDefaultObjectManager::GetDefaultObjectByIndex(0x10));
            else
                *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20) =
                    reinterpret_cast<TESForm*>(BGSDefaultObjectManager::GetDefaultObjectByIndex(0x11));
        }
    }

    if (*reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20))
        return *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0x20);

    BSSimpleList<BGSHeadPart*>* list =
        reinterpret_cast<BSSimpleList<BGSHeadPart*>*>(reinterpret_cast<char*>(this) + 0xdc)->GetNext();

    if (list)
        return reinterpret_cast<TESForm*>(reinterpret_cast<TESRaceVoiceQueries*>(list)->TESRace_GetDefaultVoiceType(
            reinterpret_cast<TESActorBase*>(reinterpret_cast<char*>(this) - 0x30)->GetSex()));

    return 0;
}
}  // namespace fnv_006046a0


// @fnv 0x006062e0
// pdb: TESNPC::FixDisplayedHeadParts | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: apRef, apNode
// pdb locals: pinv, pitem, pheadBiped, pheadSkinned, bhideHair, bhideHatHair, phairObj, tempHairName, pearsObj, ehairPart


struct SaveField
{
    void Save_00487010();
    void WriteToBuffer(unsigned int, unsigned int);
    void DestroySoundHandles();
    void TESRaceForm_Save();
    void TESSpellList_Save();
    void FUN_0047bd70();
    void FUN_00477f20();
    void FUN_00483710();
    unsigned int NiAVObject_GetParent();
};
struct FaceValue
{
    float* data;
    unsigned int offset;
    const float* NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
};
struct FaceMatrix
{
    unsigned int NiAVObject_GetParent();
    FaceValue ForwardCall_0060b370(unsigned int index, unsigned int column);
};
struct GameForm
{
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
};
struct HeadPartNode
{
    bool FUN_008256d0();
    GameForm** FUN_006815c0();
    HeadPartNode* FUN_00726070();
};
extern void __cdecl TESForm_AddChunk_00485910(unsigned int tag, unsigned int data);
extern void __cdecl TESForm_AddChunk_00485910(unsigned int tag, float value);
extern void __cdecl TESForm_AddChunk_00485950(unsigned int aeChunkID, unsigned int aiData);
extern void __cdecl AppendChunk(unsigned int tag, void* ptr, unsigned int length);
extern void __cdecl TESForm_AddChunkArray_00485710(unsigned int aeChunkID, const void* apData, unsigned int aiCount);
extern void __cdecl ourMemset(void*, int, unsigned int);
extern void* __cdecl FormHeap_Allocate(unsigned int size);
extern void __cdecl FormHeapFreeAndLog_00401030(void*);
extern bool __cdecl TESForm_QEndianSwapOnSave();

struct NPCSerializer
{
    void BeginFormRecord();
    void TESForm_SaveData();
    HeadPartNode* InterfaceManager_GetVATSEffect();
    GameForm* FUN_00603b50();
    float GetHairLength();
    GameForm* FUN_00602150();
    void FinishFormRecord();
    void WriteToStream();
};

// Serializes the NPC record: writes sub-records, head parts, face morph values and extra fields to the save stream.
// @fnv 0x00601ca0
// pdb: TESNPC::Save | TESNPC.obj | retail, vtable slot, high
// pdb locals: phplist, isize, tempint, ppart, pfloats, imemsize, i
void NPCSerializer::WriteToStream()
{
    unsigned int count;
    BeginFormRecord();
    ((SaveField*)((char*)this + 0xd0))->Save_00487010();
    ((SaveField*)((char*)this + 0xdc))->WriteToBuffer(0x4c444f4d, 0x54444f4d);
    ((SaveField*)((char*)this + 0x30))->DestroySoundHandles();
    ((SaveField*)((char*)this + 0x10c))->TESRaceForm_Save();
    ((SaveField*)((char*)this + 0x7c))->TESSpellList_Save();
    ((SaveField*)((char*)this + 0x70))->FUN_0047bd70();
    ((SaveField*)((char*)this + 0x104))->FUN_00477f20();

    if (*(GameForm**)((char*)this + 0x130))
    {
        count = (*(GameForm**)((char*)this + 0x130))->GetHavokWorldObjectCountInSceneGraph_0084e3a0();
        TESForm_AddChunk_00485910(0x4d414e43, count);
    }
    TESForm_SaveData();
    if (TESForm_QEndianSwapOnSave())
        ((SaveField*)((char*)this + 0x114))->FUN_00483710();
    AppendChunk(0x4d414e44, (char*)this + 0x114, 0x1c);
    if (TESForm_QEndianSwapOnSave())
        ((SaveField*)((char*)this + 0x114))->FUN_00483710();

    HeadPartNode* head = InterfaceManager_GetVATSEffect();
    while (head && !head->FUN_008256d0())
    {
        GameForm* item = *head->FUN_006815c0();
        TESForm_AddChunk_00485910(0x4d414e50, item->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
        head = head->FUN_00726070();
    }

    if (FUN_00603b50())
    {
        TESForm_AddChunk_00485910(0x4d414e48, FUN_00603b50()->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
        TESForm_AddChunk_00485910(0x4d414e4c, GetHairLength());
    }
    if (FUN_00602150())
    {
        TESForm_AddChunk_00485910(0x4d414e45, FUN_00602150()->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
    }
    TESForm_AddChunk_00485910(0x524c4348, *(unsigned int*)((char*)this + 0x1d8));

    typedef GameForm*(__thiscall * GetExtraFace)(NPCSerializer*);
    if (((GetExtraFace)((*(void***)this)[0x188 / 4]))(this))
    {
        TESForm_AddChunk_00485910(0x4d414e5a, ((GetExtraFace)((*(void***)this)[0x188 / 4]))(this)->GetHavokWorldObjectCountInSceneGraph_0084e3a0());
    }
    TESForm_AddChunk_00485910(0x344d414e, *(unsigned int*)((char*)this + 0x1e4));

    unsigned int formID = ((FaceMatrix*)((char*)this + 0x134))->NiAVObject_GetParent();
    if (formID != 0)
    {
        unsigned int values = formID * 4;
        float* bytes = (float*)FormHeap_Allocate(values);
        ourMemset(bytes, 0, values);
        for (unsigned int index = 0; index < formID; ++index)
        {
            bytes[index] = *((FaceMatrix*)((char*)this + 0x134))->ForwardCall_0060b370(index, 0).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
        }
        TESForm_AddChunkArray_00485710(0x53474746, bytes, formID);
        FormHeapFreeAndLog_00401030(bytes);
        bytes = 0;
    }
    formID = ((FaceMatrix*)((char*)this + 0x154))->NiAVObject_GetParent();
    if (formID != 0)
    {
        unsigned int bytesSecond = formID * 4;
        float* valuesSecond = (float*)FormHeap_Allocate(bytesSecond);
        ourMemset(valuesSecond, 0, bytesSecond);
        for (unsigned int indexSecond = 0; indexSecond < formID; ++indexSecond)
        {
            valuesSecond[indexSecond] =
                *((FaceMatrix*)((char*)this + 0x154))->ForwardCall_0060b370(indexSecond, 0).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
        }
        TESForm_AddChunkArray_00485710(0x41474746, valuesSecond, formID);
        FormHeapFreeAndLog_00401030(valuesSecond);
        valuesSecond = 0;
    }
    formID = ((FaceMatrix*)((char*)this + 0x174))->NiAVObject_GetParent();
    if (formID != 0)
    {
        unsigned int bytesThird = formID * 4;
        float* valuesThird = (float*)FormHeap_Allocate(bytesThird);
        ourMemset(valuesThird, 0, bytesThird);
        for (unsigned int indexThird = 0; indexThird < formID; ++indexThird)
        {
            valuesThird[indexThird] = *((FaceMatrix*)((char*)this + 0x174))->ForwardCall_0060b370(indexThird, 0).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
        }
        TESForm_AddChunkArray_00485710(0x53544746, valuesThird, formID);
        FormHeapFreeAndLog_00401030(valuesThird);
        valuesThird = 0;
    }

    TESForm_AddChunk_00485950(0x354d414e, *(unsigned short*)((char*)this + 0x1d0));
    TESForm_AddChunk_00485910(0x364d414e, *(float*)((char*)this + 0x1f4));
    TESForm_AddChunk_00485910(0x374d414e, *(float*)((char*)this + 0x1f8));
    FinishFormRecord();
}

void __cdecl LoadFullNameChunk(TESFullName* apName, TESFile* apFile);
void __cdecl MasterFileWarning(const char* apFormat, ...);

struct NpcFaceGenQueue
{
    int HasQueuedTextures();
    void QueueNPC(TESNPC* apNPC);
};
extern NpcFaceGenQueue* DAT_011dea3c;

class NpcLoadShell : public TESNPC
{
  public:
    bool TESNPC_Load(TESFile* apFile);
};

// @fnv 0x00602190
// src: XBOX_PDB 0x00602190
// pdb: TESNPC::Load | TESNPC.obj | retail, string-set bridge, high
// pdb params: apFile
// pdb locals: pfloats, skipnext, chunkid, goodchunk, bfacewarned, formid, esymm, etype, pMessage, tempint, cfile, stempval, kAIData, temp, itempint, idatasize, isize, imemsize, i, iid, ppart, phair, flen, peyes ...
bool NpcLoadShell::TESNPC_Load(TESFile* apFile)
{
    unsigned char _type;
    bool _found;
    int iD5;
    int iRow_2;
    int aType;
    bool bContinue;
    bool next9;
    float* buf3;
    char* pEditorID;

    _type = apFile->GetTESForm();
    if (_type != 0x2A)
        return false;

    m_ulTopicFlags = ((TESNPCFileAccess*)apFile)->GetOffset();
    LoadRecordHeader(apFile);
    SetInitializationState(false);

    _found = false;
    while ((iD5 = apFile->GetChunkID()) != 0)
    {
        iRow_2 = -1;
        aType = -1;
        bContinue = true;
        next9 = false;

        switch (iD5)
        {
        case 0x44494445 /* EDID */:
            pEditorID = (char*)_alloca(apFile->GetChunkSize());
            apFile->GetChunkData(pEditorID, 0x200);
            SetEditorID_AtRuntime(pEditorID);
            break;
        case 0x444E424F /* OBND */:
            readOBNDSubRecord(apFile);
            break;
        case 0x4C4C5546 /* FULL */:
            LoadFullNameChunk(this, apFile);
            break;
        case 0x4C444F4D /* MODL */:
        case 0x54444F4D /* MODT */:
            TESModel::LoadModelData(this, apFile);
            break;
        case 0x49524353 /* SCRI */: {
            unsigned int uiScript = 0;
            apFile->GetChunkData(&uiScript);
            TESScriptableForm::Initialize(uiScript);
            TESScriptableForm::InitItem(this);
            break;
        }
        case 0x44454F43 /* COED */:
        case 0x4F544E43 /* CNTO */:
            switch (apFile->GetChunkID())
            {
            case 0x4F544E43 /* CNTO */: {
                ContainerItem kItem;
                memset(&kItem, 0, sizeof(kItem));
                apFile->GetChunkData(&kItem, sizeof(kItem));
                if (apFile->IsEndianConversionRequired())
                    kItem.TwoValues_Endian();
                DAT_011cb7d8 = TESContainer::AddContainerObject(&kItem);
                break;
            }
            case 0x44454F43 /* COED */:
                if (DAT_011cb7d8)
                {
                    DAT_011cb7d8->pExtra = new ContainerItemExtra;
                    DAT_011cb7d8->pExtra->Load(apFile);
                    DAT_011cb7d8 = 0;
                }
                break;
            }
            break;
        case 0x4F4C5053 /* SPLO */: {
            unsigned int uiSpell = 0;
            apFile->GetChunkData(&uiSpell);
            TESSpellList::TESSpellList_AddSpell_0048d290(uiSpell);
            break;
        }
        case 0x4D544945 /* EITM */: {
            unsigned int uiEnchant = 0;
            apFile->GetChunkData(&uiEnchant);
            BGSTouchSpellForm::Initialize(uiEnchant);
            break;
        }
        case 0x544D4145 /* EAMT */: {
            unsigned short usAmount = 0;
            ((TESFileChunkData16*)apFile)->GetChunkData(&usAmount);
            BGSTouchSpellForm::FUN_00483170(usAmount);
            break;
        }
        case 0x54444941 /* AIDT */: {
            PackedRecordData kAIData;
            memset(&kAIData, 0, sizeof(kAIData));
            apFile->GetChunkData(&kAIData, sizeof(kAIData));
            if (apFile->IsEndianConversionRequired())
                kAIData.SwapEndianFields();
            if (((TESFileFormVersion*)apFile)->GetFormVersion() < 4)
            {
                if (kAIData.m_ucField00 > 1)
                    kAIData.m_ucField00++;
            }
            if (((TESFileFormVersion*)apFile)->GetFormVersion() < 6)
            {
                switch (kAIData.m_ucField00)
                {
                case 0:
                    kAIData.m_ucField0E = 0;
                    break;
                case 1:
                    kAIData.m_ucField00 = 0;
                    kAIData.m_ucField0E = 1;
                    break;
                case 2:
                    kAIData.m_ucField00 = 1;
                    kAIData.m_ucField0E = 1;
                    break;
                case 3:
                    kAIData.m_ucField00 = 1;
                    kAIData.m_ucField0E = 2;
                    break;
                case 4:
                    kAIData.m_ucField00 = 2;
                    kAIData.m_ucField0E = 2;
                    break;
                case 5:
                    kAIData.m_ucField00 = 3;
                    kAIData.m_ucField0E = 0;
                    break;
                }
            }
            if (((TESFileFormVersion*)apFile)->GetFormVersion() < 7)
                kAIData.m_ucField01 = 4 - kAIData.m_ucField01;
            TESAIForm::FUN_0047f0b0(&kAIData);
            break;
        }
        case 0x44494B50 /* PKID */: {
            unsigned int uiPackage = 0;
            apFile->GetChunkData(&uiPackage);
            TESAIForm::TESAIForm_AddPackage(uiPackage);
            break;
        }
        case 0x4D414E53 /* SNAM */: {
            FactionReaction kRank;
            memset(&kRank, 0, sizeof(kRank));
            apFile->GetChunkData(&kRank, sizeof(kRank));
            if (apFile->IsEndianConversionRequired())
                kRank.Endian();
            SetFactionRank(kRank.pFaction, kRank.m_ucRank);
            break;
        }
        case 0x4D414E49 /* INAM */: {
            unsigned int uiDeathItem = 0;
            apFile->GetChunkData(&uiDeathItem);
            pDeathItem = (TESLevItem*)uiDeathItem;
            break;
        }
        case 0x4B435456 /* VTCK */: {
            unsigned int uiVoice;
            apFile->GetChunkData(&uiVoice);
            pVoiceType = (BGSVoiceType*)uiVoice;
            break;
        }
        case 0x544C5054 /* TPLT */: {
            unsigned int uiTemplate;
            apFile->GetChunkData(&uiTemplate);
            pTemplateForm = (TESForm*)uiTemplate;
            break;
        }
        case 0x53424341 /* ACBS */:
            apFile->GetChunkData(&actorData, sizeof(actorData));
            if (apFile->IsEndianConversionRequired())
                actorData.ACTOR_BASE_DATA_Endian();
            if (((TESFileFormVersion*)apFile)->GetFormVersion() < 8)
                actorData.m_usField16 = 0;
            actorData.m_usField06 = 0;
            break;
        case 0x4D414E52 /* RNAM */: {
            unsigned int uiRace = 0;
            apFile->GetChunkData(&uiRace);
            TESRaceForm::Initialize(uiRace);
            break;
        }
        case 0x5A46464B /* KFFZ */:
            TESAnimation::BaseFormRecord(this, apFile);
            break;
        case 0x54534544 /* DEST */:
        case 0x44545344 /* DSTD */:
            BGSDestructibleObjectForm::LoadDestructibleData(this, apFile);
            break;
        case 0x41544144 /* DATA */: {
            unsigned int uiExtra = apFile->GetChunkSize() - GetDataSizeAdjustment();
            if (uiExtra)
            {
                if (uiExtra != 0x1C && uiExtra * 2 != 0x1C)
                    MasterFileWarning("NPC '%s' (%08X) has invalid data format.", GetName(), GetFormID());
                ReadTypedData(apFile, &data, (unsigned short)uiExtra);
            }
            else
            {
                ReadTypedData(apFile, 0, 0);
            }
            break;
        }
        case 0x4D414E44 /* DNAM */:
            apFile->GetChunkData(&data, 0x1C);
            break;
        case 0x53474746 /* FGGS */:
            if (iRow_2 == -1)
            {
                iRow_2 = 0;
                aType = 0;
            }
        case 0x41474746 /* FGGA */:
            if (iRow_2 == -1)
            {
                iRow_2 = 0;
                aType = 1;
            }
        case 0x53544746 /* FGTS */: {
            if (iRow_2 == -1)
            {
                iRow_2 = 1;
                aType = 0;
            }
            unsigned int uiSize = apFile->GetChunkSize();
            unsigned int ItemUpdateArray = uiSize >> 2;
            m_kFaceGenCoordinates[iRow_2][aType].SetDimensions(ItemUpdateArray, 1);
            buf3 = (float*)_alloca(uiSize);
            memset(buf3, 0, uiSize);
            apFile->GetChunkData(buf3, uiSize);
            for (unsigned int i = 0; i < ItemUpdateArray; i++)
            {
                if (apFile->IsEndianConversionRequired())
                    BSEndian(&buf3[i], EndianSizeTag<4>());
                *(float*)reinterpret_cast<FaceGenCoordinateBasis*>(&m_kFaceGenCoordinates[iRow_2][aType])->ForwardCall_0060b370(i, 0).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt() = buf3[i];
            }
            break;
        }
        case 0x4D414E50 /* PNAM */: {
            unsigned int uiPartID;
            apFile->GetChunkData(&uiPartID);
            TESForm::RemapFormIDForFile(uiPartID, apFile);
            BGSHeadPart* pHeadPart = dynamic_cast<BGSHeadPart*>(GetFormByID(uiPartID));
            if (pHeadPart)
                InterfaceManager_GetVATSEffect()->AddHead(pHeadPart);
            else
                MasterFileWarning("MASTERFILE: Could not find headpart (%08X) on NPC '%s' (%08X).", uiPartID, GetName(),
                                  GetFormID());
            break;
        }
        case 0x4D414E48 /* HNAM */: {
            unsigned int _id;
            apFile->GetChunkData(&_id);
            TESForm::RemapFormIDForFile(_id, apFile);
            TESHair* pHairForm = dynamic_cast<TESHair*>(GetFormByID(_id));
            if (pHairForm)
                SetHair(pHairForm);
            else
                MasterFileWarning("MASTERFILE: Could not find hair (%08X) on NPC '%s' (%08X).", _id, GetName(),
                                  GetFormID());
            break;
        }
        case 0x4D414E4C /* LNAM */: {
            float fScaleMultiplier;
            apFile->GetChunkData((unsigned int*)&fScaleMultiplier);
            if (fScaleMultiplier < 0.0)
                fScaleMultiplier = 0.0f;
            if (fScaleMultiplier > 1.0)
                fScaleMultiplier = 1.0f;
            SetHairLength(fScaleMultiplier);
            break;
        }
        case 0x4D414E45 /* ENAM */: {
            unsigned int uiEyesID;
            apFile->GetChunkData(&uiEyesID);
            TESForm::RemapFormIDForFile(uiEyesID, apFile);
            TESEyes* pEyes = dynamic_cast<TESEyes*>(GetFormByID(uiEyesID));
            if (pEyes)
                SetEyes(pEyes);
            else
                MasterFileWarning("MASTERFILE: Could not find eyes (%08X) on NPC '%s' (%08X).", uiEyesID, GetName(),
                                  GetFormID());
            break;
        }
        case 0x524C4348 /* HCLR */:
        case 0x394D414E /* NAM9 */:
            apFile->GetChunkData(&iHairColor);
            break;
        case 0x4D414E43 /* CNAM */: {
            unsigned int uiClass = 0;
            apFile->GetChunkData(&uiClass);
            m_pClass = (TESClass*)uiClass;
            break;
        }
        case 0x4D414E5A /* ZNAM */: {
            unsigned int uiCombatStyle;
            apFile->GetChunkData(&uiCombatStyle);
            ((TESActorBase*)this)->SetCombatStyle((TESCombatStyle*)uiCombatStyle);
            break;
        }
        case 0x4D414E46 /* FNAM */:
            if (apFile->GetChunkSize() >= 2)
            {
                ((TESFileChunkData16*)apFile)->GetChunkData(&m_usLastRace);
                if (apFile->IsEndianConversionRequired())
                    BSEndian(&m_usLastRace, EndianSizeTag<2>());
            }
            break;
        case 0x304D414E /* NAM0 */:
        case 0x314D414E /* NAM1 */:
        case 0x324D414E /* NAM2 */:
        case 0x334D414E /* NAM3 */:
            if (!_found)
            {
                MasterFileWarning("MASTERFILE: Found face texture for NPC '%s' (%08X) in file '%s'", GetName(),
                                  GetFormID(), apFile->GetFilename());
                _found = true;
            }
            break;
        case 0x344D414E /* NAM4 */: {
            unsigned int uiImpactMaterial;
            apFile->GetChunkData(&uiImpactMaterial);
            m_eImpactMaterial = uiImpactMaterial;
            break;
        }
        case 0x364D414E /* NAM6 */:
            apFile->GetChunkData((unsigned int*)&m_fGlyphExtent);
            break;
        case 0x374D414E /* NAM7 */:
            apFile->GetChunkData((unsigned int*)&fWeight);
            break;
        }

        if (!bContinue)
            break;
        if (!next9 && !apFile->NextChunk())
            break;
    }

    if (GetFormID() == 7 && DAT_011dea3c && !DAT_011dea3c->HasQueuedTextures())
        DAT_011dea3c->QueueNPC(this);

    if (!GetShortAtOffset12())
        MasterFileWarning("MASTERFILE: Speed multiplier is zero on NPC '%s' (%08X).", GetName(), GetFormID());

    return true;
}

namespace fnv_00603280 {
struct FUN_00603280_Api
{
    int FUN_00726070();
    int FUN_00401170();
    int TESNPC_GetRace();
    int FUN_005f0cc0();
    bool FUN_00461580(int);
    int BGSSaveFormBuffer_GetForm();
    void FUN_007cb2e0(int*);
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty();
    void BSSimpleArray_Sort(int (*)(char**, char**));
};

extern int DAT_011c3f2c;
extern int DAT_011dea3c;
int PresetIndexSortFunction(char** a, char** b);

// @fnv 0x00603280
// src: COMMUNITY 0x00603280
// pdb: TESNPC::FillCharGenPresetList | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apRace, aeSex, apOutList
// pdb locals: bcheckflag, pobj, pnpc
void TESNPC_FillCharGenPresetList(int apRace, int aeSex, int apOutList)
{
    if (apOutList == 0)
    {
        return;
    }
    bool flag = true;
    while (1)
    {
        int pEntry = ((FUN_00603280_Api*)((FUN_00603280_Api*)DAT_011c3f2c)->FUN_00726070())->FUN_00726070();
        while (pEntry != 0)
        {
            if (((FUN_00603280_Api*)pEntry)->FUN_00401170() == 0x2a)
            {
                int item = pEntry;
                if (((FUN_00603280_Api*)item)->TESNPC_GetRace() == apRace &&
                    ((FUN_00603280_Api*)item)->FUN_005f0cc0() == aeSex)
                {
                    if (!flag || ((FUN_00603280_Api*)(item + 0x30))->FUN_00461580(4))
                    {
                        if (item != ((FUN_00603280_Api*)DAT_011dea3c)->BGSSaveFormBuffer_GetForm())
                        {
                            ((FUN_00603280_Api*)apOutList)->FUN_007cb2e0(&item);
                        }
                    }
                }
            }
            pEntry = ((FUN_00603280_Api*)pEntry)->BGSSaveFormBuffer_GetForm();
        }
        if (((FUN_00603280_Api*)apOutList)->NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() && flag)
        {
            flag = false;
        }
        else
        {
            break;
        }
    }
    ((FUN_00603280_Api*)apOutList)->BSSimpleArray_Sort(PresetIndexSortFunction);
}
}  // namespace fnv_00603280

struct LevelProxy
{
    unsigned int data;
    unsigned short TESActorBaseData_GetLevel();
};
struct CountProxy
{
    void* items;
    unsigned int count;
    unsigned int FUN_00726070();
};
struct AttributeProxy
{
    unsigned char GetAttributeValue7();
};
struct SettingProxy
{
    float* Setting_Float_00403e20();
};
extern SettingProxy DAT_011cd27c, DAT_011cd544, DAT_011cd908;
struct Context
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    LevelProxy level;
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
    CountProxy count;
    AttributeProxy attributes;
    int ComputeAttributeValue(bool includeCount);
};
// Computes a value from level, count and attribute settings, clamping the level to at least 1 and the result to at least 0.
// @fnv 0x00603fc0
// pdb: TESNPC::GetFormHealthLeveled | TESNPC.obj | debug, object-file run extension, low
// pdb params: abAddBase
// pdb locals: health, ilevel
int Context::ComputeAttributeValue(bool includeCount)
{
    int a = level.TESActorBaseData_GetLevel();
    if (a < 1)
        a = 1;
    int j =
        count.FUN_00726070()
            ? (int)((includeCount ? count.FUN_00726070() : 0) +
                    (attributes.GetAttributeValue7() + *DAT_011cd27c.Setting_Float_00403e20()) * *DAT_011cd544.Setting_Float_00403e20() +
                    (a - 1) * *DAT_011cd908.Setting_Float_00403e20())
            : 0;
    if (j < 0)
        j = 0;
    return j;
}

class B6040D0Setting
{
  public:
    float* Float();
};

extern B6040D0Setting g_kB6040D0BaseSetting;
extern B6040D0Setting g_kB6040D0AttributeMult;
extern B6040D0Setting g_kB6040D0LevelMult;




class NPCDerivedValueQueries : public TESNPC
{
public:
    int ComputeDerivedValue(bool);
};

// @fnv 0x006040d0
// pdb: TESNPC::GetFormFatigueLeveled | TESNPC.obj | debug, object-file run extension, low
// pdb params: abAddBase
// pdb locals: fatigue, ilevel
int NPCDerivedValueQueries::ComputeDerivedValue(bool bUseBase)
{
    int iLevel = TESActorBaseData::TESActorBaseData_GetLevel();
    if (iLevel < 1)
        iLevel = 1;
    int iResult = static_cast<const NPCDerivedValueQueries*>(this)->GetFatigue()
                      ? (int)((bUseBase ? (float)static_cast<const NPCDerivedValueQueries*>(this)->GetFatigue() : *g_kB6040D0BaseSetting.Float()) +
                              TESAttributes::GetAttributeValue7() * *g_kB6040D0AttributeMult.Float() +
                              iLevel * *g_kB6040D0LevelMult.Float())
                      : 0;
    if (iResult < 0)
        iResult = 0;
    return iResult;
}

extern const double DAT_01012060;
struct WeightAccessor
{
    float GetArrValue();
};
struct TESNPCWeightQueries : TESNPC
{
    int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    WeightAccessor* TESNPC_GetRace();
    WeightAccessor* TESNPC_GetRace(void*);
    void* FUN_005f0cc0();
    float TESNPC_GetHeight();
};
// @fnv 0x00604250
// pdb: TESNPC::GetWeight | TESNPC.obj | retail, upstream name already matches, high
float TESNPC::GetWeight()
{
    if (static_cast<TESNPCWeightQueries*>(this)->GetHavokWorldObjectCountInSceneGraph_0084e3a0() == 7)
    {
        return fWeight == DAT_01012060 && static_cast<TESNPCWeightQueries*>(this)->TESNPC_GetRace() ? static_cast<TESNPCWeightQueries*>(this)->TESNPC_GetRace(static_cast<TESNPCWeightQueries*>(this)->FUN_005f0cc0())->GetArrValue() : fWeight;
    }
    return static_cast<TESNPCWeightQueries*>(this)->TESNPC_GetHeight();
}

struct FUN_00605fc0_obj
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
    virtual bool vE4();
};

struct FUN_00605fc0_owner
{
    FUN_00605fc0_obj** GetSlot(unsigned int i);
};

struct FUN_00605fc0_disp
{
    bool Process(FUN_00605fc0_obj** p);
    void Release(FUN_00605fc0_obj** p);
};

struct FUN_00605fc0_cls
{
    int unk00;
    void ProcessSlots(int unk08, FUN_00605fc0_owner* a2, FUN_00605fc0_disp* a3);
};

// Iterates 20 slots from a2, and for each non-null slot whose vE4() is true, calls a3->Process and a3->Release if Process returns false.
// @fnv 0x00605fc0
// pdb: TESNPC::BuildObjectArray | TESNPC.obj | debug, object-file gap fill, medium
// pdb params: apRef, apBipedAnim, apObjectArray
// pdb locals: tempAutoEvent, i, pbipObject, pboundObject
void FUN_00605fc0_cls::ProcessSlots(int aiUnused, FUN_00605fc0_owner* pOwner, FUN_00605fc0_disp* pDisp)
{
    for (unsigned int i = 0; i < 20; i++)
    {
        FUN_00605fc0_obj** slot = pOwner->GetSlot(i);
        if (*slot != 0 && (*slot)->vE4())
        {
            FUN_00605fc0_obj* obj = *slot;
            if (!pDisp->Process(&obj))
            {
                pDisp->Release(&obj);
            }
        }
    }
}

// Save-size computation: four 2x2 tracked lists (count * element size each) plus fixed fields.

class SaveTrackedList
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

    unsigned int GetCount();
    unsigned int GetElementSize();
};

class SaveTrackedOwner
{
  public:
    int unk000;
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    int unk0D0;
    int unk0D4;
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    SaveTrackedList m_aakLists[2][2];

    unsigned short GetSaveSize(int iVersion);
};

// Sums count times element size times 4 over the 2x2 m_aakLists, adds 21 bytes of fixed fields, and returns the total as unsigned short.
// @fnv 0x00609c70
// pdb: TESNPC::SwitchRace | TESNPC.obj | retail, object-file run extension, low
// pdb note: debug build links it to TESNPC::GetFaceGenSaveSize
// pdb params: apRace, apActor
// pdb locals: pcurrentRace, bfixheight
unsigned short SaveTrackedOwner::GetSaveSize(int iVersion)
{
    unsigned short usSize = 0;
    for (unsigned int i = 0; i < 2; i++)
    {
        for (unsigned int j = 0; j < 2; j++)
        {
            unsigned int ItemUpdateArray = m_aakLists[i][j].GetCount();
            unsigned int uiElementSize = m_aakLists[i][j].GetElementSize();
            usSize += ItemUpdateArray * uiElementSize * 4;
        }
    }
    usSize += 4;
    usSize += 4;
    usSize += 4;
    usSize += 4;
    usSize += 4;
    usSize += 1;
    return usSize;
}

namespace fnv_0060a890 {
struct CopyBlob9
{
    unsigned int m_00;
    unsigned int m_04;
    unsigned int m_08;
    unsigned int m_0c;
    unsigned int m_10;
    unsigned int m_14;
    unsigned int m_18;
    unsigned int m_1c;
    unsigned int m_20;
};

struct OutBuf
{
    unsigned int m_00;
    unsigned int m_04;
    unsigned int m_08;
    unsigned int m_0c;
    unsigned int m_10;
    unsigned int m_14;
    unsigned int m_18;
    unsigned int m_1c;
    unsigned int m_20;
};

extern unsigned char DAT_011c5cb4;
extern int DAT_011dea3c;
extern unsigned char DAT_011a9448;

struct VirtHolder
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
    virtual void vfn_00a();
    virtual void vfn_00b();
    virtual void vfn_00c();
    virtual void vfn_00d();
    virtual void vfn_00e();
    virtual void vfn_00f();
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
    virtual void vfn_01a();
    virtual void vfn_01b();
    virtual void vfn_01c();
    virtual void vfn_01d();
    virtual void vfn_01e();
    virtual void vfn_01f();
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
    virtual void vfn_02a();
    virtual void vfn_02b();
    virtual void vfn_02c();
    virtual void vfn_02d();
    virtual void vfn_02e();
    virtual void vfn_02f();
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
    virtual void vfn_03a();
    virtual void vfn_03b();
    virtual void vfn_03c();
    virtual void vfn_03d();
    virtual void vfn_03e();
    virtual void vfn_03f();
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
    virtual void vfn_04a();
    virtual void vfn_04b();
    virtual void vfn_04c();
    virtual void vfn_04d();
    virtual void vfn_04e();
    virtual void vfn_04f();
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
    virtual void vfn_05a();
    virtual void vfn_05b();
    virtual void vfn_05c();
    virtual void vfn_05d();
    virtual void vfn_05e();
    virtual void vfn_05f();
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
    virtual void vfn_06a();
    virtual void vfn_06b();
    virtual void vfn_06c();
    virtual void vfn_06d();
    virtual void vfn_06e();
    virtual void vfn_06f();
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
    virtual void vfn_07a();
    virtual void vfn_07b();
    virtual void vfn_07c();
    virtual void vfn_07d();
    virtual void vfn_07e();
    virtual void vfn_07f();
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
    virtual void vfn_08a();
    virtual void vfn_08b();
    virtual void vfn_08c();
    virtual void vfn_08d();
    virtual void vfn_08e();
    virtual void vfn_08f();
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
    virtual void vfn_09a();
    virtual void vfn_09b();
    virtual void vfn_09c();
    virtual void vfn_09d();
    virtual void vfn_09e();
    virtual void vfn_09f();
    virtual void vfn_0a0();
    virtual void vfn_0a1();
    virtual void vfn_0a2();
    virtual void vfn_0a3();
    virtual void vfn_0a4();
    virtual void vfn_0a5();
    virtual void vfn_0a6();
    virtual void vfn_0a7();
    virtual void vfn_0a8();
    virtual void vfn_0a9();
    virtual void vfn_0aa();
    virtual void vfn_0ab();
    virtual void vfn_0ac();
    virtual void vfn_0ad();
    virtual void vfn_0ae();
    virtual void vfn_0af();
    virtual void vfn_0b0();
    virtual void vfn_0b1();
    virtual void vfn_0b2();
    virtual void vfn_0b3();
    virtual void vfn_0b4();
    virtual void vfn_0b5();
    virtual void vfn_0b6();
    virtual void vfn_0b7();
    virtual void vfn_0b8();
    virtual void vfn_0b9();
    virtual void vfn_0ba();
    virtual void vfn_0bb();
    virtual void vfn_0bc();
    virtual void vfn_0bd();
    virtual void vfn_0be();
    virtual void vfn_0bf();
    virtual void vfn_0c0();
    virtual void vfn_0c1();
    virtual void vfn_0c2();
    virtual void vfn_0c3();
    virtual void vfn_0c4();
    virtual void vfn_0c5();
    virtual void vfn_0c6();
    virtual void vfn_0c7();
    virtual void vfn_0c8();
    virtual void vfn_0c9();
    virtual void vfn_0ca();
    virtual void vfn_0cb();
    virtual void vfn_0cc();
    virtual void vfn_0cd();
    virtual void vfn_0ce();
    virtual void vfn_0cf();
    virtual void vfn_0d0();
    virtual void vfn_0d1();
    virtual void vfn_0d2();
    virtual void vfn_0d3();
    virtual void vfn_0d4();
    virtual void vfn_0d5();
    virtual void vfn_0d6();
    virtual void vfn_0d7();
    virtual void vfn_0d8();
    virtual void vfn_0d9();
    virtual void vfn_0da();
    virtual void vfn_0db();
    virtual void vfn_0dc();
    virtual void vfn_0dd();
    virtual void vfn_0de();
    virtual void vfn_0df();
    virtual void vfn_0e0();
    virtual void vfn_0e1();
    virtual void vfn_0e2();
    virtual void vfn_0e3();
    virtual void vfn_0e4();
    virtual void vfn_0e5();
    virtual void vfn_0e6();
    virtual void vfn_0e7();
    virtual void vfn_0e8();
    virtual void vfn_0e9();
    virtual void vfn_0ea();
    virtual void vfn_0eb();
    virtual void vfn_0ec();
    virtual void vfn_0ed();
    virtual void vfn_0ee();
    virtual void vfn_0ef();
    virtual void vfn_0f0();
    virtual void vfn_0f1();
    virtual void vfn_0f2();
    virtual void vfn_0f3();
    virtual void vfn_0f4();
    virtual void vfn_0f5();
    virtual void vfn_0f6();
    virtual void vfn_0f7();
    virtual void vfn_0f8();
    virtual void vfn_0f9();
    virtual void vfn_0fa();
    virtual void vfn_0fb();
    virtual void vfn_0fc();
    virtual void vfn_0fd();
    virtual void vfn_0fe();
    virtual void vfn_0ff();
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
    virtual void vfn_10a();
    virtual void vfn_10b();
    virtual void vfn_10c();
    virtual void vfn_10d();
    virtual void vfn_10e();
    virtual void vfn_10f();
    virtual void vfn_110();
    virtual void vfn_111();
    virtual void vfn_112();
    virtual void vfn_113();
    virtual void vfn_114();
    virtual void vfn_115();
    virtual void vfn_116();
    virtual void vfn_117();
    virtual void vfn_118();
    virtual void vfn_119(int a);
};

struct ProcessHost
{
    void* FUN_008d8520();
    void* PlayerCharacter_Get3D_00950bb0(int a);
    void* NiNode_GetAtChecked(int i);
    void* TESObjectREFR_MultipleMatrixByRace(OutBuf* apRotIn, CopyBlob9* blob);
    void SetRotate_0043fa80(void* a);
    void TESNPC_InitLoadFaceGen(int apCharacter);
};

// @fnv 0x0060a890
// src: COMMUNITY 0x0060a890
// pdb: TESNPC::InitLoadFaceGen | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apCharacter
// pdb locals: p1stPerson, p1stNode, pskeleton, rot
void ProcessHost::TESNPC_InitLoadFaceGen(int apCharacter)
{
    CopyBlob9 blob;
    DAT_011c5cb4 = 1;
    ((VirtHolder*)((ProcessHost*)apCharacter)->FUN_008d8520())->vfn_119(apCharacter);
    DAT_011c5cb4 = 0;
    if (apCharacter == DAT_011dea3c)
    {
        OutBuf out;
        int x;
        int y;
        int p;
        x = (int)((ProcessHost*)DAT_011dea3c)->PlayerCharacter_Get3D_00950bb0(1);
        y = x != 0 ? x : 0;
        p = y != 0 ? (int)((ProcessHost*)y)->NiNode_GetAtChecked(0) : 0;
        blob = *(CopyBlob9*)&DAT_011a9448;
        if (p != 0)
        {
            ((ProcessHost*)p)->SetRotate_0043fa80(((ProcessHost*)DAT_011dea3c)->TESObjectREFR_MultipleMatrixByRace(&out, &blob));
        }
    }
}
}  // namespace fnv_0060a890

void __cdecl FUN_00ec7c56();

struct FaceCoordinateRange
{
    int referenceCount;
    int allocationCount;
    int stride;
    int* begin;
    int* end;
};

struct FaceCoordinateCursor
{
    int owner;
    int* current;
    bool ActorCause_IsValid();
    FaceCoordinateRange* FaceGenData_Iterator_FaceGenData_GetUnk00();
    FaceCoordinateCursor* Advance(int count);
};

// Checks the cursor is valid and that advancing by count stays within the range, then advances current by count and returns this.
// @fnv 0x0060b900
FaceCoordinateCursor* FaceCoordinateCursor::Advance(int count)
{
    if (!ActorCause_IsValid())
    {
        FUN_00ec7c56();
    }
    do
    {
    } while (false);

    if (current + count > FaceGenData_Iterator_FaceGenData_GetUnk00()->end || current + count < FaceGenData_Iterator_FaceGenData_GetUnk00()->begin)
    {
        FUN_00ec7c56();
    }
    do
    {
    } while (false);

    current += count;
    return this;
}

struct FaceSetting
{
    float* Setting_Float_00403e20();
};
extern FaceSetting DAT_011cb7a0;


void FUN_006521f0(void*);
void Object_ProcessState_00652fc0(float, void*, void*);
float BSFaceGenManager_GetFaceCoordAttribute(void*, int, int);
void BSFaceGenManager_SetFaceCoordAttribute(void*, int, int, float);
float FUN_005c5420();
float BSMAX_00404010(float, float);
float BSMIN(float, float);
void BSFaceGenManager_OffsetFaceGenCoord(void*, void*, void*, int);
bool BSFaceGenManager_CompareFaceGenCoord(void*, void*);
void BSFaceGenManager_CopyFaceGenCoord(void*, void*, int, int);
struct FaceMatrixLocal
{
    FaceMatrixLocal();
    ~FaceMatrixLocal();
    int field00;
    int field04;
    int field08;
    int field0c;
    int field10;
    int field14;
    int field18;
    int field1c;
};
struct HeadPointer
{
    HeadPointer& operator=(void*);
};
// Randomization is not declared by the shared TESNPC interface yet.
struct FaceNpc : TESNPC
{
    void RandomizeFace(bool, bool, bool);
};
// Builds a face matrix from the race data, randomizes age/shape/other values unless kept, clamps them, and applies the result to the head if it differs.
// @fnv 0x00601830
void FaceNpc::RandomizeFace(bool keepAge, bool keepShape, bool keepOther)
{
    FaceMatrixLocal source9[2][2];
    FaceMatrixLocal _result[2][2];
    float first2, second, value, other7;
    FUN_006521f0(_result);
    Object_ProcessState_00652fc0(*DAT_011cb7a0.Setting_Float_00403e20(), GetFormRace()->GetMeanFaceCoord(static_cast<SEX>(FUN_005f0cc0())), source9);
    first2 = BSFaceGenManager_GetFaceCoordAttribute(source9, 0, 0);
    second = BSFaceGenManager_GetFaceCoordAttribute(source9, 0, 1);
    if (keepAge)
        value = first2;
    else
        value = FUN_005c5420() * 50.0 + 15.0;
    other7 = second - (first2 - value);
    value = BSMIN(BSMAX_00404010(value, 15.0f), 65.0f);
    other7 = BSMIN(BSMAX_00404010(other7, 15.0f), 65.0f);
    BSFaceGenManager_SetFaceCoordAttribute(source9, 0, 0, value);
    BSFaceGenManager_SetFaceCoordAttribute(source9, 0, 1, other7);
    first2 = BSFaceGenManager_GetFaceCoordAttribute(source9, 1, 0);
    second = BSFaceGenManager_GetFaceCoordAttribute(source9, 1, 1);
    if (keepShape)
    {
        value = first2;
        other7 = second;
    }
    else
    {
        value = FUN_005c5420() * 4.0 - 2.0;
        other7 = second - (first2 - value);
    }
    value = BSMIN(BSMAX_00404010(value, -2.0f), 2.0f);
    other7 = BSMIN(BSMAX_00404010(other7, -2.0f), 2.0f);
    BSFaceGenManager_SetFaceCoordAttribute(source9, 1, 0, value);
    BSFaceGenManager_SetFaceCoordAttribute(source9, 1, 1, other7);
    if (!keepOther)
        SetHairLength(FUN_005c5420());
    BSFaceGenManager_OffsetFaceGenCoord(GetFormRace()->GetMeanFaceCoord(static_cast<SEX>(FUN_005f0cc0())), source9, _result, 0);
    if (BSFaceGenManager_CompareFaceGenCoord(_result, GetOffsetFaceCoord()))
    {
        BSFaceGenManager_CopyFaceGenCoord(_result, GetOffsetFaceCoord(), 0, 0);
        reinterpret_cast<HeadPointer&>(m_pkFaceGenTexture) = 0;
    }
}

#include <string.h>

struct NPCCompare : TESNPC
{
    bool TESForm_CompareAllComponents(TESForm*);
    bool IsDifferentFrom(TESForm* apCompare);
};
struct HeadPartCompare : HeadPartNode
{
    unsigned int FUN_005ae380();
    bool BSSimpleList_TESLevSpell_IsInList(GameForm*&);
};
bool __cdecl BSFaceGenManager_CompareFaceGenCoord(void*, void*);

// Compares this NPC against another TESNPC, returning true if any class, hair, head part, combat style or related field differs.
// @fnv 0x00603880
// pdb: TESNPC::Compare | TESNPC.obj | retail, vtable slot, high
// pdb params: apCompare
// pdb locals: phplist, pComp
bool NPCCompare::IsDifferentFrom(TESForm* apCompare)
{
    TESNPC* npc = dynamic_cast<TESNPC*>(apCompare);
    if (!npc)
        return true;
    if (TESForm_CompareAllComponents(npc))
        return true;
    if (memcmp(&data, npc->GetTextureManager(), sizeof(data)))
        return true;
    if (m_pClass != npc->TESActorBase::GetClass())
        return true;
    if (m_pHair != npc->GetHair())
        return true;
    if (m_fHairLength != npc->GetHairLength())
        return true;
    if (m_pEyes != npc->FUN_00602150())
        return true;
    if (iHairColor != npc->TESDataHandler_GetRegionList())
        return true;
    if (BSFaceGenManager_CompareFaceGenCoord(GetOffsetFaceCoord(),
                     npc->GetOffsetFaceCoord()))
        return true;
    if (static_cast<const TESActorBase*>(this)->GetCombatStyle() != static_cast<const TESActorBase*>(npc)->GetCombatStyle())
        return true;
    if (static_cast<const TESNPC*>(this)->GetBloodImpactMaterial() != static_cast<const TESNPC*>(npc)->GetBloodImpactMaterial())
        return true;
    if (reinterpret_cast<HeadPartCompare*>(InterfaceManager_GetVATSEffect())->FUN_005ae380() !=
        reinterpret_cast<HeadPartCompare*>(npc->InterfaceManager_GetVATSEffect())->FUN_005ae380())
        return true;
    HeadPartNode* node = reinterpret_cast<HeadPartNode*>(InterfaceManager_GetVATSEffect());
    while (node && !node->FUN_008256d0())
    {
        if (!reinterpret_cast<HeadPartCompare*>(npc->InterfaceManager_GetVATSEffect())->BSSimpleList_TESLevSpell_IsInList(*node->FUN_006815c0()))
            return true;
        node = node->FUN_00726070();
    }
    if (m_fGlyphExtent != npc->m_fGlyphExtent)
        return true;
    if (fWeight != npc->fWeight)
        return true;
    return false;
}

extern const char str_0104a714[], str_0104a704[], str_0104a6cc[], str_0104a694[], str_0104a660[];
int __cdecl FUN_004564f0(const char*, const char*, unsigned int);
int __cdecl BSsprintf(char*, unsigned int, const char*, ...);
struct FileName
{
    const char* FUN_00891170();
};
struct RaceID
{
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
};

// Extra texture-path helpers are still unit-specific; NPC storage is shared.
struct Target : TESNPC
{
    bool TESNPC_GetHeadPartModTextureFileName(const char*, char*, unsigned int);
    FileName* FUN_00484ee0();
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    RaceID* TESNPC_GetRace();
};
// @fnv 0x00604310
// src: COMMUNITY 0x00604310
// pdb: TESNPC::GetHeadPartModTextureFileName | TESNPC.obj | retail, upstream name already matches, high
// pdb params: aePart, apFileName, aiSize
// pdb locals: pmaster, imyID, iraceID, pfacenpc
bool Target::TESNPC_GetHeadPartModTextureFileName(const char* aePart, char* apFileName, unsigned int aiSize)
{
    if (m_pTemplateNPC)
    {
        Target* face = static_cast<Target*>(m_pTemplateNPC);
        while (face && face->GetCopyFrom())
            face = static_cast<Target*>(face->GetCopyFrom());
        return face->TESNPC_GetHeadPartModTextureFileName(aePart, apFileName, aiSize);
    }
    FileName* file = FUN_00484ee0();
    if (!file)
        return false;
    unsigned int npcID = GetHavokWorldObjectCountInSceneGraph_0084e3a0() & 0x00ffffffu;
    unsigned int raceID6 = TESNPC_GetRace()->GetHavokWorldObjectCountInSceneGraph_0084e3a0() & 0x00ffffffu;
    bool master = false;
    if (!FUN_004564f0(file->FUN_00891170(), str_0104a714, 6))
        master = true;
    if (reinterpret_cast<const TESActorBaseData*>(reinterpret_cast<const char*>(this) + 0x30)->GetCanBeAllRaces())
    {
        if (FUN_005f0cc0() == 1)
        {
            BSsprintf(apFileName, aiSize, str_0104a6cc, !master ? file->FUN_00891170() : str_0104a704, raceID6, npcID,
                         aePart);
        }
        else
        {
            BSsprintf(apFileName, aiSize, str_0104a694, !master ? file->FUN_00891170() : str_0104a704, raceID6, npcID,
                         aePart);
        }
    }
    else
    {
        BSsprintf(apFileName, aiSize, str_0104a660, !master ? file->FUN_00891170() : str_0104a704, npcID, aePart);
    }
    return true;
}

struct CopyNpc;

struct BaseFormRecord
{
    int tag;
    void CopyFromScriptableForm(BaseFormRecord*);
    void FUN_00481c80(BaseFormRecord*);
    void CopyFullNameFrom(BaseFormRecord*);
    void FUN_0047fb50(BaseFormRecord*);
    void FUN_004786e0(BaseFormRecord*);
    void CopyAttributesFromComponent(BaseFormRecord*);
    void CopyHealthForm(BaseFormRecord*);
    void TESSpellList_CopyComponent(BaseFormRecord*);
    void FUN_0047bdd0(BaseFormRecord*);
    void CopyAIData(BaseFormRecord*);
    void FUN_0047f2d0(BaseFormRecord*);
    void FUN_006ecd40(int);
    int FUN_00726070();
};

struct CopyPrefix
{

    virtual void slot0();

    virtual void slot1();

    virtual void slot2();

    virtual void slot3();

    virtual void slot4();

    virtual void slot5();

    virtual void slot6();

    virtual void slot7();

    virtual void slot8();

    virtual void slot9();

    virtual void slot10();

    virtual void slot11();

    virtual void slot12();

    virtual void slot13();

    virtual void slot14();

    virtual void slot15();

    virtual void slot16();

    virtual void slot17();

    virtual void slot18();

    virtual void slot19();

    virtual void slot20();

    virtual void slot21();

    virtual void slot22();

    virtual void slot23();

    virtual void slot24();

    virtual void slot25();

    virtual void slot26();

    virtual void slot27();

    virtual void slot28();

    virtual void slot29();

    virtual void slot30();

    virtual void slot31();

    virtual void slot32();

    virtual void slot33();

    virtual void slot34();

    virtual void slot35();

    virtual void slot36();

    virtual void slot37();

    virtual void slot38();

    virtual void slot39();

    virtual void slot40();

    virtual void slot41();

    virtual void slot42();

    virtual void slot43();

    virtual void slot44();

    virtual void slot45();

    virtual void slot46();

    virtual void slot47();

    virtual void slot48();

    virtual void slot49();

    virtual void slot50();

    virtual void slot51();

    virtual void slot52();

    virtual void slot53();

    virtual void slot54();

    virtual void slot55();

    virtual void slot56();

    virtual void slot57();

    virtual void slot58();

    virtual void slot59();

    virtual void slot60();

    virtual void slot61();

    virtual void slot62();

    virtual void slot63();

    virtual void slot64();

    virtual void slot65();

    virtual void slot66();

    virtual void slot67();

    virtual void slot68();

    virtual void slot69();

    virtual void slot70();

    virtual void slot71();

    virtual void slot72();

    virtual void slot73();

    virtual void slot74();

    virtual void slot75();

    virtual void slot76();

    virtual void slot77();

    virtual void slot78();

    virtual void slot79();

    virtual void slot80();

    virtual bool GetFemale();

    virtual void SetFemale(bool);

    virtual void slot83();

    virtual void slot84();

    virtual void slot85();

    virtual void slot86();

    virtual void slot87();

    virtual void slot88();

    virtual void slot89();

    virtual void slot90();

    virtual void slot91();

    virtual void slot92();

    virtual void slot93();

    virtual void slot94();

    virtual void slot95();

    virtual void slot96();

    virtual void slot97();

    virtual void* GetStyle();

    virtual void SetStyle(void*);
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

    int FUN_00401170();
};

struct CopyData
{

    virtual void slot0();

    virtual void slot1();

    virtual void slot2();

    virtual void slot3();

    virtual void Reset(int);

    virtual void slot5();

    virtual void slot6();

    virtual void slot7();

    virtual void slot8();

    virtual void slot9();

    virtual void slot10();

    virtual void slot11();

    virtual void slot12();

    virtual void slot13();

    virtual void slot14();

    virtual void slot15();

    virtual void slot16();

    virtual void slot17();

    virtual void slot18();

    virtual void slot19();

    virtual void slot20();

    virtual void slot21();

    virtual unsigned int GetValue();

    virtual void SetValue(unsigned int);

    virtual unsigned short GetStat();

    virtual float GetFactor();

    virtual int GetData();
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

    BaseFormRecord container;

    int unk038;

    int unk03c;

    BaseFormRecord touch;

    int unk044;

    int unk048;

    BaseFormRecord spell;

    int unk050;

    int unk054;

    int unk058;

    int unk05c;

    BaseFormRecord ai;

    int unk064;

    int unk068;

    int unk06c;

    int unk070;

    int unk074;

    int unk078;

    int unk07c;

    BaseFormRecord health;

    int unk084;

    BaseFormRecord attributes;

    int unk08c;

    int unk090;

    BaseFormRecord animation;

    int unk098;

    int unk09c;

    BaseFormRecord fullName;

    int unk0a4;

    int unk0a8;

    int unk0ac;

    int unk0b0;

    int unk0b4;

    int unk0b8;

    int unk0bc;

    int unk0c0;

    BaseFormRecord model;

    int unk0c8;

    int unk0cc;

    int unk0d0;

    BaseFormRecord destructible;

    int unk0d8;

    BaseFormRecord race;

    int unk0e0;

    unsigned char skills[14];
    unsigned char skillOffsets[14];

    void TESNPC_CopyFromTemplateForm(CopyPrefix*);

    CopyNpc* FUN_0059bb30();
    bool FUN_0047cdd0();
    bool FUN_0047cca0();
    bool FUN_0047cd40(int);
    unsigned int* FUN_00717e50();
    void FUN_0047dd30(unsigned int);
    int FUN_00441110();
    void FUN_0050f9a0(int);
    void FUN_0050f9c0(int);
    bool FUN_00461580(bool, bool);
    void FUN_0047dd50(bool, bool);
    void SetClampedValue(float);
    unsigned short GetRefCount_0047d3d0();
    void TESActorBaseData_SetBaseDisposition(unsigned short);
    unsigned short FUN_0047d370();
    void FUN_0047dfe0(unsigned short);
    bool FUN_00461560();
    void FUN_005d1070(bool);
    unsigned short GetCalcLevelMin_0047d390();
    void FUN_0047de40(unsigned short);
    unsigned short GetAnimGroupType_0047d3b0();
    void FUN_0047de70(unsigned short);
    unsigned short GetShortAtOffset12();
    void SetSpeedMult(unsigned short);
    void FUN_0047e010(unsigned short);
    void CopyFactionRanks(CopyData*);
    void FUN_007037c0(CopyNpc*);
    void FUN_0047cd90(unsigned short);
    void FUN_0047ccc0(bool);
};

struct CopyNpc : public CopyPrefix, public CopyData
{

    void TESBoundObject_CopyBoundData(CopyNpc*);
    void FUN_00603790(CopyNpc*);
    void SetClass(int);
    float TESNPC_GetHeight();
    void PlayerCharacter_SetTimeSinceLastAmmoRegenTick(float);
    float GetWeight();
    void TESNPC_SetWeight(float);
    int FUN_00502430();
    void InitAttributesAndSkills(int);
};

struct DefaultNpcValue
{
    int* FUN_006815c0();
};

struct DefaultNpcManager
{
    DefaultNpcValue* BGSProjectile_GetData();
    DefaultNpcValue* FUN_006130e0();
};

extern DefaultNpcManager* DAT_011c3f2c;

void FUN_00401460(void*, const void*, unsigned int);

CopyNpc* FindFirstNonActorBaseTemplate(CopyNpc*, unsigned short*);

// Copies selected fields from a source NPC (or a default fallback) into this record according to the active copy flags, then applies the template form.
// @fnv 0x00604ba0
// src: COMMUNITY 0x00604ba0
// pdb: TESNPC::CopyFromTemplateForm | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apForceTemplate
// pdb locals: defaultnpc, scompositeflags, pleveledtemplate, pactor, ptemplate, iflags, imyflags
void CopyData::TESNPC_CopyFromTemplateForm(CopyPrefix* apForceTemplate)
{

    CopyNpc* source9;
    CopyNpc* templateForm;

    {
        unsigned short flags;

        if (!FUN_0059bb30() && !apForceTemplate)
            return;

        {

            TESNPC fallback;

            source9 = 0;

            if (!FUN_0047cdd0())
                source9 = FUN_0059bb30();

            if (apForceTemplate && apForceTemplate->FUN_00401170() == 42)
                source9 = static_cast<CopyNpc*>(apForceTemplate);

            if (!source9)
            {

                source9 = reinterpret_cast<CopyNpc*>(&fallback);

                source9->race.FUN_006ecd40(*DAT_011c3f2c->BGSProjectile_GetData()->FUN_006815c0());

                source9->SetClass(*DAT_011c3f2c->FUN_006130e0()->FUN_006815c0());
            }
            else if (source9->FUN_0059bb30() && !source9->FUN_0047cca0())
                source9->Reset(0);

            if (FUN_0047cd40(9))
                model.CopyFromScriptableForm(source9 ? &source9->model : 0);

            if (FUN_0047cd40(8))
                container.FUN_00481c80(source9 ? &source9->container : 0);

            if (FUN_0047cd40(7))
            {

                fullName.CopyFullNameFrom(source9 ? &source9->fullName : 0);

                unsigned int ownFlags = *FUN_00717e50();
                ownFlags &= 0xef9f5df5;

                unsigned int sourceFlags4 = *source9->FUN_00717e50();
                sourceFlags4 &= 0x1060a20a;

                FUN_0047dd30(sourceFlags4 | ownFlags);
            }

            if (FUN_0047cd40(6))
            {

                animation.FUN_0047fb50(source9 ? &source9->animation : 0);

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))->TESBoundObject_CopyBoundData(source9);

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->SetValue(source9->GetValue());

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))->FUN_00603790(source9);

                destructible.FUN_004786e0(source9 ? &source9->destructible : 0);
            }

            if (FUN_0047cd40(0))
            {

                FUN_0050f9a0(source9->FUN_00441110());

                FUN_0050f9c0(source9->GetData());

                FUN_0047dd50(true, source9->FUN_00461580(true, true));

                race.FUN_006ecd40(source9->race.FUN_00726070());

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->PlayerCharacter_SetTimeSinceLastAmmoRegenTick(source9->TESNPC_GetHeight());

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->TESNPC_SetWeight(source9->GetWeight());

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->SetClass(source9->FUN_00502430());

                SetClampedValue(source9->GetFactor());

                TESActorBaseData_SetBaseDisposition(GetRefCount_0047d3d0());

                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->SetStyle(source9->GetStyle());
            }

            if (FUN_0047cd40(1))
            {

                FUN_0047dfe0(source9->FUN_0047d370());

                FUN_005d1070(source9->FUN_00461560());

                FUN_0047de40(source9->GetCalcLevelMin_0047d390());

                FUN_0047de70(source9->GetAnimGroupType_0047d3b0());

                attributes.CopyAttributesFromComponent(source9 ? &source9->attributes : 0);

                health.CopyHealthForm(source9 ? &source9->health : 0);

                SetSpeedMult(source9->GetShortAtOffset12());

                FUN_0047e010(source9->GetStat());

                FUN_00401460(skills, source9->skills, 14);

                FUN_00401460(skillOffsets, source9->skillOffsets, 14);

                if (FUN_00461560())
                    reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))->SetFemale(true);

                else
                    reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                        ->SetFemale(source9->GetFemale());
            }

            if (FUN_0047cd40(2))
                CopyFactionRanks(source9);

            if (FUN_0047cd40(3))
            {

                spell.TESSpellList_CopyComponent(source9 ? &source9->spell : 0);

                touch.FUN_0047bdd0(source9 ? &source9->touch : 0);
            }

            if (FUN_0047cd40(4))
                ai.CopyAIData(source9 ? &source9->ai : 0);

            if (FUN_0047cd40(5))
                ai.FUN_0047f2d0(source9 ? &source9->ai : 0);

            if (reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))->GetFemale())
                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix))
                    ->InitAttributesAndSkills(0);

            flags = 0;

            templateForm = FindFirstNonActorBaseTemplate(
                reinterpret_cast<CopyNpc*>(reinterpret_cast<char*>(this) - sizeof(CopyPrefix)), &flags);

            if (templateForm)
            {
                FUN_007037c0(templateForm);
                FUN_0047cd90(flags);
            }

            FUN_0047ccc0(true);
        }
    }
}

struct EqProcess
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void v0BC();
    virtual void v0C0();
    virtual void v0C4();
    virtual void v0C8();
    virtual void v0CC();
    virtual void v0D0();
    virtual void v0D4();
    virtual void v0D8();
    virtual void v0DC();
    virtual void v0E0();
    virtual void v0E4();
    virtual void v0E8();
    virtual void v0EC();
    virtual void v0F0();
    virtual void v0F4();
    virtual void v0F8();
    virtual void v0FC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14C();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15C();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16C();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17C();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18C();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19C();
    virtual void v1A0();
    virtual void v1A4();
    virtual void v1A8();
    virtual void v1AC();
    virtual void v1B0();
    virtual void v1B4();
    virtual void v1B8();
    virtual void v1BC();
    virtual void v1C0();
    virtual void v1C4();
    virtual void v1C8();
    virtual void v1CC();
    virtual void v1D0();
    virtual void v1D4();
    virtual void v1D8();
    virtual void v1DC();
    virtual void v1E0();
    virtual void v1E4();
    virtual void v1E8();
    virtual void v1EC();
    virtual void v1F0();
    virtual void v1F4();
    virtual void v1F8();
    virtual void v1FC();
    virtual void v200();
    virtual void v204();
    virtual void v208();
    virtual void v20C();
    virtual void v210();
    virtual void v214();
    virtual void v218();
    virtual void v21C();
    virtual void v220();
    virtual void v224();
    virtual void v228();
    virtual void v22C();
    virtual void v230();
    virtual void v234();
    virtual void v238();
    virtual void v23C();
    virtual void v240();
    virtual void v244();
    virtual void v248();
    virtual void v24C();
    virtual void v250();
    virtual void v254();
    virtual void v258();
    virtual void v25C();
    virtual void v260();
    virtual void v264();
    virtual void v268();
    virtual void v26C();
    virtual void v270();
    virtual void v274();
    virtual void v278();
    virtual void v27C();
    virtual void v280();
    virtual void v284();
    virtual void v288();
    virtual void v28C();
    virtual void v290();
    virtual void v294();
    virtual void v298();
    virtual void v29C();
    virtual void v2A0();
    virtual void v2A4();
    virtual void v2A8();
    virtual void v2AC();
    virtual void v2B0();
    virtual void v2B4();
    virtual void v2B8();
    virtual void v2BC();
    virtual void v2C0();
    virtual void v2C4();
    virtual void v2C8();
    virtual void v2CC();
    virtual void v2D0();
    virtual void v2D4();
    virtual void v2D8();
    virtual void v2DC();
    virtual void v2E0();
    virtual void v2E4();
    virtual void v2E8();
    virtual void v2EC();
    virtual void v2F0();
    virtual void v2F4();
    virtual void v2F8();
    virtual void v2FC();
    virtual void v300();
    virtual void v304();
    virtual void v308();
    virtual void v30C();
    virtual void v310();
    virtual void v314();
    virtual void v318();
    virtual void v31C();
    virtual void v320();
    virtual void v324();
    virtual void v328();
    virtual void v32C();
    virtual void v330();
    virtual void v334();
    virtual void v338();
    virtual void v33C();
    virtual void v340();
    virtual void v344();
    virtual void v348();
    virtual void v34C();
    virtual void v350();
    virtual void v354();
    virtual void v358();
    virtual void v35C();
    virtual void v360();
    virtual void v364();
    virtual void v368();
    virtual void v36C();
    virtual void v370();
    virtual void v374();
    virtual void v378();
    virtual void v37C();
    virtual void v380();
    virtual void v384();
    virtual void v388();
    virtual void v38C();
    virtual void v390();
    virtual void v394();
    virtual void v398();
    virtual void v39C();
    virtual void v3A0();
    virtual void v3A4();
    virtual void v3A8();
    virtual void v3AC();
    virtual void v3B0();
    virtual void v3B4();
    virtual void v3B8();
    virtual void v3BC();
    virtual void v3C0();
    virtual void v3C4();
    virtual void v3C8();
    virtual void v3CC();
    virtual void v3D0();
    virtual void v3D4();
    virtual void v3D8();
    virtual void v3DC();
    virtual void v3E0();
    virtual void v3E4();
    virtual void v3E8();
    virtual void v3EC();
    virtual void v3F0();
    virtual void v3F4();
    virtual void v3F8();
    virtual void v3FC();
    virtual void v400();
    virtual void v404();
    virtual void v408();
    virtual void v40C();
    virtual void v410();
    virtual void v414();
    virtual void v418();
    virtual void v41C();
    virtual void v420();
    virtual void v424();
    virtual void v428();
    virtual void v42C();
    virtual void v430();
    virtual void v434();
    virtual void v438();
    virtual void v43C();
    virtual void v440();
    virtual void v444();
    virtual void v448();
    virtual void v44C();
    virtual void v450();
    virtual void v454();
    virtual void v458();
    virtual void v45C();
    virtual void v460();
    virtual void v464();
    virtual void SetPaused(bool abPaused);
    virtual void v46C();
    virtual void Resume();
};
struct EqNode
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void vBC();
    void UpdateProperties();
    void NiAVObject_Update(const struct EqUpdateData& kData);
};
struct EqUpdateData
{
    float fTime;
    int iUnk04;
    int iUnk08;
    EqUpdateData(float afTime, int aiUnk04, int aiUnk08);
};
struct EqRef
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00C();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01C();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02C();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03C();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04C();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05C();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06C();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07C();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08C();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09C();
    virtual void v0A0();
    virtual void v0A4();
    virtual void v0A8();
    virtual void v0AC();
    virtual void v0B0();
    virtual void v0B4();
    virtual void v0B8();
    virtual void v0BC();
    virtual void v0C0();
    virtual void v0C4();
    virtual void v0C8();
    virtual void v0CC();
    virtual void v0D0();
    virtual void v0D4();
    virtual void v0D8();
    virtual void v0DC();
    virtual void v0E0();
    virtual void v0E4();
    virtual void v0E8();
    virtual void v0EC();
    virtual void v0F0();
    virtual void v0F4();
    virtual void v0F8();
    virtual void v0FC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14C();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15C();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16C();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17C();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18C();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19C();
    virtual void v1A0();
    virtual void v1A4();
    virtual void v1A8();
    virtual void v1AC();
    virtual void v1B0();
    virtual void v1B4();
    virtual void v1B8();
    virtual void v1BC();
    virtual void v1C0();
    virtual void v1C4();
    virtual void v1C8();
    virtual void v1CC();
    virtual EqNode* Get3D();
};
struct EqActor : EqRef
{
    EqProcess* FUN_008d8520();
};
struct EqInventory
{
    void FUN_004ab250(int apRace, bool aeSex);
    void BipedAnim_LoadBipedParts(int abForceLoadImmediate);
};
struct EqItemList
{
    unsigned int FUN_0044ddc0();
    int* BSSimpleArray_NiAVObject_1024_GetAt(unsigned int auiIndex);
};
struct EqSimpleList
{
    int FUN_00726070();
};

struct FUN_00605e70_Owner
{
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
    int iFlags;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    int unk0D0;
    int unk0D4;
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    EqSimpleList kList;

    void FUN_006061b0(EqRef* apRef, EqInventory* apInventory, int aiItem);
    void UpdateFaceGenHairVisibility(EqRef* apRef, int apNode);
    void TESNPC_LoadObjectArray(EqRef* apRef, EqInventory* apBipedAnim, EqItemList* apObjectArray);
};

// Applies the list count to the inventory, pauses the actor's process, processes each item, resumes the process, and updates the 3D node.
// @fnv 0x00605e70
// src: XBOX_DEBUG_PDB 0x00605e70
// pdb: TESNPC::LoadObjectArray | TESNPC.obj | debug, call graph, high
// pdb params: apRef, apBipedAnim, apObjectArray
// pdb locals: tempAutoEvent, pactor, p3D, i, pboundObject, UpdateData
void FUN_00605e70_Owner::TESNPC_LoadObjectArray(EqRef* apRef, EqInventory* apBipedAnim, EqItemList* apObjectArray)
{
    EqNode* pNode;
    EqActor* pActor6;
    unsigned int i4;
    int iItem7;

    apBipedAnim->FUN_004ab250(kList.FUN_00726070(), (iFlags & 1) ? 1 : 0);
    pActor6 = static_cast<EqActor*>(apRef);
    if (pActor6 && pActor6->FUN_008d8520())
        pActor6->FUN_008d8520()->SetPaused(true);

    for (i4 = 0; i4 < apObjectArray->FUN_0044ddc0(); i4++)
    {
        iItem7 = *apObjectArray->BSSimpleArray_NiAVObject_1024_GetAt(i4);
        FUN_006061b0(apRef, apBipedAnim, iItem7);
    }

    UpdateFaceGenHairVisibility(apRef, 0);
    if (pActor6 && pActor6->FUN_008d8520())
        pActor6->FUN_008d8520()->Resume();

    apBipedAnim->BipedAnim_LoadBipedParts(1);
    pNode = apRef->Get3D();
    if (pNode)
    {
        pNode->UpdateProperties();
        pNode->vBC();
        EqUpdateData kData(0.0f, 0, 0);
        pNode->NiAVObject_Update(kData);
    }
}

// Additional call contracts and named object fields used by this routine.
struct FaceObject;
struct FaceCloneProcess
{
    void* cloneMap;
    void* processMap;
    void* stringMap;
    unsigned int copyType;
    float scale;
    unsigned int flags;
    void* context;
    FaceCloneProcess(float);
    ~FaceCloneProcess();
};
struct FaceGeometryData
{
    void FUN_00a5d510(NiPointer<NiAVObject>&);
};
struct FaceSkinData
{
    unsigned int FUN_008041a0();
};
struct FaceExtraModel
{
    NiSkinInstance* BSFaceGenModel_GetSkinInstance();
};
struct FaceExtraData
{
    virtual void slot000();
    virtual void slot004();
    virtual void slot008();
    virtual void slot00c();
    virtual void slot010();
    virtual void slot014();
    virtual void slot018();
    virtual void slot01c();
    virtual void slot020();
    virtual void slot024();
    virtual void slot028();
    virtual void slot02c();
    virtual void slot030();
    virtual void slot034();
    virtual void slot038();
    virtual void slot03c();
    virtual void slot040();
    virtual void slot044();
    virtual void slot048();
    virtual void slot04c();
    virtual void slot050();
    virtual void slot054();
    virtual void slot058();
    virtual void slot05c();
    virtual void slot060();
    virtual void slot064();
    virtual void slot068();
    virtual void slot06c();
    virtual void slot070();
    virtual void slot074();
    virtual void slot078();
    virtual void slot07c();
    virtual void slot080();
    virtual void slot084();
    virtual void slot088();
    virtual void slot08c();
    virtual void slot090();
    virtual FaceExtraModel* GetModelFilePath();
};
struct FaceObject
{
    virtual void slot000();
    virtual void slot004();
    virtual void slot008();
    virtual FaceObject* IsSceneNode();
    virtual void slot010();
    virtual void slot014();
    virtual void slot018();
    virtual FaceObject* IsTriBasedGeom();
    virtual void slot020();
    virtual void slot024();
    virtual void slot028();
    virtual void slot02c();
    virtual void slot030();
    virtual void slot034();
    virtual void slot038();
    virtual void slot03c();
    virtual void slot040();
    virtual void slot044();
    virtual void slot048();
    virtual void slot04c();
    virtual void slot050();
    virtual void slot054();
    virtual void slot058();
    virtual void slot05c();
    virtual void slot060();
    virtual void slot064();
    virtual void slot068();
    virtual void slot06c();
    virtual void slot070();
    virtual void slot074();
    virtual void slot078();
    virtual void slot07c();
    virtual void slot080();
    virtual void slot084();
    virtual void slot088();
    virtual void slot08c();
    virtual void slot090();
    virtual FaceExtraModel* GetModelFilePath();
    virtual void slot098();
    virtual void slot09c();
    virtual void slot0a0();
    virtual void slot0a4();
    virtual void slot0a8();
    virtual void slot0ac();
    virtual void slot0b0();
    virtual void UpdateAnimation(float, bool, bool, bool, bool, bool);
    virtual void slot0b8();
    virtual void slot0bc();
    virtual void slot0c0();
    virtual void slot0c4();
    virtual void slot0c8();
    virtual void slot0cc();
    virtual void SetActive(bool);
    virtual void slot0d4();
    virtual void SetEnabled(bool, bool);
    virtual void AttachChildInAvailableSlot(FaceObject*, bool);
    virtual void slot0e0();
    virtual void SetGeometryData(NiAVObject*);
    virtual void slot0e8();
    virtual void slot0ec();
    virtual void slot0f0();
    virtual void slot0f4();
    virtual void slot0f8();
    virtual void slot0fc();
    virtual FaceObject* GetFaceAnimation();
    virtual void SetFaceAnimation(FaceObject*);
    virtual void slot108();
    virtual void slot10c();
    virtual void slot110();
    virtual void SetFlag114(bool);
    virtual void slot118();
    virtual void SetFlag11c(bool);
    virtual void slot120();
    virtual void slot124();
    virtual void AttachTo(FaceObject*, bool);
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
    TESObjectREFR* owner;
    unsigned int FUN_0043b480();
    FaceObject* GetAt(unsigned int);
    unsigned int FUN_00726070();
    FaceObject* FUN_00a5d2c0(FaceCloneProcess&);
    FaceGeometryData* NiGeometry_GetModelData();
    NiSkinInstance* NiGeometry_GetSkinInstance();
    FaceObject* BSFaceGenAnimationData_CreateCopyBS();
    void NiAVObject_SetTranslate(const NiPoint3&);
    void SetRotate_0043fa80(const void*);
    void Update(const NiUpdateData&);
};
struct FacePointerCompare
{
    bool FUN_0052aa80(FaceObject*) const;
};
struct HeadBipedLookup
{
    FaceObject* FUN_004ab230(int);
};
struct HeadPlayerCheck
{
    bool PlayerCharacter_Is1stPersonBiped(NiPointer<BipedAnim>*);
};
struct HeadRefCalls
{
    virtual void slot000();
    virtual void slot004();
    virtual void slot008();
    virtual void slot00c();
    virtual void slot010();
    virtual void slot014();
    virtual void slot018();
    virtual void slot01c();
    virtual void slot020();
    virtual void slot024();
    virtual void slot028();
    virtual void slot02c();
    virtual void slot030();
    virtual void slot034();
    virtual void slot038();
    virtual void slot03c();
    virtual void slot040();
    virtual void slot044();
    virtual void slot048();
    virtual void slot04c();
    virtual void slot050();
    virtual void slot054();
    virtual void slot058();
    virtual void slot05c();
    virtual void slot060();
    virtual void slot064();
    virtual void slot068();
    virtual void slot06c();
    virtual void slot070();
    virtual void slot074();
    virtual void slot078();
    virtual void slot07c();
    virtual void slot080();
    virtual void slot084();
    virtual void slot088();
    virtual void slot08c();
    virtual void slot090();
    virtual void slot094();
    virtual void slot098();
    virtual void slot09c();
    virtual void slot0a0();
    virtual void slot0a4();
    virtual void slot0a8();
    virtual void slot0ac();
    virtual void slot0b0();
    virtual void slot0b4();
    virtual void slot0b8();
    virtual void slot0bc();
    virtual void slot0c0();
    virtual void slot0c4();
    virtual void slot0c8();
    virtual void slot0cc();
    virtual void slot0d0();
    virtual void slot0d4();
    virtual void slot0d8();
    virtual void slot0dc();
    virtual void slot0e0();
    virtual void slot0e4();
    virtual void slot0e8();
    virtual void slot0ec();
    virtual void slot0f0();
    virtual void slot0f4();
    virtual void slot0f8();
    virtual void slot0fc();
    virtual void slot100();
    virtual void slot104();
    virtual void slot108();
    virtual void slot10c();
    virtual void slot110();
    virtual void slot114();
    virtual void slot118();
    virtual void slot11c();
    virtual void slot120();
    virtual void slot124();
    virtual void slot128();
    virtual void slot12c();
    virtual void slot130();
    virtual void slot134();
    virtual void slot138();
    virtual void slot13c();
    virtual void slot140();
    virtual void slot144();
    virtual void slot148();
    virtual void slot14c();
    virtual void slot150();
    virtual void slot154();
    virtual void slot158();
    virtual void slot15c();
    virtual void slot160();
    virtual void slot164();
    virtual void slot168();
    virtual void slot16c();
    virtual void slot170();
    virtual void slot174();
    virtual void slot178();
    virtual void slot17c();
    virtual void slot180();
    virtual void slot184();
    virtual void slot188();
    virtual void slot18c();
    virtual void slot190();
    virtual void slot194();
    virtual void slot198();
    virtual void slot19c();
    virtual void slot1a0();
    virtual void slot1a4();
    virtual void slot1a8();
    virtual int HasNodeA(FaceObject*);
    virtual int HasNodeB(FaceObject*);
    virtual void slot1b4();
    virtual void slot1b8();
    virtual void slot1bc();
    virtual void slot1c0();
    virtual void slot1c4();
    virtual void slot1c8();
    virtual void slot1cc();
    virtual void slot1d0();
    virtual void slot1d4();
    virtual void slot1d8();
    virtual void slot1dc();
    virtual void slot1e0();
    virtual ActorAnimData* GetAnimData();
};
struct HeadRaceCalls
{
    void CreateFaceGenNodes(FaceObject*&, FaceObject*&, TESNPC*, bool, bool, bool);
};
struct HeadMatrix
{
    float m[3][3];
    HeadMatrix();
};
int __cdecl FUN_00651b30();
bool __cdecl BSFaceGenManager_GetUseFaceGenHeads();
void __cdecl AddObjectToPaletteRecursive(FaceObject*, NiAVObjectPalette*);
struct HeadNPC : TESNPC
{
    void TESNPC_LinearFaceGenHeadLoad(TESObjectREFR* ref, NiPointer<BipedAnim>* apBipedAnim);
};

// Creates and attaches the NPC head and duplicate head face geometry to the biped head node, cloning face data and updating the face animation.
// @fnv 0x00606820
// src: XBOX_PDB 0x00606820
// pdb: TESNPC::LinearFaceGenHeadLoad | TESNPC.obj | retail, string-set bridge, high
// pdb params: apRef, apBipedAnim
// pdb locals: spTempObject, ppal, pobjTemp, pHeadNode, matrot, pnodeBase, ptmpPal, UpdateData, spskinpart, pfaceBiped, panimdata, spdata, pobjTemp2, pfaceSkinned, ichild, pgeom, ichildcount, cloneData, pextraModel, pskinModel, pskinNew, pbones, ibonecount, ibone ...
void HeadNPC::TESNPC_LinearFaceGenHeadLoad(TESObjectREFR* ref, NiPointer<BipedAnim>* apBipedAnim)
{
    NiPointer<NiAVObject> copiedData(0);
    if (FUN_00651b30() && (BipedAnim*)*apBipedAnim && BSFaceGenManager_GetUseFaceGenHeads() &&
        (ref != (TESObjectREFR*)DAT_011dea3c || !((HeadPlayerCheck*)DAT_011dea3c)->PlayerCharacter_Is1stPersonBiped(apBipedAnim)))
    {
        FaceObject* node1_2 = (FaceObject*)ref->Get3DSimple();
        FaceObject* aNode2 = 0;
        if (node1_2)
            aNode2 = node1_2->IsSceneNode();
        FaceObject* bipedNodeB = ((HeadBipedLookup*)apBipedAnim)->FUN_004ab230(0);
        HeadMatrix a;
        NiAVObjectPalette* p = 0;
        if (((HeadRefCalls*)ref)->GetAnimData() && ((HeadRefCalls*)ref)->GetAnimData()->GetControllerManager_00496940())
            p = ((HeadRefCalls*)ref)->GetAnimData()->GetControllerManager_00496940()->GetStringAtOffset();
        NiAVObjectPalette* f = p;
        if (bipedNodeB && aNode2)
        {
            if (!((HeadRefCalls*)ref)->HasNodeA(bipedNodeB) && !((HeadRefCalls*)ref)->HasNodeB(bipedNodeB))
            {
                FaceObject* node9 = 0;
                FaceObject* bipedNodeVal = 0;
                FaceObject* nodeB = 0;
                NiPointer<NiAVObject> bipedNode_2(0);
                NiPointer<NiAVObject> aBipedNode(0);
                unsigned int count_2;
                unsigned int index4;
                FaceObject* node7_2;
                FaceObject* aNode5;
                if ((BSFaceGenNiNode*)m_pkPrimaryFaceGenNode)
                {
                    if ((BSFaceGenNiNode*)m_pkSecondaryFaceGenNode &&
                        ((FaceObject*)(BSFaceGenNiNode*)m_pkSecondaryFaceGenNode)->FUN_00726070() <= 1)
                        node9 = (FaceObject*)(BSFaceGenNiNode*)m_pkPrimaryFaceGenNode;
                    else
                    {
                        FaceCloneProcess cloning(1.0f);
                        node9 = ((FaceObject*)(BSFaceGenNiNode*)m_pkPrimaryFaceGenNode)->FUN_00a5d2c0(cloning);
                    }
                    count_2 = node9->FUN_0043b480();
                    for (index4 = 0; index4 < count_2; index4++)
                    {
                        node7_2 = node9->GetAt(index4);
                        aNode5 = node7_2 ? node7_2->IsTriBasedGeom() : 0;
                        if (aNode5 && ((FacePointerCompare*)&m_pkPrimaryFaceGenNode)->FUN_0052aa80(node9))
                        {
                            aNode5->NiGeometry_GetModelData()->FUN_00a5d510(copiedData);
                            bipedNode_2 = (NiAVObject*)copiedData;
                            if ((NiAVObject*)bipedNode_2)
                                aNode5->SetGeometryData((NiAVObject*)bipedNode_2);
                        }
                    }
                    if (((FacePointerCompare*)&m_pkPrimaryFaceGenNode)->FUN_0052aa80(node9))
                    {
                        nodeB = node9->GetFaceAnimation()->BSFaceGenAnimationData_CreateCopyBS();
                        if (nodeB)
                            node9->SetFaceAnimation(nodeB);
                    }
                }
                if ((BSFaceGenNiNode*)m_pkSecondaryFaceGenNode)
                {
                    if (((FaceObject*)(BSFaceGenNiNode*)m_pkSecondaryFaceGenNode)->FUN_00726070() <= 1)
                        bipedNodeVal = (FaceObject*)(BSFaceGenNiNode*)m_pkSecondaryFaceGenNode;
                    else
                    {
                        FaceCloneProcess cloning(1.0f);
                        bipedNodeVal = ((FaceObject*)(BSFaceGenNiNode*)m_pkSecondaryFaceGenNode)->FUN_00a5d2c0(cloning);
                    }
                    count_2 = bipedNodeVal->FUN_0043b480();
                    for (index4 = 0; index4 < count_2; index4++)
                    {
                        node7_2 = bipedNodeVal->GetAt(index4);
                        aNode5 = node7_2 ? node7_2->IsTriBasedGeom() : 0;
                        if (aNode5)
                        {
                            if (((FacePointerCompare*)&m_pkSecondaryFaceGenNode)->FUN_0052aa80(bipedNodeVal))
                            {
                                aNode5->NiGeometry_GetModelData()->FUN_00a5d510(copiedData);
                                bipedNode_2 = (NiAVObject*)copiedData;
                                if ((NiAVObject*)bipedNode_2)
                                    aNode5->SetGeometryData((NiAVObject*)bipedNode_2);
                            }
                            if (aNode5->NiGeometry_GetSkinInstance() && aNode5->NiGeometry_GetSkinInstance()->GetControllers())
                            {
                                FaceExtraData* extra = (FaceExtraData*)BSFaceGenManager_GetFaceGenModelExtraData((NiTriBasedGeom*)aNode5);
                                if (extra && extra->GetModelFilePath() && extra->GetModelFilePath()->BSFaceGenModel_GetSkinInstance())
                                {
                                    NiSkinInstance* l = extra->GetModelFilePath()->BSFaceGenModel_GetSkinInstance();
                                    NiSkinInstance* k = aNode5->NiGeometry_GetSkinInstance();
                                    FaceObject** ba = l->FUN_00825c00();
                                    unsigned int b = reinterpret_cast<FaceSkinData*>(l->GetSkinData())->FUN_008041a0();
                                    for (unsigned int j = 0; j < b; j++)
                                        k->SetBone(j, ba[j]);
                                }
                                else
                                {
                                    Warning(
                                        "MODELS: Could not correctly handle skinning for duplicate NPC \"%s\" (%08X).",
                                        GetName(), GetFormID());
                                }
                                ((FaceGeometryData*)aNode5->NiGeometry_GetSkinInstance()->GetControllers())->FUN_00a5d510(copiedData);
                                aBipedNode = (NiAVObject*)copiedData;
                                if ((NiAVObject*)aBipedNode)
                                    aNode5->NiGeometry_GetSkinInstance()->BSMultiBound_SetShape((NiSkinInstance*)(NiAVObject*)aBipedNode);
                            }
                        }
                    }
                    if (((FacePointerCompare*)&m_pkSecondaryFaceGenNode)->FUN_0052aa80(bipedNodeVal))
                    {
                        if (!nodeB)
                        {
                            nodeB = bipedNodeVal->GetFaceAnimation()->BSFaceGenAnimationData_CreateCopyBS();
                            if (nodeB)
                                bipedNodeVal->SetFaceAnimation(nodeB);
                        }
                        else
                            bipedNodeVal->SetFaceAnimation(nodeB);
                    }
                }
                if (!(BSFaceGenNiNode*)m_pkPrimaryFaceGenNode && !(BSFaceGenNiNode*)m_pkSecondaryFaceGenNode &&
                    GetFormRace())
                {
                    bool female = false;
                    ((HeadRaceCalls*)GetFormRace())
                        ->CreateFaceGenNodes(node9, bipedNodeVal, this, female, false, false);
                    m_usLastRace = GetFormRace()->GetFaceCoordNum_00607350();
                    m_pkPrimaryFaceGenNode = (BSFaceGenNiNode*)node9;
                    m_pkSecondaryFaceGenNode = (BSFaceGenNiNode*)bipedNodeVal;
                }
                if (!node9 && !bipedNodeVal)
                    Warning("MODELS: Cannot create a head for an NPC (%d) (no race or bad race data).", GetFormID());
                if (node9)
                {
                    if (node9->GetFaceAnimation() && ref->GetHealth() <= 0.0)
                    {
                        node9->GetFaceAnimation()->SetEnabled(true, true);
                        node9->GetFaceAnimation()->SetActive(true);
                    }
                    node9->SetFlag114(true);
                    node9->SetFlag11c(true);
                    node9->NiAVObject_SetTranslate(NiPoint3_ZERO);
                    node9->SetRotate_0043fa80(&DAT_011a9448);
                    bipedNodeB->AttachChildInAvailableSlot(node9, true);
                    node9->owner = ref;
                    AddObjectToPaletteRecursive(node9, f);
                }
                if (bipedNodeVal)
                {
                    a = *(HeadMatrix*)&DAT_011a9448;
                    bipedNodeVal->SetFlag114(node9 == 0);
                    bipedNodeVal->SetFlag11c(node9 == 0);
                    bipedNodeVal->NiAVObject_SetTranslate(NiPoint3_ZERO);
                    aNode2->AttachChildInAvailableSlot(bipedNodeVal, true);
                    bipedNodeVal->owner = ref;
                    AddObjectToPaletteRecursive(bipedNodeVal, f);
                    bipedNodeVal->AttachTo(aNode2, true);
                }
                nodeB = node9 ? node9->GetFaceAnimation() : 0;
                if (!nodeB)
                    nodeB = bipedNodeVal ? bipedNodeVal->GetFaceAnimation() : 0;
                if (nodeB)
                    nodeB->UpdateAnimation(0.0f, true, true, true, true, false);
            }
            NiUpdateData update(0.0f, false, false);
            aNode2->Update(update);
        }
        else
            Warning("MODELS: Cannot create a head for an NPC (%d) that does not have a biped-head node.", GetFormID());
    }
}

struct TESNPCFaceSerialization : public TESNPC
{
    void SerializeFaceGenData(int);
};

// @fnv 0x00609d60
// pdb: TESNPC::SaveFaceGen | TESNPC.obj | debug, object-file gap fill, medium
// pdb params: apCharacter
// pdb locals: ieyeID, bfemale, ihairID, iraceID, i, j, inumrows, inumcolumns, k, l, foffset
void TESNPCFaceSerialization::SerializeFaceGenData(int unused)
{
    unsigned int i2 = 0;
    for (; i2 < 2; ++i2)
    {
        unsigned int j = 0;
        for (; j < 2; ++j)
        {
            unsigned int rows = this->m_kFaceGenCoordinates[i2][j].NiAVObject_GetParent();
            unsigned int cols = this->m_kFaceGenCoordinates[i2][j].FUN_00441110();
            unsigned int row = 0;
            for (; row < rows; ++row)
            {
                unsigned int col = 0;
                for (; col < cols; ++col)
                {
                    float value = *reinterpret_cast<FaceGenCoordinateBasis*>(&m_kFaceGenCoordinates[i2][j])->ForwardCall_0060b370(row, col).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt();
                    ((PC7d*)this)->TESForm_SaveGameDataOLD((unsigned int)&value, 4);
                }
            }
        }
    }
    int hairID = 0;
    if (this->GetFormRace() != 0)
    {
        hairID = (int)this->GetFormRace()->GetFormID();
    }
    ((FUN_00484d20_Class*)this)->ForwardToSaveLoadGame(&hairID, 4);
    int raceID = 0;
    if (this->m_pHair != 0)
    {
        raceID = (int)this->m_pHair->GetFormID();
    }
    ((FUN_00484d20_Class*)this)->ForwardToSaveLoadGame(&raceID, 4);
    int eyeID = 0;
    if (this->m_pEyes != 0)
    {
        eyeID = (int)this->m_pEyes->GetFormID();
    }
    ((FUN_00484d20_Class*)this)->ForwardToSaveLoadGame(&eyeID, 4);
    ((PC7d*)this)->TESForm_SaveGameDataOLD((unsigned int)&this->m_fHairLength, 4);
    ((PC7d*)this)->TESForm_SaveGameDataOLD((unsigned int)&this->iHairColor, 4);
    unsigned char sex = 0;
    if (this->TESActorBase::GetSex() == 1)
    {
        sex = 1;
    }
    ((PC7d*)this)->TESForm_SaveGameDataOLD((unsigned int)&sex, 1);
}

struct ContainerModelView : TESContainer
{
    TESObjectARMO* FindBestArmorForSlot(TESActorBase*, int);
    TESObjectWEAP* FindBestRecord(TESActorBase*);
};
struct NPCModelView : TESBoundObject, TESActorBaseData, ContainerModelView
{
    BSSimpleList<const char*>* CollectModelPaths(bool armorModels, bool weaponModels);
};
// @fnv 0x0060af90
// pdb: TESNPC::BuildDefaultModelList | TESNPC.obj | retail, call graph (shared callers), low
// pdb note: debug build links it to TESNPC::SetAge
// pdb params: abArmor, abWeapon
// pdb locals: plist, pbipedModel, esex, pupperModel, n, parmorObj, pextra, pfilename, pweapon, pmodel
BSSimpleList<const char*>* NPCModelView::CollectModelPaths(bool armorModels, bool weaponModels)
{
    BSSimpleList<const char*>* models = new BSSimpleList<const char*>;
    if (armorModels)
    {
        TESBipedModelForm* pBodyModel = 0;
        {
            int sex = reinterpret_cast<TESActorBase*>(this)->GetSex();
            {
                TESBipedModelForm* apSlotModels[20];
                memset(apSlotModels, 0, sizeof(apSlotModels));
                for (int slot = 0; slot < 20; slot++)
                {
                    TESObjectARMO* unusedArmor = 0;
                    {
                        TESObjectARMO* armor = FindBestArmorForSlot(reinterpret_cast<TESActorBase*>(this), slot);
                        if (armor && (!pBodyModel || !pBodyModel->HasBipedModel(slot, false, 0)) && !apSlotModels[slot])
                        {
                            apSlotModels[slot] = armor ? reinterpret_cast<TESBipedModelForm*>(reinterpret_cast<char*>(armor) + offsetof(TESObjectARMO, partMask) - offsetof(TESBipedModelForm, partMask)) : 0;
                            if (apSlotModels[slot])
                            {
                                const char* pModelPath = apSlotModels[slot]->GetBipedModel(sex);
                                if (pModelPath)
                                    models->AddHead(pModelPath);
                            }
                            if (slot == 2)
                                pBodyModel = apSlotModels[slot];
                        }
                    }
                }
            }
        }
    }
    if (weaponModels)
    {
        TESObjectWEAP* weapon = FindBestRecord(reinterpret_cast<TESActorBase*>(this));
        if (weapon)
        {
            TESModel* model = weapon ? reinterpret_cast<TESModel*>(reinterpret_cast<char*>(weapon) + offsetof(TESObjectWEAP, m_kModelFilePath) - offsetof(TESModel, m_kModelFilePath)) : 0;
            if (model)
            {
                const char* pModelPath = model->GetModelFilePath();
                if (pModelPath)
                    models->AddHead(pModelPath);
            }
        }
    }
    return models;
}

struct IterPair
{
    unsigned int v0;
    unsigned int v1;
};

struct FoundPair
{
    unsigned int v0;
    unsigned int v1;
};

struct Facade410
{
    unsigned int v0;
    unsigned int v1;
    FoundPair FaceGenDataBuffer_SetsBufferUnk000Unk004toSelfPlusOffsetMultByFour(int index);
};

struct Vec410
{
    unsigned int std_vector_float_std_allocator_float_size() const;
    IterPair& CallWithSelf(IterPair* out);
    void Insert(unsigned int, unsigned int, unsigned int, float const&);
    Facade410 SetIteratorDataAndOwner();
    FoundPair std_vector_float_std_allocator_float_erase(int, int, int, int);
    void std_vector_float_std_allocator_float_resize_0060b410(unsigned int level, float value);
};

// @fnv 0x0060b410
// src: COMMUNITY 0x0060b410
void Vec410::std_vector_float_std_allocator_float_resize_0060b410(unsigned int level, float value)
{
    if (std_vector_float_std_allocator_float_size() < level)
    {
        IterPair beg;
        IterPair it = CallWithSelf(&beg);
        Insert(it.v0, it.v1, level - std_vector_float_std_allocator_float_size(), value);
    }
    else if (level < std_vector_float_std_allocator_float_size())
    {
        IterPair seek;
        IterPair res = CallWithSelf(&seek);
        FoundPair target;
        target = SetIteratorDataAndOwner().FaceGenDataBuffer_SetsBufferUnk000Unk004toSelfPlusOffsetMultByFour(level);
        std_vector_float_std_allocator_float_erase(target.v0, target.v1, res.v0, res.v1);
    }
}

extern "C" char DAT_011CB764;
extern "C" char DAT_01186424;
extern "C" char DAT_01183028;
extern "C" char DAT_0118627c;
extern "C" char DAT_0104a600;
struct H3370
{
    bool FUN_004013e0();
    bool FUN_00461580(int);
    void FUN_005ae3d0(void*);
    void FUN_0048cd90(void*);
    void FUN_00481bb0(void*);
    void TESAIForm_InitItem(void*);
    void FUN_0048b920(void*);
    void FUN_0047d8b0(void*);
    void FUN_0048d400(void*);
    void FUN_0047beb0(void*);
    void FUN_00478be0(void*);
    void* FUN_00484e60(int);
    void InitAttributesAndSkills(bool);
    void* GetHavokWorldObjectCountInSceneGraph_0084e3a0();
    unsigned FUN_00726070();
    void TESObjectREFR_SetHasTemp3D(bool);
    float FUN_006041d0();
    void FUN_00484ab0(bool);
};
void __cdecl ResolveFormID(void*, void*);
TESForm* __cdecl TESForm_GetFormByNumericID(void*);
void* __cdecl FUN_00ec43fb(void*, int, void*, void*, int);
void __cdecl Warning_005b5e40(void*, void*, void*, void*);
struct C3370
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
    virtual void* v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual bool v81();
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
    virtual void* v98();
    virtual void v99(void*);
    char pad[0x12c];
    void* field130;
    char pad134[0xa0];
    void* field1d4;
    char pad1d8[0x1c];
    float field1f4;
    void TESNPC_InitItem();
};
// @fnv 0x00603370
// src: XBOX_PDB 0x00603370
// pdb: TESNPC::InitItem | TESNPC.obj | retail, string-set bridge, high
// pdb locals: tempID, tempint, pforcerace
void C3370::TESNPC_InitItem()
{
    C3370* c;
    void* a;
    void* b;
    if (((H3370*)this)->FUN_004013e0())
        return;
    if (((H3370*)((char*)this + 0x30))->FUN_00461580(4))
    {
        c = this;
        ((H3370*)&DAT_011CB764)->FUN_005ae3d0(&c);
    }
    ((H3370*)((char*)this + 0xf4))->FUN_0048cd90(this);
    ((H3370*)((char*)this + 0x64))->FUN_00481bb0(this);
    ((H3370*)((char*)this + 0x90))->TESAIForm_InitItem(this);
    ((H3370*)((char*)this + 0x10c))->FUN_0048b920(this);
    ((H3370*)((char*)this + 0x30))->FUN_0047d8b0(this);
    ((H3370*)((char*)this + 0x7c))->FUN_0048d400(this);
    ((H3370*)((char*)this + 0x70))->FUN_0047beb0(this);
    ((H3370*)((char*)this + 0x104))->FUN_00478be0(this);
    if (field130)
    {
        a = field130;
        ResolveFormID(&a, ((H3370*)this)->FUN_00484e60(-1));
        field130 = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(a));
    }
    if (v81())
        ((H3370*)this)->InitAttributesAndSkills(false);
    if (field1d4)
    {
        b = v98();
        if (b)
        {
            ResolveFormID(&b, ((H3370*)this)->FUN_00484e60(-1));
            field1d4 = dynamic_cast<TESCombatStyle*>(TESForm_GetFormByNumericID(b));
            if (!field1d4)
                Warning_005b5e40(&DAT_0104a600, b, ((H3370*)this)->GetHavokWorldObjectCountInSceneGraph_0084e3a0(), v76());
        }
    }
    if (!v98())
        v99(TESCombatStyle_GetDefaultCombatStyle());
    if (((H3370*)((char*)this + 0xb0))->FUN_00726070() <= 0)
        ((H3370*)this)->TESObjectREFR_SetHasTemp3D(true);
    if (field1f4 == 0.0)
        field1f4 = ((H3370*)this)->FUN_006041d0();
    ((H3370*)this)->FUN_00484ab0(true);
}

class NPC_Helper : public TESNPC
{
  public:
    void InitAttributesAndSkills(bool abPC);
};

// @fnv 0x00603be0
// pdb: TESNPC::InitValues | TESNPC.obj | retail, call graph (shared callers), high
// pdb params: abPC
// pdb locals: bUseclass, isPC, fvalue, ftagSkillBonus, ilevelBonus, itagSkillCount, fextraBonus, ucluck, ilevel, iattribute, eattribute, iskill, eskill, eprimaryAttribute
void NPC_Helper::InitAttributesAndSkills(bool abPC)
{
    float level;
    level = 0.0f;
    if (!GetFormRace() || !m_pClass)
        return;

    bool i;
    i = false;
    if (GetFormID() == 7)
        i = true;

    bool s;
    s = true;
    if (i)
    {
        if (DAT_011d0e7c.Int()->i == TESActorBase::GetClass()->GetFormID())
            s = false;
    }

    if (static_cast<const TESObject*>(this)->IsAutoCalculated())
    {
        ActorValue::Index luck;
        int z;
        for (z = 0; z < 7; ++z)
        {
            luck = ActorValue::GetActorValueForSectionIndex(ActorValue::ATTRIBUTE, (unsigned char)z);
            if (s)
            {
                level = (float)TESActorBase::GetClass()->TESAttributes::GetAttributeValue(5 + z);
            }
            if (level > 10.0)
            {
                level = 10.0f;
            }
            SetAttributeValue(luck, (unsigned char)TruncateFloatToInt(level), false);
        }

        unsigned char res;
        res = GetAttributeValue(11);
        long tmp;
        tmp = ComputeIntelligenceResult(GetAttributeValue(9), true);
        long fRemainder;
        fRemainder = TESActorBaseData_GetLevel();
        tmp = (fRemainder - 1) * tmp;
        int kIter;
        kIter = (abPC ? 1 : 0) + 3;
        float q;
        q = (float)(FloatFloor((float)tmp / kIter) * DAT_011cd6c0.Int()->i);
        float y;
        y = 0.0f;
        --kIter;

        long pObj;
        ActorValue::Index fPointsPerSkill;
        int j;
        for (pObj = 0; pObj < 14; ++pObj)
        {
            fPointsPerSkill = ActorValue::GetActorValueForSectionIndex(ActorValue::SKILL, (unsigned char)pObj);
            if (!ActorValue::GetFlag(fPointsPerSkill, 0x2000))
            {
                if (ActorValue::IsSkill(fPointsPerSkill))
                {
                    level = 0.0f;
                    j = -1;
                    GetSkillAttributeAndBase(fPointsPerSkill, &j, &level);

                    level = AIFormulas::CalculateSkillValue(level, (float)cAttribute[j - 5], (float)res);

                    if (s && m_pClass)
                    {
                        if (m_pClass->IsTagSkill(fPointsPerSkill))
                        {
                            level += (q + y) + *originalRuntimeFloatSetting327.Float();
                            y = 0.0f;
                            if (level > 100.0)
                            {
                                y = level - 100.0;
                                if (!!kIter)
                                {
                                    y /= kIter;
                                }
                            }
                            --kIter;
                        }
                    }

                    if (level > 100.0)
                    {
                        level = 100.0f;
                    }
                    data.skills[pObj] = (unsigned char)TruncateFloatToInt(level);
                }
            }
        }

        if (m_pClass)
        {
            if (static_cast<const TESNPC*>(this)->GetNoHeadTracking())
            {
                SetServiceFlags(m_pClass->FUN_006286d0(), false);
            }
        }
        else
        {
            SetServiceFlags(0, false);
        }

        MarkAsModified(0x20c);
    }
}

namespace fnv_00606540 {
extern "C" char DAT_011846d4, DAT_011841cc, DAT_011dea3c;
struct Part
{
    bool a, b;
};
struct Count
{
    unsigned FUN_0044ddc0();
};
struct Extra
{
    char pad[32];
    Count count;
    Part* ExtraDismemberedLimbs_GetDismemberedLimb(unsigned);
};
struct Extras
{
    Extra* FUN_0042e8c0();
};
template <int N> struct Slots : Slots<N - 1>
{
    virtual void slot(Slots<N>*);
};
template <> struct Slots<0>
{
};
struct Process : Slots<282>
{
    virtual void FUN_00606540_slot(bool);
};
struct Ref
{
    Process* FUN_008d8520();
    Extras* BSFile_GetDevice();
    void* TESObjectREFR_Get3D();
    TESPackage* FUN_009344a0();
};
struct FUN_004459e0
{
    ~FUN_004459e0();
};
typedef FUN_004459e0 Item;
struct Inventory
{
    Item* InventoryChanges_GetWornItem(int, int);
};
struct BipedData
{
    void* p;
    char pad[12];
};
struct Biped
{
    BipedData* BipedAnim_QBufferedObjects();
    void FUN_004ab250(void*);
};
struct Field
{
    void* FUN_00726070(int);
};
struct Player
{
    void* BGSSaveFormBuffer_GetForm();
    Biped* GetBiped(bool);
};
void* __cdecl FUN_00ec43fb(void*, int, void*, void*, int);
Inventory* __cdecl FUN_004bf220(Ref*);
bool __cdecl FUN_004abfa0();
struct Shell
{
    char pad[52];
    unsigned flags;
    char pad2[212];
    Field field;
    bool FUN_005f1590(Ref*);
    void InitDefaultWorn(Ref*, bool, bool, int, int);
    void TESNPC_LinearFaceGenHeadLoad(Ref*, Biped*);
    void InitWornObjects(Ref*, Biped*);
    void UpdateFaceGenHairVisibility(Ref*, int);
    void TESNPC_InitParts(Ref* apRef, Biped* apBipedAnim, bool abForceInitDefaultWorn);
};
// @fnv 0x00606540
// src: XBOX_PDB 0x00606540
// pdb: TESNPC::InitParts | TESNPC.obj | retail, upstream name already matches, high
// pdb params: apRef, apBipedAnim, abForceInitDefaultWorn
// pdb locals: bfix, pactor, n, brunInitDefaultWorn, pinv, i, pitem, pPack, bwearweapon
void Shell::TESNPC_InitParts(Ref* apRef, Biped* apBipedAnim, bool abForceInitDefaultWorn)
{
    if (apBipedAnim)
    {
        if (!abForceInitDefaultWorn)
        {
            for (unsigned i = 0; i < 20; ++i)
            {
                if (apBipedAnim->BipedAnim_QBufferedObjects()[i].p)
                    return;
            }
        }
        apBipedAnim->FUN_004ab250(field.FUN_00726070((flags & 1) ? 1 : 0));
    }
    Ref* actor = (Ref*)FUN_00ec43fb(apRef, 0, &DAT_011841cc, &DAT_011846d4, 0);
    if (actor && actor->FUN_008d8520())
    {
        bool valid = true;
        Extra* extra = actor->BSFile_GetDevice()->FUN_0042e8c0();
        if (extra && extra->count.FUN_0044ddc0() && extra->ExtraDismemberedLimbs_GetDismemberedLimb(0))
        {
            for (unsigned j = 0; j < extra->count.FUN_0044ddc0(); ++j)
            {
                Part* part = extra->ExtraDismemberedLimbs_GetDismemberedLimb(j);
                if (!part->a && part->b)
                    valid = false;
            }
        }
        if (valid)
        {
            actor->FUN_008d8520()->FUN_00606540_slot(true);
        }
    }
    if (!apRef->TESObjectREFR_Get3D() || abForceInitDefaultWorn)
    {
        bool update = FUN_005f1590(apRef) | abForceInitDefaultWorn;
        if (this == (*(Player**)&DAT_011dea3c)->BGSSaveFormBuffer_GetForm())
        {
            Inventory* inv = FUN_004bf220(apRef);
            if (inv)
            {
                for (int k = 0; k < 20; ++k)
                {
                    Item* item = inv->InventoryChanges_GetWornItem(k, 0);
                    if (item)
                    {
                        update = false;
                        delete item;
                        item = 0;
                        break;
                    }
                }
            }
        }
        if (update)
        {
            bool package = true;
            TESPackage* equip = actor->FUN_009344a0();
            if (equip && equip->FUN_00441b00())
                package = false;
            InitDefaultWorn(apRef, true, package, 0, 0);
        }
    }
    if (!FUN_004abfa0())
        TESNPC_LinearFaceGenHeadLoad(apRef, apBipedAnim);
    InitWornObjects(apRef, apBipedAnim);
    bool other = true;
    if (apBipedAnim == (*(Player**)&DAT_011dea3c)->GetBiped(true))
        other = false;
    if (other)
        UpdateFaceGenHairVisibility(apRef, 0);
}
}  // namespace fnv_00606540


// @fnv 0x00607420
// src: XBOX_RETAIL_PDB 0x00607420
// pdb: TESNPC::AttachHead | TESNPC.obj | retail, string-set bridge, high
// pdb params: apRef, apBipedAnim, apOutNodeBiped, apOutNodeSkinned
// pdb locals: ppal, pobjTemp, panimdata, pHeadNode, matrot, pnodeBase, ptmpPal, UpdateData, pactor, fMin, fxyMax, fzMax
void TESNPC::AttachHead(TESObjectREFR* apRef, BipedAnim* apBipedAnim, BSFaceGenNiNode* apOutNodeBiped,
                                  BSFaceGenNiNode* apOutNodeSkinned)
{
    BSFaceGenAnimationData* animData;
    NiAVObject* palette;
    animData = NULL;
    palette = reinterpret_cast<NiAVObject*>(apRef->Get3DSimple());
    NiNode* a;
    a = NULL;
    if (palette)
    {
        a = palette->IsSceneNode();
    }
    NiNode* idx;
    idx = apBipedAnim->GetBoneNode(BIPED_BONE_BIPED_BONE_HEAD);
    NiAVObjectPalette* f54;
    NiMatrix3 ptr;
    f54 = NULL;
    if (reinterpret_cast<ActorAnimData*>(apRef->GetAnimData()) && reinterpret_cast<ActorAnimData*>(apRef->GetAnimData())->GetControllerManager_00496940())
    {
        f54 = reinterpret_cast<ActorAnimData*>(apRef->GetAnimData())->GetControllerManager_00496940()->GetStringAtOffset();
    }
    NiDefaultAVObjectPalette* val;
    val = (NiDefaultAVObjectPalette*)f54;

    if (idx && a)
    {
        if (apOutNodeBiped)
        {
            if (apOutNodeBiped->GetAnimationData())
            {
                if (apRef->GetHealth() <= 0.0)
                {
                    apOutNodeBiped->GetAnimationData()->SetStateFlags(true, true);
                    apOutNodeBiped->GetAnimationData()->SetUpdated(true);
                }
            }
            apOutNodeBiped->SetAnimationUpdate(true);
            apOutNodeBiped->SetApplyRotToParent(true);
            apOutNodeBiped->NiAVObject_SetTranslate(NiPoint3_ZERO);
            apOutNodeBiped->SetLocalRotation(*(const NiMatrix3*)&DAT_011a9448);
            idx->AttachChildInAvailableSlot(static_cast<NiAVObject*>(apOutNodeBiped), true);
            AddObjectToPalette(apOutNodeBiped, val);
        }

        if (apOutNodeSkinned)
        {
            ptr = *(const NiMatrix3*)&DAT_011a9448;
            apOutNodeSkinned->SetAnimationUpdate(0 == apOutNodeBiped);
            apOutNodeSkinned->SetApplyRotToParent(apOutNodeBiped == 0);
            apOutNodeSkinned->NiAVObject_SetTranslate(NiPoint3_ZERO);
            a->AttachChildInAvailableSlot(static_cast<NiAVObject*>(apOutNodeSkinned), true);
            AddObjectToPalette(apOutNodeSkinned, val);
            reinterpret_cast<void (__thiscall*)(BSFaceGenNiNode*, NiNode*, bool)>((*reinterpret_cast<void***>(apOutNodeSkinned))[0x4a])(apOutNodeSkinned, a, true);
        }

        animData = apOutNodeBiped ? apOutNodeBiped->GetAnimationData() : NULL;
        if (0 == animData)
        {
            animData = apOutNodeSkinned ? apOutNodeSkinned->GetAnimationData() : NULL;
        }

        if (animData)
        {
            animData->vfn_b4(0.0f, true, true, true, true, false);
            if (apRef->IsActor())
            {
                Actor* pObj;
                pObj = (Actor*)apRef;
                if (pObj->m_pRagdollController)
                {
                    float v;
                    float obj3D;
                    float res;
                    BSFaceGenAnimationData_GetTrackEyeXYMinMax(&obj3D, &v);
                    ClampMinMaxFromSetting(&obj3D, &res);
                    pObj->m_pRagdollController->SetMaxEyePitch(res);
                    pObj->m_pRagdollController->SetBoneMaxAngle(0, v);
                    BSFaceGenAnimationData_GetTrackDeadZoneXYMinMax(&obj3D, &v);
                    GetEyeAngleLimits(&obj3D, &res);
                    pObj->m_pRagdollController->SetSlotFloats(0, v, res);
                }
            }
        }

        this->m_pkPrimaryFaceGenNode = apOutNodeBiped;
        this->m_pkSecondaryFaceGenNode = apOutNodeSkinned;
        a->UpdateSceneObject();
        NiUpdateData updateData(0.0f, false, false);
        a->Update(updateData);
    }
    else
    {
        Warning("MODELS: Cannot create a head for an NPC (%d) that does not have a biped-head node.",
                this->GetFormID());
    }

    this->AttachHeadParts(apRef, 0);
}

struct FloatInsertIterator
{
    void* owner;
    float* current;
};
struct FloatInsertAllocator
{
    unsigned int state;
    float* ForwardCall_0044abd0(unsigned int count);
    void FUN_0064df10(float* first, unsigned int count);
};
struct FloatInsertVector
{
    unsigned int unk00;
    unsigned int unk04;
    FloatInsertAllocator allocator;
    float* first;
    float* last;
    float* end;
    unsigned int FaceGenData_GetUnk014MinusMinDivBy4() const;
    unsigned int std_vector_float_std_allocator_float_size() const;
    unsigned int FaceGenData_Return1() const;
    float* ForwardCall_0060bb40(float*, float*, float*);
    float* ProcessAndReturnValue_0060b8a0(float*, unsigned int, const float&);
    void std_vector_float_std_allocator_float_Destroy(float*, float*);
    void Insert(FloatInsertIterator where, unsigned int count, const float& value);
};
void __cdecl ThrowVectorTooLong();
void __cdecl Runtime_ProcessRangeWithCallFlags(float*, float*, const float&);
float* __cdecl Object_DispatchIteratorRange_0060bba0(float*, float*, float*);

// Inserts count copies of value at where, growing or reallocating the buffer when capacity is insufficient.
// @fnv 0x0060b4d0
void FloatInsertVector::Insert(FloatInsertIterator where, unsigned int count, const float& value)
{
    unsigned int capacity = FaceGenData_GetUnk014MinusMinDivBy4();
    if (count == 0)
        ;
    else if (FaceGenData_Return1() - std_vector_float_std_allocator_float_size() < count)
        ThrowVectorTooLong();
    else if (capacity < std_vector_float_std_allocator_float_size() + count)
    {
        capacity = FaceGenData_Return1() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < std_vector_float_std_allocator_float_size() + count)
            capacity = std_vector_float_std_allocator_float_size() + count;
        float* ptr = allocator.ForwardCall_0044abd0(capacity);
        float* pWritePos = ptr;
        try
        {
            pWritePos = ForwardCall_0060bb40(first, where.current, ptr);
            pWritePos = ProcessAndReturnValue_0060b8a0(pWritePos, count, value);
            ForwardCall_0060bb40(where.current, last, pWritePos);
        }
        catch (...)
        {
            std_vector_float_std_allocator_float_Destroy(ptr, pWritePos);
            allocator.FUN_0064df10(ptr, capacity);
            throw;
        }
        count += std_vector_float_std_allocator_float_size();
        if (first != 0)
        {
            std_vector_float_std_allocator_float_Destroy(first, last);
            allocator.FUN_0064df10(first, end - first);
        }
        end = ptr + capacity;
        last = ptr + count;
        first = ptr;
    }
    else if ((unsigned int)(last - where.current) < count)
    {
        float tmp = value;
        ForwardCall_0060bb40(where.current, last, where.current + count);
        try
        {
            ProcessAndReturnValue_0060b8a0(last, count - (last - where.current), tmp);
        }
        catch (...)
        {
            std_vector_float_std_allocator_float_Destroy(where.current + count, last + count);
            throw;
        }
        last += count;
        Runtime_ProcessRangeWithCallFlags(where.current, last - count, tmp);
    }
    else
    {
        float tmp = value;
        float* oldend = last;
        last = ForwardCall_0060bb40(oldend - count, oldend, last);
        Object_DispatchIteratorRange_0060bba0(where.current, oldend - count, oldend);
        Runtime_ProcessRangeWithCallFlags(where.current, where.current + count, tmp);
    }
}

struct Flag75
{
    unsigned int value;
    bool FUN_004280f0();
};

struct Buffer75
{
    virtual unsigned char Version();
    Flag75 FUN_00428110(unsigned int);
    void LoadData(void*, unsigned int);
    unsigned int FUN_008648a0();
    unsigned int FUN_00864a60();
    bool BGSLoadFormBuffer_GetReconstructedForm();
};

TESForm* TESForm_GetFormByNumericID(unsigned int);





void FUN_006521f0(FaceGenMatrix<float> (*)[2]);



struct Node75
{
    BGSHeadPart* item;
    Node75* next;
    BGSHeadPart*& FUN_006815c0();
    Node75* FUN_00726070();
    void FUN_00470470();
    void FUN_005ae3d0(BGSHeadPart* const&);
};

struct Saved75
{
    int unk00, unk04, unk08, unk0c, unk10;
    Saved75();
    ~Saved75();
    void FUN_007cb2e0(BGSHeadPart* const&);
    int FUN_00719b20(BGSHeadPart*&, int, bool (*)(BGSHeadPart*&, BGSHeadPart*&));
    void BSSimpleArray_Actor_1024_RemoveFast(int, int);
    unsigned int FUN_0044ddc0();
};





// Reads actor data, race, face matrices, hair, eyes, head parts, and sex from a save buffer, updating fields and marking changes.
// @fnv 0x00609220
// pdb: TESNPC::LoadGame | TESNPC.obj | retail, vtable slot, high
// pdb params: aiFlags, aiCurrentFlags
// pdb locals: icombatstyleID
void TESNPC::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{

    TESActorBase::LoadGame(apLoadGameBuffer);

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00428110(0x200).FUN_004280f0())
        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&data, 28);

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00428110(0x400).FUN_004280f0())
        m_pClass = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));

    unsigned char changed1 = 0;

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->BGSLoadFormBuffer_GetReconstructedForm())
        changed1 |= 0x1b;

    bool updateHeight27 = false;

    if (m_fGlyphExtent == GetDefaultHeight())
        updateHeight27 = true;

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00428110(0x2000000).FUN_004280f0())
    {

        TESRace* newRace = 0;

        newRace = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));

        if (newRace != GetFormRace())
        {
            SetFormRace(newRace);
            changed1 |= 0x1b;
        }

        m_pAssignedRace = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));
    }

    if (updateHeight27)
        m_fGlyphExtent = GetDefaultHeight();

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00428110(0x800).FUN_004280f0())
    {

        bool useAlternate7 = false;

        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&useAlternate7, 1);

        FaceGenMatrix<float>(*coordinates20)[2] = m_kFaceGenCoordinates;

        if (useAlternate7)
        {
            if (!m_pOffsetFaceCoordinates)
            {
                m_pOffsetFaceCoordinates = (FaceGenMatrix<float>(*)[2]) new FaceGenMatrix<float>[4];
                FUN_006521f0(m_pOffsetFaceCoordinates);
            }
            coordinates20 = m_pOffsetFaceCoordinates;
        }

        for (unsigned int set = 0; set < 2; ++set)
        {

            for (unsigned int group = 0; group < 2; ++group)
            {

                unsigned int rows7 = coordinates20[set][group].NiAVObject_GetParent();

                unsigned int cols2 = coordinates20[set][group].FUN_00441110();

                for (unsigned int row = 0; row < rows7; ++row)
                {

                    for (unsigned int col = 0; col < cols2; ++col)
                    {

                        float value = 0.0f;
                        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&value, 4);

                        if (*reinterpret_cast<FaceGenCoordinateBasis*>(&coordinates20[set][group])->ForwardCall_0060b370(row, col).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt() != value)
                        {

                            *const_cast<float*>(reinterpret_cast<FaceGenCoordinateBasis*>(&coordinates20[set][group])->ForwardCall_0060b370(row, col).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt()) = value;
                            changed1 |= 8;
                        }
                    }
                }
            }
        }

        TESHair* oldHair4 = m_pHair;
        TESEyes* oldEyes3 = m_pEyes;
        float oldLength23 = m_fHairLength;
        float oldColor22 = (float)iHairColor;

        m_pHair = dynamic_cast<TESHair*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));
        m_pEyes = dynamic_cast<TESEyes*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));

        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&m_fHairLength, 4);
        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&iHairColor, 4);

        bool partsChanged41 = false;

        if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->Version() >= 14)
        {

            Saved75 saved14;

            Node75* node17 = reinterpret_cast<Node75*>(&m_kHeadPartList);

            while (node17)
            {
                BGSHeadPart* part = node17->FUN_006815c0();
                if (part)
                    saved14.FUN_007cb2e0(part);
                node17 = node17->FUN_00726070();
            }

            reinterpret_cast<Node75*>(&m_kHeadPartList)->FUN_00470470();

            {

                unsigned int count33 = reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00864a60();

                for (unsigned int index = 0; index < count33; ++index)
                {
                    BGSHeadPart* part = 0;
                    part = dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_008648a0()));
                    if (part)
                        reinterpret_cast<Node75*>(&m_kHeadPartList)->FUN_005ae3d0(part);
                }

                node17 = reinterpret_cast<Node75*>(&m_kHeadPartList);

                while (node17)
                {

                    BGSHeadPart* part = node17->FUN_006815c0();

                    if (part)
                    {
                        int found = saved14.FUN_00719b20(part, 0, Actor_AreReferencedValuesEqual);
                        if (found == -1)
                        {
                            partsChanged41 = true;
                            break;
                        }
                        else
                            saved14.BSSimpleArray_Actor_1024_RemoveFast(found, 1);
                    }

                    node17 = node17->FUN_00726070();
                }

                if (saved14.FUN_0044ddc0())
                    partsChanged41 = true;
            }
        }

        if (partsChanged41 || oldHair4 != m_pHair || oldEyes3 != m_pEyes || oldLength23 != m_fHairLength ||
            oldColor22 != iHairColor)
            changed1 |= 8;
    }

    if (reinterpret_cast<Buffer75*>(apLoadGameBuffer)->FUN_00428110(0x1000000).FUN_004280f0())
    {

        bool sex = false;
        reinterpret_cast<Buffer75*>(apLoadGameBuffer)->LoadData(&sex, 1);

        if (TESActorBaseData::GetFlag(1) != sex)
        {
            TESActorBaseData::UpdateFlagBit(1, sex, true);
            changed1 |= 0x1b;
        }
    }

    if (changed1 & 8)
        ResetFaceGen();

    if (changed1)
        Reset3DForLoadedActors(changed1);
}

#include "../../include/BGSChangeFlags.h"
class Shell_00608f00_Base
{
  public:
    void SaveGame_005f1f30(unsigned int);
};
class Shell_00608f00_Row
{
  public:
    float& NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt(unsigned int);
};
struct Shell_00608f00_RowVal : public Shell_00608f00_Row
{
    unsigned int a, b;
    Shell_00608f00_RowVal();
};
class Shell_00608f00_Mat
{
  public:
    Shell_00608f00_RowVal ForwardCall_0060b370(int);
};
class Shell_00608f00_Item
{
  public:
    Shell_00608f00_Item();
};
struct Shell_00608f00_Node;
Shell_00608f00_Node* __fastcall FUN_00726070(Shell_00608f00_Node*);
class Shell_00608f00_Flag
{
  public:
    bool GetFlag(unsigned int) const;
};

class TESNPCSaveBufferWriter : public TESNPC
{
  public:
    void TESNPC_SaveGame_00608f00(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Writes NPC data to the buffer, including face coordinates, hair, eyes, head parts, and selected flag state.
// @fnv 0x00608f00
// src: XBOX_PDB 0x00608f00
// pdb: TESNPC::SaveGame | TESNPC.obj | retail, vtable slot, high
// pdb params: aiFlags
// pdb locals: icombatstyleID
void TESNPCSaveBufferWriter::TESNPC_SaveGame_00608f00(BGSSaveFormBuffer* apSaveGameBuffer)
{
    ((Shell_00608f00_Base*)this)->SaveGame_005f1f30((unsigned int)apSaveGameBuffer);
    if (apSaveGameBuffer->FUN_00428110().Test(0x200))
        apSaveGameBuffer->FUN_00865e50(&data, 0x1c, 0);
    if (apSaveGameBuffer->FUN_00428110().Test(0x400))
        apSaveGameBuffer->FUN_00865df0(m_pClass, 0);
    if (apSaveGameBuffer->FUN_00428110().Test(0x2000000))
    {
        Shell_00608f00_Node* pRace = ::FUN_00726070((Shell_00608f00_Node*)((char*)this + 0x10c));
        apSaveGameBuffer->FUN_00865df0(pRace, 0);
        apSaveGameBuffer->FUN_00865df0(m_pAssignedRace, 0);
    }
    if (apSaveGameBuffer->FUN_00428110().Test(0x800))
    {
        bool a = false;
        FaceGenMatrix<float>(*pCoord)[2] = m_kFaceGenCoordinates;
        if (m_pOffsetFaceCoordinates)
        {
            pCoord = m_pOffsetFaceCoordinates;
            a = true;
        }
        apSaveGameBuffer->FUN_00865e50(&a, 1, 0);
        for (unsigned int i = 0; i < 2; i++)
        {
            for (unsigned int j = 0; j < 2; j++)
            {
                unsigned int uiRows = pCoord[i][j].NiAVObject_GetParent();
                unsigned int cols = pCoord[i][j].FUN_00441110();
                for (unsigned int k = 0; k < uiRows; k++)
                {
                    for (unsigned int l = 0; l < cols; l++)
                    {
                        float fValue = ((Shell_00608f00_Mat*)&pCoord[i][j])->ForwardCall_0060b370(k).NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_GetAt(l);
                        apSaveGameBuffer->FUN_00865e50(&fValue, 4, 0);
                    }
                }
            }
        }
        apSaveGameBuffer->FUN_00865df0(m_pHair, 0);
        apSaveGameBuffer->FUN_00865df0(m_pEyes, 0);
        apSaveGameBuffer->FUN_00865e50(&m_fHairLength, 4, 0);
        apSaveGameBuffer->FUN_00865e50(&iHairColor, 4, 0);
        {
            int iNumParts = 0;
            unsigned int uiElapsedMilliseconds = apSaveGameBuffer->StartVariableSizedValue();
            Shell_00608f00_Node* pIter = (Shell_00608f00_Node*)&m_kHeadPartList;
            while (pIter)
            {
                BGSHeadPart* pHeadPart =
                    *(BGSHeadPart**)&((Shell_00608f00_Item*)pIter)->Shell_00608f00_Item::Shell_00608f00_Item();
                if (pHeadPart)
                {
                    apSaveGameBuffer->FUN_00865df0(pHeadPart, 0);
                    iNumParts++;
                }
                pIter = ::FUN_00726070(pIter);
            }
            apSaveGameBuffer->SaveVariableSizedValue_00865ff0(iNumParts, uiElapsedMilliseconds);
        }
    }
    if (apSaveGameBuffer->FUN_00428110().Test(0x1000000))
    {
        bool bFlag = ((Shell_00608f00_Flag*)((char*)this + 0x30))->GetFlag(1);
        apSaveGameBuffer->FUN_00865e50(&bFlag, 1, 0);
    }
}

// Furniture marker entry returned by BaseProcess::GetFurnitureMarkerData().

// Dialogue package (RTTI .?AUDialoguePackage@@); its topic lives in DialoguePackage.

// Actor queries the pack does not declare.
class ActorQueries : public Actor
{
  public:
    bool IsFleeingFrom(bool abCheck);
};

int __fastcall GetActorKnockState(Actor* apActor);
unsigned char __fastcall GetCalendarDay(Calendar* apCalendar);
void __fastcall SetProcessLastTimeProcessed(BaseProcess* apProcess, float afHour);
BSSimpleList<Actor*>* __fastcall GetScheduleListNext(DurationData* apList);
bool __fastcall GetPackageDialogueNoHeadtrack(TESPackage* apPackage);

// TESNPC::Activate (vtable slot 73).

// Handles NPC activation by checking combat, health, and dialogue conditions, then opening menus or transferring items between actors.
// @fnv 0x00607990
// pdb: TESNPC::Activate | TESNPC.obj | retail, string-set bridge, high
// pdb params: apItemActivated, apActionRef, abIdFlag, apObjecttoGet, aicount
// pdb locals: string, pActionActor, pactionpackage, potherpackage, pactor, pprocess, pcombat, peditorpack, pextra, ereaction, pgreetTopic, pgreetDialogue, ptopic, pspeaker, ppack, pact
bool TESNPC::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, bool abIdFlag,
                                  TESBoundObject* apObjecttoGet, int aicount)
{
    Actor* pActivator = dynamic_cast<Actor*>(apActionRef);
    Actor* pTarget = dynamic_cast<Actor*>(apItemActivated);
    if (!pTarget || pTarget->GetIsDying())
        return false;

    BaseProcess* pProcess = pTarget->GetProcess();
    if (!pProcess)
        return false;
    if (pProcess && pProcess->GetCurrentTalkTarget() && !pTarget->HasHealth(false))
        return false;
    if (pProcess && pProcess->GetCurrentFadeState())
        return false;

    // a virtual call (slot 0x9F): through the const declaration, not the folded non-virtual twin
    TESPackage* pActivatorPackage = static_cast<const BaseProcess*>(pActivator->GetProcess())->GetOneTimePackage();
    TESPackage* pTargetCurrentPackage = static_cast<const BaseProcess*>(pProcess)->GetOneTimePackage();
    char szLine[300];

    if (pTarget == g_thePlayer && g_thePlayer->bResting)
    {
        if (pTarget->Unk_C1() && pTarget->IsInDeadState())
            SetProcessLastTimeProcessed(pProcess, g_calendar.GetGameTime() - 1.0);
        return false;
    }

    if (!pTarget->HasHealth(false) || GetActorKnockState(pTarget) == 6)
    {
        if (pTarget->Actor_IsUnConscious() || pTarget->GetHasKnockedState() || GetActorKnockState(pTarget) == 6)
        {
            sprintf(szLine, "%s %s", pTarget->GetFullName(), DAT_011d210c.IsContentAvailable());
            ShowMessage(szLine, 0, "Interfac\\Icons\\Message Icons\\glow_message_vaultboy_surprised.dds", 0, 2.0f,
                        false);
            return false;
        }
        else if (static_cast<ActorQueries*>(pTarget)->IsFleeingFrom(false))
        {
            CombatController* m_pCombatController = pTarget->GetCombatController();
            if (!m_pCombatController || !m_pCombatController->SetActive(g_thePlayer) ||
                g_thePlayer->GetBlocked())
            {
                sprintf(szLine, "%s %s", pTarget->GetFullName(), DAT_011d2538.IsContentAvailable());
                ShowMessage(szLine, 0, "Interface\\Icons\\Message Icons\\glow_message_vaultboy_sad.dds", 0, 2.0f,
                            false);
                return false;
            }
        }
    }

    if (pTarget->IsPlayerTeammate() && apActionRef == g_thePlayer)
    {
        if (CompanionWheelMenu_GetShouldCompanionWheelOpen(pTarget))
            OpenDialogueMenu(8, apItemActivated, 0, 0, 0, false);
        return false;
    }

    if (pActivator)
    {
        TESPackage* pPackage = pActivator->GetExtraData()->GetPackageOverride();
        if (pActivator != g_thePlayer && pPackage && pPackage->GetPackType() == 15)
        {
            ExtraDataList* pTargetExtra = pTarget->GetExtraData();
            pActivator->GetExtraData()->SetPackageOverride(pPackage, 4, pTargetExtra->GetTalkingActor(), true, true,
                                                           false);
            if (pPackage->IsMustReachLocation())
                pActivator->vfn_28c(pPackage, GetCalendarDay(&g_calendar));
            pTarget->GetProcess()->OnPackageEnd(pActivator, pPackage);
            pTarget->MarkAsModified(0x80000000);
        }
        if (pActivator != g_thePlayer && pActivator->GetProcess())
            pActivator->GetProcess()->SetProcessConditionMet(true);

        if (pTarget->Actor_IsInCombat() && pActivator == g_thePlayer &&
            pTarget->IsPlayerTeammate())
        {
            DAT_011f2250.SetEquipmentState(0, 0);
            OpenDialogueMenu(4, pTarget, 0, 0, 1, false);
        }
        else if (pTarget && (!pTarget->Actor_IsInCombat() || pTarget->GetHasKnockedState()) &&
                 (pActivator != g_thePlayer || !pTarget->GetSitSleepState() || pTarget->GetSitSleepState() == 9 ||
                  pTarget->GetSitSleepState() == 4 ||
                  (pTarget->GetProcess()->GetFurnitureMarkerData() &&
                   pTarget->GetProcess()->GetFurnitureMarkerData()->cNumber > 19)))
        {
            if (pTarget->Actor_IsReanimated())
                return false;

            if (!pTarget->HasHealth(false))
            {
                int iAttackReason = 0;
                if (!pTarget->Actor_IsRestrained() && !pTarget->GetIsParalyzed())
                {
                    if (pActivator != g_thePlayer && pActivator->IsHostileToActor(pTarget, 0, &iAttackReason, false))
                    {
                        if (pActivator->GetProcess()->ShouldAttackTarget(pActivator, pTarget, false, true, 0, false,
                                                                         false, true, 0, false, false, true, 0))
                            return true;
                    }
                    else if (!pTarget->Unk_C1() && pTarget->IsHostileToActor(pActivator, 0, &iAttackReason, false) &&
                             !pActivator->IsSneaking())
                    {
                        if (pTarget->GetProcess()->ShouldAttackTarget(pTarget, pActivator, true, true, 0, false, false,
                                                                      true, 0, false, false, true, 0))
                            return true;
                    }
                }

                if (pActivator == g_thePlayer && pTarget->GetHasKnockedState() && pTarget->IsEssentialActor())
                {
                    return false;
                }
                else if (pActivator == g_thePlayer ||
                         (pTarget == g_thePlayer && (pActivator->MobileObject::GetCurrentPackage()->IsPackageBlockingGreeting() ||
                                                     !pActivator->MobileObject::GetCurrentPackage()->GetPackType() ||
                                                     pActivator->MobileObject::GetCurrentPackage()->GetPackType() == 9)))
                {
                    if (pActivator == g_thePlayer &&
                        (pTarget->GetHasKnockedState() ||
                         (g_thePlayer->IsSneaking() && !pTarget->IsPlayerTeammate())) &&
                        !pTarget->GetGhost())
                    {
                        if (!pTarget->GetHasKnockedState() && pTarget->GetProcess()->HasCaughtPlayerPickpocketing())
                        {
                            sprintf(szLine, "%s %s", pTarget->GetFullName(), DAT_011d2394.IsContentAvailable());
                            ShowMessage(szLine, 0, "Interface\\Icons\\Message Icons\\glow_message_vaultboy_sad.dds", 0,
                                        2.0f, false);
                            return false;
                        }
                        else
                        {
                            OpenDialogueMenu(1, apItemActivated, 0, 0, 2, false);
                        }
                    }
                    else
                    {
                        TESTopic* pTopic = 0;
                        if (pActivator == g_thePlayer || pActivator->GetProcess()->IsCurrentlyDetected())
                            pTopic = TESTopic::GetAudioBackendData(0, 0);
                        DialogueItem* pDialogueItem = 0;
                        if (pTopic)
                        {
                            if (pActivator == g_thePlayer)
                                pDialogueItem = pTopic->CreateDialogueItem(pTarget, g_thePlayer, 0, 0, false);
                            else if (pActivator->GetProcess()->IsCurrentlyDetected())
                                pDialogueItem = pTopic->CreateDialogueItem(pActivator, g_thePlayer, 0, 0, false);
                        }
                        if (pDialogueItem && pDialogueItem->Deallocate()->IsRemappedRumors() &&
                            pDialogueItem->SelectDefaultResponseList() && !pDialogueItem->NextResponse())
                        {
                            if (pTarget->GetSitSleepState() == 9)
                            {
                                pTarget->GetProcess()->SetCombatState(true);
                                pTarget->Unk_106();
                                return true;
                            }
                            else if (pTarget == g_thePlayer)
                            {
                                pActivator->SetReferenceState(pTopic, false, false);
                            }
                            else
                            {
                                pTarget->SetReferenceState(pTopic, false, false);
                            }
                        }
                        else
                        {
                            if (pTarget->GetProcess()->GetFurnitureMarkerData() &&
                                pTarget->GetProcess()->GetFurnitureMarkerData()->cNumber > 19)
                                pTarget->GetProcess()->AddPostAnimAction(BaseProcess::_PostAnimAction::GET_OUT_OF_FURNITURE);
                            if (!pTarget->GetSitSleepState())
                                pTarget->SetReferenceHeading(*static_cast<const TESObjectREFR*>(pActivator)->GetPos(), false);

                            TESTopic* pMenuTopic = 0;
                            TESObjectREFR* pDialogueReference = 0;
                            if (pActivator == g_thePlayer)
                            {
                                if (!pTarget->HasEssentialStatus() && !pTarget->IsMovementActive())
                                    pTarget->GetProcess()->StopActorMovement(pTarget);
                                pActivator->Actor_StopAttack();
                                pTarget->Actor_StopAttack();
                                DialoguePackage* pDialoguePackage =
                                    dynamic_cast<DialoguePackage*>(pActivator->MobileObject::GetCurrentPackage());
                                if (pDialoguePackage)
                                    pMenuTopic = reinterpret_cast<TESTopic*>(pDialoguePackage->topic);
                                pDialogueReference = apItemActivated;
                                if (pTarget->GetPackageTargetRef() == g_thePlayer && pTargetCurrentPackage &&
                                    !pTargetCurrentPackage->GetPackType())
                                {
                                    if (pTargetCurrentPackage->TESPackage_GetPackageSchedule() &&
                                        !GetScheduleListNext(pTargetCurrentPackage->TESPackage_GetPackageSchedule()))
                                        pProcess->SetProcessTarget(pActivator, 2);
                                    else
                                        pProcess->SetProcessTarget(pTarget, 1);
                                }
                                BSAudio::GetSingleton()->SetAudioState(4);
                                pTarget->InterruptCast();
                                if (pTarget->GetSitSleepState() != 9)
                                {
                                    TESObjectREFR* pMenuOwner = pActivator;
                                    if (pMenuOwner == g_thePlayer)
                                        pMenuOwner = pTarget;
                                    DAT_011f2250.SetEquipmentState(0, 0);
                                    OpenDialogueMenu(4, pMenuOwner, pMenuTopic, 0, 1, false);
                                }
                                else
                                {
                                    pTarget->GetProcess()->SetCombatState(true);
                                    pTarget->Unk_106();
                                }
                            }
                            else if (Interface_GetMenuModeType() != 0x3f1)
                            {
                                if (!g_thePlayer->GetProcess()->IsAimingAtActor(pActivator))
                                    return false;
                                BSAudio::GetSingleton()->SetAudioState(4);
                                pActivator->Actor_StopAttack();
                                pTarget->Actor_StopAttack();
                                pDialogueReference = pActivator;
                                if (!pActivator->Actor_IsInCombat())
                                {
                                    DialoguePackage* pActivatorDialogue =
                                        dynamic_cast<DialoguePackage*>(pActivator->MobileObject::GetCurrentPackage());
                                    if (pActivatorDialogue)
                                        pMenuTopic = reinterpret_cast<TESTopic*>(pActivatorDialogue->topic);
                                }
                                if (pActivatorPackage->TESPackage_GetPackageSchedule() &&
                                    !GetScheduleListNext(pActivatorPackage->TESPackage_GetPackageSchedule()))
                                    pActivator->GetProcess()->SetProcessTarget(pActivator, 2);
                                else
                                    pActivator->GetProcess()->SetProcessTarget(pActivator, 1);
                                pTarget->InterruptCast();
                                if (pTarget == g_thePlayer)
                                    pTarget->Actor_ForceIdleAnimation();
                                else
                                    pTarget->GetProcess()->AddPostAnimAction(BaseProcess::_PostAnimAction::FORCE_IDLE_ANIMATION);
                                if (pActivator == g_thePlayer)
                                    pActivator->Actor_ForceIdleAnimation();
                                else
                                    pActivator->GetProcess()->AddPostAnimAction(BaseProcess::_PostAnimAction::FORCE_IDLE_ANIMATION);
                                DAT_011f2250.SetEquipmentState(0, 0);
                                TESObjectREFR* m_pDialogueSpeaker = pActivator;
                                if (m_pDialogueSpeaker == g_thePlayer)
                                    m_pDialogueSpeaker = pTarget;
                                OpenDialogueMenu(4, m_pDialogueSpeaker, pMenuTopic, 0, 1, false);
                            }
                        }
                        delete pDialogueItem;
                    }
                }
                else
                {
                    if (apObjecttoGet)
                    {
                        TESNPC* pNPC = dynamic_cast<TESNPC*>(apObjecttoGet);
                        if (!pNPC)
                        {
                            pTarget->RemoveItem(apObjecttoGet, 0, aicount, true, 0, pActivator, 0, 0, true, false);
                            pActivator->InitializeReference(pTarget, apObjecttoGet, aicount);
                            return true;
                        }
                    }
                    if (pActivator->MobileObject::GetCurrentPackage()->GetPackType() == 2)
                    {
                        pActivator->GetProcess()->SetProcessTarget(pActivator, 2);
                    }
                    else
                    {
                        if (pActivator->MobileObject::GetCurrentPackage() && pActivator->MobileObject::GetCurrentPackage()->GetPackType() != 1)
                            pActivator->GetProcess()->SetProcessTarget(pActivator, 1);
                        if (pTarget != g_thePlayer)
                        {
                            if (pTarget != pActivator && pTarget->MobileObject::GetCurrentPackage() &&
                                pTarget->MobileObject::GetCurrentPackage()->GetPackType() != 1 &&
                                pTarget->MobileObject::GetCurrentPackage()->GetPackType() != 2)
                                pProcess->SetProcessTarget(pTarget, 1);
                            if (pTarget != pActivator && !pTarget->GetSitSleepState())
                            {
                                if (pActivator->IsCombatStateActive())
                                {
                                    TESPackage* pDialoguePkg = pActivator->MobileObject::GetCurrentPackage();
                                    if (!GetPackageDialogueNoHeadtrack(pDialoguePkg) && !pDialoguePkg->GetDialogueDoNotControlTarget())
                                        pTarget->SetReferenceHeading(*static_cast<const TESObjectREFR*>(pActivator)->GetPos(), false);
                                }
                                else
                                {
                                    pTarget->SetReferenceHeading(*static_cast<const TESObjectREFR*>(pActivator)->GetPos(), false);
                                }
                            }
                            if (!pActivator->IsCombatStateActive() && pActivator->IsCharacter() && pTarget->IsCharacter())
                            {
                                pActivator->GetProcess()->SetProcessTarget(pActivator, 1);
                                if (pActivator->vfn_280(pTarget, 0, 0, 1, 0, 0, 0, 0, 0))
                                {
                                    pActivator->GetProcess()->SetProcessTarget(pActivator, 2);
                                    pProcess->SetProcessTarget(pTarget, 2);
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                if (pActivator == g_thePlayer)
                {
                    OpenDialogueMenu(1, apItemActivated, 0, 0, 1, false);
                }
                else if (apObjecttoGet)
                {
                    TESNPC* pObjectNPC = dynamic_cast<TESNPC*>(apObjecttoGet);
                    if (!pObjectNPC)
                        apItemActivated->RemoveItem(apObjecttoGet, 0, aicount, false, 0, pActivator, 0, 0, true, false);
                }
            }
        }
        else if (pTarget && pTarget->GetCombatController() && pActivator == g_thePlayer &&
                 pTarget->GetCombatController()->GetLoading())
        {
            char szMessage[200];
            sprintf(szMessage, "%s %s", TESFullName::GetFullName(), DAT_011cf594.IsContentAvailable());
            ShowMessage(szMessage, 0, 0, 0, 2.0f, false);
            return false;
        }
        return true;
    }
    return false;
}
