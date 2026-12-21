#pragma once

#include "TESForm.h"
#include "ScriptHeaderData.h"
#include "MagicTarget.h"

class ArrHolder;
class CStringArgument;
class Data;
class ScriptHeaderView;
class ScriptLocalVariable;
class ScriptParameter;
class ExtraDataList;
class ScriptCompiler;
class ScriptEventList;
class ScriptLocals;
class ScriptReferencedObject;
class ScriptVariableInfo;
class TESObjectREFR;
class TESQuest;
enum COMPILER_NAME;

void __cdecl Script_InitActionList(TESObjectREFR* ownerObject, ExtraDataList* extra); // 0x005ac190

// pdb: class Script, size 0x54, bases: TESForm, 9 members
class Script : public TESForm
{
public:
    ScriptHeaderData m_header; // src: XBOX_RETAIL_PDB +0x18 (old: m_kHeader)
    char* m_text; // src: XBOX_RETAIL_PDB +0x2c (old: m_pText)
    char* m_data;
    float fProfilerTimer; // src: XBOX_RETAIL_PDB +0x34 (old: m_fValueAtOffset34)
    float fQuestScriptDelay; // src: XBOX_RETAIL_PDB +0x38 (old: fValueAtOffset38)
    float fQuestScriptGetSecondsBuffer; // src: XBOX_RETAIL_PDB +0x3c (old: m_fValueAtOffset3C)
    TESQuest* pOwnerQuest; // src: XBOX_RETAIL_PDB +0x40 (old: m_pOwnerQuest)
    BSSimpleList<ScriptReferencedObject*> listRefObjects; // src: XBOX_RETAIL_PDB +0x44 (old: m_kReferencedObjectList)
    BSSimpleList<ScriptVariableInfo*> listVariables; // src: XBOX_RETAIL_PDB +0x4c (old: m_kVariableList)

    Script();
    virtual ~Script();
    virtual void InitializeComponent();

    char* GetData();
    char* GetText();
    void SetText(const char* text);
    void CompileScriptText(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* reference);
    ScriptReferencedObject* GetReferencedObject(unsigned int index, ScriptLocals* locals);
    ScriptHeaderData* GetHeader();
    const char* GetVariableName(unsigned int index);
    void CopyResultScript(Script* script);
    void SetCompileData(unsigned int size, char* data);
    BSSimpleList<ScriptReferencedObject*>* GetReferencedObjectList();
    BSSimpleList<ScriptVariableInfo*>* GetVariableList();
    void InitItem(TESForm* apOwner);
    ScriptLocals* GetOrCreateScriptLocals();
    ScriptEventList* CreateEventList();
    void SetOwnerQuest(TESQuest* quest);
    bool Run(TESObjectREFR* reference, ScriptLocals* locals, TESObjectREFR* container, bool skip);
    void Run(TESObjectREFR* reference, ScriptLocals* locals, bool flag, bool skip);
    bool Run(Actor* actor, ScriptLocals* locals, bool flag, bool skip);
    void Run(void* reference, bool flag, bool flag2, bool skip);
    void RunScriptEffectUpdate(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals, float afSecondsElapsed);
    void GetLocalData();

    static bool GetLocalData(TESForm* form, ExtraDataList* extraData, unsigned int index);
    static bool __cdecl GetLocalData(void* form, void* extraData, unsigned int index);
    static bool GetValue(double& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                         Script* apScript, ScriptLocals* apScriptLocals, bool abEndian);
    static void SetScaleBase(TESObjectREFR* reference, float afValue);
    static void MoveReferenceToPosition(TESObjectREFR* reference, TESObjectREFR* apTargetRef,
                                       float afX, float afY, float afZ);
    static void MatchFaceGeometry(TESObjectREFR* reference, TESObjectREFR* apMatchActor, int aiValue);
    static bool __cdecl IsSexConditionFunction(TESObjectREFR* object, void* parameter,
                                               void* argument, double& result);
    static bool __cdecl IsConsolePlatform();

