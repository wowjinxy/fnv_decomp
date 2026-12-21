#pragma once

#include "NiPoint3.h"
#if !defined(FNV64_BSSIMPLELIST_DEFINED) && !defined(FNV_LAYOUT_SUPPORT_H) && !defined(FNV_EXTRADATAOBJECTS_PRIVATE_LAYOUT_SUPPORT_H)
#include "BSSimpleList.h"
#endif
#include "NiPointer.h"

struct tagPOINT;
struct tagRECT;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BhkPickData;
class CloningProcess;
class GO;
class GridCell;
class GridCellArray;
class GridCellData;
class GridDistantArray;
class GridLand;
class ImageSpaceModifierInstance;
class LeveledActorEntry;
class LoadedAreaBound;
class MgrNode;
class NavMeshInfoMap;
class NiAVObject;
class NiCamera;
class NiDirectionalLight;
class NiFogProperty;
class NiGeometry;
class NiNode;
class NiObject;
class NiPick;
class NiSourceTexture;
class NiTexture;
class Pathing;
class P3X;
class PickData;
class QueuedReference;
class QueuedFile;
class NiColorA;
class Sky;
class SourcePtr;
class TES__ParticleObjectCache;
class TESActorBase;
class TESForm;
class TESFormList;
class TESLandTexture;
class TESObject;
class TESObjectCELL;
class TESObjectLAND;
class TESObjectREFR;
class TESRegion;
class TESSound;
class TESWorldSpace;
#include "NiPoint3.h"
class TESWaterSystem;

#define TES_ADD_DEAD_COUNT Add##Dead##Count

// pdb: class TES, size 0xc4, 49 members
class TES
{
public:
    virtual void vf00();

    GridDistantArray* pGridDistantA; // src: XBOX_RETAIL_PDB +0x4 (old: m_pGridDistantArray)
    GridCellArray* pGridCellA; // src: XBOX_RETAIL_PDB +0x8 (old: m_pGridCells)
    NiNode* pObjRoot; // src: XBOX_RETAIL_PDB +0xc (old: m_pLandRootNode)
    NiNode* pObjLandRoot; // src: XBOX_RETAIL_PDB +0x10 (old: m_pWaterRootNode)
    NiNode* pObjLODWaterRoot; // src: XBOX_RETAIL_PDB +0x14 (old: m_pDistantLandRootNode)
    NiNode* pTempNodeManager; // src: XBOX_RETAIL_PDB +0x18 (old: m_pObjectRootNode)
    NiDirectionalLight* pObjLight; // src: XBOX_RETAIL_PDB +0x1c (old: m_pDirectionalLight)
    NiFogProperty* pObjFog; // src: XBOX_RETAIL_PDB +0x20 (old: m_pFogProperty)
    int iCurrentGridX; // src: XBOX_RETAIL_PDB +0x24 (old: iFirstValue)
    int iCurrentGridY; // src: XBOX_RETAIL_PDB +0x28 (old: iSecondValue)
    int iCurrentQueuedX; // src: XBOX_RETAIL_PDB +0x2c (old: m_iGridWidth)
    int iCurrentQueuedY; // src: XBOX_RETAIL_PDB +0x30 (old: m_iGridHeight)
    TESObjectCELL* pInteriorCell; // src: XBOX_RETAIL_PDB +0x34 (old: m_pReferenceCell)
    TESObjectCELL** pInteriorBuffer; // src: XBOX_RETAIL_PDB +0x38 (old: m_ppCellBufferA)
    TESObjectCELL** pExteriorBuffer; // src: XBOX_RETAIL_PDB +0x3c (old: m_ppCellBufferB)
    unsigned int iTempInteriorBufferSize; // src: XBOX_RETAIL_PDB +0x40 (old: m_uiGridCellCountX)
    unsigned int iTempExteriorBufferSize; // src: XBOX_RETAIL_PDB +0x44 (old: m_uiGridCellCountY)
    int iSaveGridX; // src: XBOX_RETAIL_PDB +0x48 (old: m_iCurrentGridX)
    int iSaveGridY; // src: XBOX_RETAIL_PDB +0x4c (old: m_iCurrentGridY)
    bool bCollisionBoxes; // src: XBOX_RETAIL_PDB +0x50 (old: m_bFirstCellGridFlag)
    bool bRunningCellTests; // src: XBOX_RETAIL_PDB +0x51 (old: m_bSecondCellGridFlag)
    bool bRunningCellTests2; // src: XBOX_RETAIL_PDB +0x52 (old: m_bThirdCellGridFlag)
    bool bRunningSubmergedObjectTest; // src: XBOX_RETAIL_PDB +0x53 (old: m_bFourthCellGridFlag)
    void(__cdecl* pfnTACCallbackFunc)(TESObjectCELL*, void*); // src: XBOX_RETAIL_PDB +0x54 (old: m_pfnCellCallback)
    void* pTACCallbackData; // src: XBOX_RETAIL_PDB +0x58 (old: m_pCellCallbackContext)
    TESRegion* pTACRegionFilter; // src: XBOX_RETAIL_PDB +0x5c (old: m_pCurrentRegion)
    bool bShowLANDborders; // src: XBOX_RETAIL_PDB +0x60 (old: m_bHasCurrentRegion)
    unsigned char layoutPadding61[3];
    TESWaterSystem* pWaterSystem; // src: XBOX_RETAIL_PDB +0x64 (old: m_pCurrentClimate)
    Sky* pSky; // src: XBOX_RETAIL_PDB +0x68 (old: pWeatherSky)
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers; // PC +0x6c
    unsigned int iTotalToLoad; // src: XBOX_RETAIL_PDB +0x74 (old: m_uiNextImageSpaceModifierId)
    unsigned int iLoaded; // src: XBOX_RETAIL_PDB +0x78 (old: m_uiImageSpaceModifierCount)
    bool bDisablePercentageUpdate; // src: XBOX_RETAIL_PDB +0x7c (old: m_bImageSpaceStateFlag)
    bool bUpdateGridString; // src: XBOX_RETAIL_PDB +0x7d (old: m_bSkyStateFlag)
    unsigned char layoutPadding7E[2];
    float fCell_delta_x; // src: XBOX_RETAIL_PDB +0x80 (old: m_fFirstWorldspaceValue)
    float fCell_delta_y; // src: XBOX_RETAIL_PDB +0x84 (old: m_fSecondWorldspaceValue)
    TESWorldSpace* pWorldSpace; // src: XBOX_RETAIL_PDB +0x88 (old: m_pContainingWorldspace)
    BSSimpleList<TESObjectCELL*> listLastLoadedExteriors; // src: XBOX_RETAIL_PDB +0x8c (old: m_kWorldspaceCellList)
    BSSimpleList<TESObjectREFR*> ListofBedsAndChairs; // src: XBOX_RETAIL_PDB +0x94 (old: m_kTemporaryReferences)
    BSSimpleList<LeveledActorEntry*> DeadCount; // src: XBOX_RETAIL_PDB +0x9c (old: m_kLeveledActorEntries)
    QueuedFile* spPreloadedAddonNodes; // src: XBOX_RETAIL_PDB +0xa4 (old: m_spWorldspaceQueuedFile)
    NiSourceTexture* BloodDecalPreload1; // src: XBOX_RETAIL_PDB +0xa8 (old: m_pSourceTexture)
    QueuedFile* spPreloadedForms; // src: XBOX_RETAIL_PDB +0xac (old: m_spQueuedFile)
    TES__ParticleObjectCache* pParticleCacheHead; // src: XBOX_RETAIL_PDB +0xb0 (old: m_pParticleObjectCache)
    bool bFadeWhenLoading; // src: XBOX_RETAIL_PDB +0xb4 (old: m_bFirstTESStateFlag)
    bool bAllowUnusedPurge; // src: XBOX_RETAIL_PDB +0xb5 (old: m_bSecondTESStateFlag)
    unsigned char layoutPaddingB6[2];
    unsigned int iPlaceableWaterCount; // src: XBOX_RETAIL_PDB +0xb8 (old: m_uiNavMeshStateValue)
    NavMeshInfoMap* pNavMeshInfoMap; // src: XBOX_RETAIL_PDB +0xbc (old: m_pNavMeshInfoMap)
    NiPointer<LoadedAreaBound> spLoadedAreaBound;  // +0xC0; FindCellAtPosition 0x00452580 reads it through operator T* (0x00559450) // src: XBOX_RETAIL_PDB +0xc0 (old: m_spLoadedAreaBound)