    void* FUN_0055b980();
    ScriptLocals* FUN_005abf60();
    bool FUN_005ac1e0(TESObjectREFR*, ScriptLocals*, TESObjectREFR*, bool);
    static bool HandleScriptLocals(TESObjectREFR*, void*, void*, double&);
    Data* FUN_00671d10();
    char GetByteAt(unsigned int i);
    char GetNavMeshAndTriangleForIndex(unsigned int aiIndex, unsigned int aRetNavMesh, unsigned int aRetTriangle);
    void RunScriptEffectStart(TESObjectREFR*, ScriptLocals*);
    static bool __cdecl GetActorSexConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool __cdecl GetPCIsSexConditionFunction(TESObjectREFR*, void*, void*, double&);
    bool Run(TESObjectREFR* subject, void* args);
    virtual void ClearData();
    virtual bool LoadForm(TESFile* file);
    bool Load(TESFile* pFile);
    virtual void CopyFrom(const TESForm* form);
    void ClearAllReferenceObjects();
    static void CopyListToView(BSSimpleList<ScriptVariableInfo*>* source, BSSimpleList<ScriptVariableInfo*>* dest, Script* script);
    static void CopyScriptReferences(BSSimpleList<ScriptReferencedObject*>* source, BSSimpleList<ScriptReferencedObject*>* dest, Script* script);
    BSSimpleList<ScriptLocalVariable*>* GetScriptEntryList();
    virtual void InitItem();
    static void CopyIdentifierBitsToValue(const unsigned int& id, double& value);
    static void InitializeScriptRuntime();
    static bool IsReferenceScriptActive(TESObjectREFR* ref);
    static bool IsReferenceScriptEnabled(TESObjectREFR* ref);
    static void ClearReferenceScriptState(TESObjectREFR* ref);
    static void ClearScriptLocalsForReference(TESObjectREFR* ref);
    static void SetScriptLocalsFromExtraData(TESObjectREFR* ref, ExtraDataList* extra);
    void ClearVariableList();
    void ClearLocalVariableRefObjects();
    void PathManagerImpl_Update();
    ScriptHeaderView* FUN_00500940();
    void InitFromCompileData(CStringArgument*);
    static bool OnHitWithFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool StopQuestFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ScriptEffectUpdateFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool SetAllyFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool SetDestroyedFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetCurrentTimeFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool SetScriptCondition(TESObjectREFR*, void*, void*, double&);
    static bool GetSecondsPassedFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateScriptResult(TESObjectREFR*, void*, void*, double&);
    static bool GetDead(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ResetScript(TESObjectREFR*, void*, void*, double&);
    static bool GetItemCount(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetSitting(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ReadScriptArguments(TESObjectREFR*, void*, void*, double&);
    static bool GetTalkedToPC(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool FindScriptVariable(TESObjectREFR*, void*, void*, double&);
    static bool GetIsRaining(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetIsRainingConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetInCell(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateCellMembership(TESObjectREFR*, void*, void*, double&);
    static bool GetInFaction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetScriptOperand(TESObjectREFR*, void*, void*, double&);
    static bool GetRandomPercent(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateRandomPercentage(TESObjectREFR*, void*, void*, double&);
    static bool GetLevel(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateReferenceLevel(TESObjectREFR*, void*, void*, double&);
    static void CheckFlagFunction(unsigned int, TESObjectREFR*, TESForm*, ScriptLocals*, double&);
    static bool OnAddFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnSellFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnEquipFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnUnequipFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnFireFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnOpenFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnCloseFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnGrabFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnReleaseFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnDestructionStageChangeFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnHitFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnDeathFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnStartCombatFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnCombatEndFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnSayToDoneFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnPackageStartFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnPackageEndFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnPackageChangeFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnLoadFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnResetFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnMagicEffectHitFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnTriggerFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnTriggerEnterFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool OnTriggerLeaveFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsIdlePlayingFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool CheckIdlePlaying(TESObjectREFR*, void*, void*, double&);
    static bool IsTalkingFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsTalkingConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetDayOfWeekFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ParseScript(TESObjectREFR*, void*, void*, double&);
    static bool IsPCSleepingFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsPlayerAsleep(TESObjectREFR*, void*, void*, double&);
    static bool GetDestroyedFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool HandleScriptOperation(TESObjectREFR*, void*, void*, double&);
    static bool HasBeenEatenFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool HasBeenEatenConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetUnconsciousFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ResolveScriptValue(TESObjectREFR*, void*, void*, double&);
    static bool IsInCombatFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsInCombatConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool IsInInteriorFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsInInteriorConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool EvaluateReferenceCondition(TESObjectREFR*, void*, void*, double&);
    static bool CheckActorCondition(TESObjectREFR*, void*, void*, double&);
    static bool GetStageConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool EvaluateFirstReferenceOperand(TESObjectREFR*, void*, void*, double&);
    static bool EvaluateSecondReferenceOperand(TESObjectREFR*, void*, void*, double&);
    static bool GetPosConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool EvaluateReferenceScriptValue(TESObjectREFR*, void*, void*, double&);
    static bool ResolveScriptReference(TESObjectREFR*, void*, void*, double&);
    static bool HasMagicEffectConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool EvaluateSeventhReferenceOperand(TESObjectREFR*, void*, void*, double&);
    static bool GetScriptParameter(TESObjectREFR*, void*, void*, double&);
    static bool HandleScriptExpression(TESObjectREFR*, void*, void*, double&);
    static bool GetScriptResult(TESObjectREFR*, void*, void*, double&);
    static bool AdvanceScriptInstruction(TESObjectREFR*, void*, void*, double&);
    static bool HandleScriptReference(TESObjectREFR*, void*, void*, double&);
    static bool GetPlayerEnemyofFactionConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetPCMiscStatConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool HandleScriptEvent(TESObjectREFR*, void*, void*, double&);
    static bool GetFactionRelationConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetMenuModeConditionFunction(TESObjectREFR*, void*, void*, double&);
    static bool GetQuestCompleted(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetQuestRunning(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetStage(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetDeadCount(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetQuestCompletedStatus(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool InvokeScriptFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetQuestCompletionState(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetStageDone(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ConvertScriptValue(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetInWorldspace(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetInSameCell(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetDetected(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetGlobalValue(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool IsCurrentFurnitureRef(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetIsID(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateScriptExpression(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool GetPCMiscStat(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool HandleScriptVariable(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool ReadScriptReference(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateParsedScriptFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool SetStageFunction(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateScriptCall(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    static bool EvaluateScriptCallback(const ScriptParameter*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, double&, unsigned int&);
    ArrHolder* GetData(int* found);
};