    void InitVars();
    NiNode* GetRoot();
    NiNode* GetTempNodeManager() const { return pTempNodeManager; }
    NiNode* GetLandRoot();
    NiNode* GetLODWaterRoot();
    GridCell* GetGridCell(int, int);
    NiDirectionalLight* GetLight();
    NiFogProperty* GetFog();
    TESObjectCELL* GetDetailedActorPathHandler();
    GridCellArray* GetGridCellA();
    void UpdateWater(NiAVObject*, float);
    void InitializeWater();
    void FreeWater();
    bool LoadAndBufferExterior(int, int, TESWorldSpace*, unsigned int);
    bool LoadAndBufferInterior(TESObjectCELL*);
    void InitGridCells(void*, bool);
    int FindCellAtPosition(void*, bool);
    void ResizeGrid(unsigned int);
    void SetTESActive(bool);
    void SetLODFadeDistance(float);
    void UpdateGrid();
    void InitializeTESManager(bool);
    void SyncCellActorHavok();
    void UpdateDeferredCellAnimationTransforms();
    void ProcessCellQueues(bool, bool);
    bool IsCellFreePending();
    bool HasCellToFree();
    void ClearCellsForWorld(TESWorldSpace*);
    bool IsCoordInLoadedArea(void*);
    bool IsCellBuffered(TESObjectCELL*, bool);
    void GetLoadedAreaBounds(tagRECT*, float);
    TESObjectCELL* LineIntersectsLoadedCells(void*, void*, NiPoint3*, float);
    void GetCellStrings(NiNode*);
    void GetCollideStrings(NiNode*);
    TESObjectCELL* IsCellInterior();
    void SetInterior(TESObjectCELL*);
    void ClearWorldSpace();
    TESWorldSpace* GetParentWorldSpace();
    void AssignWorldSpace(TESWorldSpace*);
    void GetSaveGridXY(tagPOINT*);
    void SetSaveGridXY(void*);
    void SetCellCallback(TESObjectCELL*, void*);
    void LeaveInterior(NiPoint3*);
    GridCell* FindFirstGridCellWithWater();
    TESObjectCELL* FindCellByGridCoordinates(int, int);
    GridCell* GetGridCellForCell(TESObjectCELL*);
    int GetCellPriority(TESObjectCELL*, NiPoint3*);
    TESObjectCELL* GetCellContainingPoint(NiPoint3);
    void RunScripts();
    void RunAnimations();
    void UpdateRefSounds();
    void SetAtmosphere(TESObjectCELL*);
    void SetTestAllCellsCallback(int*);
    void SetTestAllCellsCallbackData(void*);
    void SetTestAllCellsRegionFilter(TESRegion*);
    void TestAllCells(int);
    void TestSubmergedObjects();
    bool CellTestRunning();
    bool CellTestRunning2();
    bool SumbergedObjectTestRunning();
    void SetCellTestRunning(bool);
    void SetCellTestRunning2(bool);
    void RunCellTest(unsigned int);
    void EmptyStructPlaceholder(TESObjectCELL*, unsigned int, unsigned int);
    void BuildCountString(NiNode*);
    int GetFaceCount(NiNode*, bool);
    int InitializeTESResources(NiNode*);
    void CreateTextureImage(char*, void*, bool, bool);
    bool LoadCanopyShadowTexture(char*, unsigned int);
    void WriteTextureImage(NiTexture*, char*, int);
    NiAVObject* CreateDeepCopySameTextures(NiAVObject*, GridCellData*);
    void InitializeTESWorld(int, int, int, int);
    void InitializeTESWorld(TESObjectCELL*);
    void CancelExteriorCellLoads();
    void* GetLastLoadedExteriors();
    void* GetBedChairList();
    void ClearBedChairList();
    void* GetDeadCountList();
    void ClearDeadCountList();
    short GetDeadCount(TESActorBase*);
    void TES_ADD_DEAD_COUNT(TESActorBase*, short);
    void SetShowCollisionBounds(bool);
    bool GetShowCollisionBounds();
    void ShowCollisionBounds(bool, bool);
    void ShowCollisionBox(NiNode*);
    void ToggleCollisionGeometry();
    void TogglePrimitives();
    void SaveWorld(char*);
    void SetShowLandBorders(bool);
    bool GetShowLandBorders();
    void SetShowWater(bool);
    void SetLandRenderingOptions(int, bool, bool);
    bool PickLandscapeOnly(NiPick*, void*, void*);
    bool PickWaterDistance(NiPick*, void*, void*, float);
    bool PickWorldDistance(NiPick*, void*, void*, float, char);
    bool GetLandHeightAtPosition(void*, float*);
    bool GetSurfaceNormal(void*, NiPoint3*, NiPoint3*);
    bool GetSurfaceColor(void*, NiColorA*);
    NiGeometry* GetSurfaceGeometry(void*);
    TESLandTexture* GetLandTexture(void*);
    int GetLandMaterialType(void*);
    float GetLandFrictionValue(void*);
    float GetLandRestitutionValue(void*);
    bool LineVsLand(void*, void*, NiPoint3*, float);
    bool CanAttach3D(TESObjectREFR*);
    void GetCurrentWorldspace(TESObjectREFR*);
    void AttachModel(TESObjectREFR*, TESObjectCELL*, QueuedReference*, bool);
    void DetachModel(TESObjectREFR*);
    void UpdateGridLights();
    float UpdateTESState(void*, TESObjectCELL*);
    TESWaterSystem* GetWaterSystem();
    Sky* GetSky();
    void HideSky();
    void ShowSky();
    void UpdateSky(NiPoint3);
    void SetSkyMode(int);
    bool RefreshWorldState(bool, TESForm*, bool);
    void ShowLoadingAreaMessage(char*);
    GridDistantArray* GetGridDistantArray();
    void SetUpdateGridString();
    bool GetUpdateGridString();
    void UpdateExteriorCellBuffer();
    void MoveToEndOfExteriorBuffer(TESObjectCELL*);
    void RemoveCellFromExteriorBuffer(TESObjectCELL*, bool);
    void RemoveCellFromInteriorBuffer(TESObjectCELL*);
    void CreateFurnitureList();
    GridLand* FindGridLandForLand(TESObjectLAND*);
    void ToggleLoadFade();
    static bool ProcessVisibleBounds(NiNode*, bool);
    NiAVObject* Pick(BhkPickData*, bool);
    NiAVObject* Pick(BhkPickData*);
    NiAVObject* PickNI(BhkPickData*);
    static bool QCollisionDisableFlag();
    static void SetCollisionDisableFlag(bool);
    void ToggleCollision();
    unsigned short GetSaveSize();
    void SaveGame(BGSSaveGameBuffer*);
    void SaveGame();
    void LoadGame(BGSLoadGameBuffer*);
    void LoadGame();
    void FinishLoad();
    void ClearPersistentRef3DInLoadedCells();
    void ApplyLoadBuffer(BGSLoadGameBuffer*);
    void Revert(BGSLoadGameBuffer*);
    int GetCurrentGridX();
    int GetCurrentGridY();
    void SetCurrentGridX(int);
    void SetCurrentGridY(int);
    unsigned int GetExteriorBufferSize();
    TESObjectCELL* GetExteriorBufferCellByIndex(unsigned int);
    unsigned int GetInteriorBufferSize();
    TESObjectCELL* GetInteriorBufferCellByIndex(unsigned int);
    void InitializeTESData();
    void UpdateFadeNodesForAttachedCells();
    void LoadTESWorldData();
    void UnloadAddonNodes();
    void ProcessTESObjects();
    void UnloadDefaultModels();
    void PreloadPlaceableWaterNoiseTextures();
    void UnloadPlaceableWaterNoiseTextures();
    void InitializeTESCells();
    void UnPreloadForms();
    void ClearCachedForms();
    void AddTemporaryParticleObjectToCache(NiAVObject*);
    unsigned int GetUnusedCachedParticleObject(NiAVObject*, void*);
    void PurgeUnusedParticleObjects();
    static bool GetSelectivePurgeUnusedOnFastTravel();
    void SetAllowUnusedPurge(bool);
    bool GetAllowUnusedPurge();
    NavMeshInfoMap* GetNavMeshInfoMap();
    void IsCellAttached(NavMeshInfoMap*);
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> >* GetActiveImageSpaceModifierList()
    {
        return &listActiveImageSpaceModifiers;
    }
    static void InitializeMultiBounds();
    static void ClearMultiBoundResults();
    void UpdateMultiBoundResults(NiCamera*);
    void SetMultiBoundVisibility(bool, bool);
    void AddMultiBoundsToDebugLines(NiCamera*);
    static void RangedNodeVisibilityChangedCB(NiNode*, bool);
    static unsigned int RecursiveGetVertexCount(NiNode*, bool);
    static int GetModelResourceType(TESObject*);
    static void SetFadeOutObjectMult(float);
    static void SetFadeOutItemMult(float);
    static void SetFadeOutActorMult(float);
    void ResetFadeOutMultipliers();
    void InitializeTES();
    void IncrementPlaceableWaterCount();
    void DecrementPlaceableWaterCount();
    unsigned int QPlaceableWaterCount();
    static void InitFadeOutMultipliers();
    void UpdateLoadedCellsAtPosition(bool, NiPoint3*);
    void ProcessTESUpdate(void*, bool);
    bool IsCellBuffering();
    void ClearCellBuffers();
    void UpdateCellBuffers();
    bool IsBuffered(TESObjectCELL*);
    bool IsInteriorBuffered(TESObjectCELL*);
    void AddToBuffer(TESObjectCELL*);
    void AddCellToInteriorBuffer(TESObjectCELL*);
    unsigned int GetInteriorBufferCount(bool);
    bool IsExteriorBuffered(TESObjectCELL*);
    void AddCellToExteriorBuffer(TESObjectCELL*);
    unsigned int GetExteriorBufferCount(bool, TESWorldSpace*);
    void AddCollideObject(TESFormList*);
    void HideUnneededLandPasses();
    void HideFarLandNormalMaps();
    void SetHideLandBlendPassForGridCell(int, int, bool);
    void SetHideLandNormalMapForGridCell(int, int, bool);
    bool RemoveTextureImage(const char*, unsigned int);
    int FindCellAtPosition(const NiPoint3*, bool);
    void InitFromMatrix();
    void InitSoundGrid();
    void RefreshWorldState(int, int, int);
    void GridArrayLoad();
    static void RefreshWorldSpace();
    void ClearField88();
    void SetDawnSound(TESSound*);
    void ResetCachedValues();
    TESObjectCELL* GetPrevPath();
    TESWorldSpace* GetHitSound();
    void FinishLoadGame(BGSLoadGameBuffer*);
    TESWaterSystem* GetActorScale();
    void CreateTextureImage(const char*, NiSourceTexture*&, bool, bool);
    template <class TexturePointer>
    void CreateTextureImage(const char*, TexturePointer&, bool, bool);
    bool ApplyToObject(NiPick&, NiPoint3&, NiPoint3&, float, int);
    short FindActorBaseValue(TESActorBase*);
    bool ContainsCell(TESObjectCELL*);
    bool IsCellLoadedQ(TESObjectCELL*);
    void HandleLoadedCellQ(TESObjectCELL*);
    Sky* GetLogDate();
    void CallPathMgr(void*, void*, void*, float, float, void*);
    void ProcessItemNodes();
    TESObjectCELL* GetInteriorCell();
    bool IsRefUsable(TESObjectREFR*);
    NiObject* CreateDeepCopySameTextures(NiObject*, CloningProcess&);
    NiNode* CreateDeepCopySameTextures(NiNode*, CloningProcess&);
    float UpdateTESState(const NiPoint3&, unsigned int);
    void CreateTextureImage(const char*, GO&, bool, bool);
    Pathing* GetActiveCell(unsigned int);
    float GetCellHeightAtPosition(NiPoint3*, int);
    void ClearList();
    void* GetActiveCell(void*, void*);
    void Pick(PickData&);
    void* GetActiveCell(void*);
    void FUN_00451020(tagRECT*, float);
    bool FUN_004511e0(TESObjectCELL*, bool);
    bool FUN_004511e0(TESObjectCELL*, int);
    bool FUN_004511e0(TESForm*, int);
    void TES_InitGridCells(const NiPoint3*, bool);
    void FUN_00452490(int);
    void TES_SetUpdateGridString();
    void TES_UpdateDeferredCellAnimationTransforms();
    void TES_ClearAllCells(int, int);
    bool TES_ClearOldestBufferedCell();
    void TES_UpdateRefSounds();
    int FUN_00456cb0(int);
    void FUN_004568c0(const char*, SourcePtr*, bool, bool);
    GridCell* GetGridCell_00457050(int, int);
    void TES_ShowLoadingAreaMessage(const char*);
    void* TES_GetCellPriority(TESObjectCELL*, int);
    void AddTempDebugObject(NiAVObject* apObject, float afTime);
    void UpdateCellMainThread();
    void TES_Revert(BGSLoadGameBuffer*);
    void TES_QueueReferencesForAttachedCells();
    void TES_UpdateFadeNodesForAttachedCells();
    BSSimpleList<TESObjectCELL*>* NiAVObject_GetWorldTranslate();
    void TES_InitDistantTextureBlending();
    void TES_ActivateAllSubmergedReferencesIslands();
    MgrNode* TES_GetBedChairList();
    bool Actor_CanMove();
    void Actor_SetPathfindingGoal(void*, void*, void*, float, void*);
    bool Actor_RequestRotate(P3X, bool);
    void Actor_SetShouldCheckMagicNode(unsigned char);
};

template <>
void TES::CreateTextureImage<NiPointer<NiSourceTexture>>(const char*, NiPointer<NiSourceTexture>&, bool, bool);

#undef TES_ADD_DEAD_COUNT
