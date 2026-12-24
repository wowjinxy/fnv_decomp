#include "../../include/NiRect.h"
#include "../../include/NiFrustum.h"
#include "../../include/NiPointer.h"
#include "../../include/NiCamera.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiNode.h"
#include "../../include/BSShaderAccumulator.h"

// Allocation-only view of the shared layout.
// local form of BSShaderAccumulator: 0x004eaa00/0x004eaf80/0x004ebef0 need sized constructor-unwind delete (0x00aa1460).
class WaterAccumulatorAllocation : public BSShaderAccumulator
{
public:
    WaterAccumulatorAllocation(int mode, unsigned int first, unsigned int last); // exe 0x00b660d0
    static void operator delete(void* memory, unsigned int bytes); // exe 0x00aa1460
};

#include "../../include/BGSPlaceableWater.h"
#include "../../include/BSSimpleArray.h"
#include "../../include/GO.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/NP.h"
#include "../../include/NiAVObject.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiRenderer.h"
#include "../../include/NiTPointerMap.h"
// LocalPoint3Ext: unit-local copy of the former shared stand-in NiPoint3_ext. Same layout as NiPoint3; with NiPoint3, 0x004ebbe0 (NiPoint3.h's inline constructor/Dot change its code) does not match.
#include "../../include/NiPoint3.h"
class LocalPoint3Ext
{
  public:
    float x;
    float y;
    float z;

    typedef LocalPoint3Ext AimVector;

    __forceinline LocalPoint3Ext()
    {}
    LocalPoint3Ext(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}

    LocalPoint3Ext operator+(const LocalPoint3Ext& point) const
    {
        return LocalPoint3Ext(x + point.x, y + point.y, z + point.z);
    }
    LocalPoint3Ext operator-(const LocalPoint3Ext& point) const
    {
        return LocalPoint3Ext(x - point.x, y - point.y, z - point.z);
    }
    NiPoint3 operator-(const NiPoint3& point) const;
    float operator*(const LocalPoint3Ext& point) const
    {
        return x * point.x + y * point.y + z * point.z;
    }
    LocalPoint3Ext& operator*=(float scalar);
    LocalPoint3Ext& operator+=(const NiPoint3& point);
    friend LocalPoint3Ext operator*(float scalar, const LocalPoint3Ext& point)
    {
        return LocalPoint3Ext(scalar * point.x, scalar * point.y, scalar * point.z);
    }

    float Dot(const NiPoint3& point) const;
    float Dot(const LocalPoint3Ext& point) const;
    LocalPoint3Ext& Subtract(const LocalPoint3Ext& point);
    float GetLengthSquared();
    void ComputeMagnitude();
    float GetSquaredXYLength() const;
    float Length() const;

    AimVector SubtractIntoVector(const AimVector& point) const;
    LocalPoint3Ext SubtractIntoVector(const NiPoint3& point) const;
    NiPoint3* SubtractIntoVector(NiPoint3* output, const NiPoint3& point) const;
    AimVector FUN_00439e90(const AimVector& point) const;
    bool FUN_00439090(const AimVector& point) const;
    float FUN_00457990() const;
    void Unitize_004a0c10();
    void FUN_006815c0();
    float FUN_004a7290() const;
    float FUN_00457910();
    LocalPoint3Ext& ComputeValue_0063c8a0(const NiPoint3& point);
    NiPoint3 GetNegatedVector() const;
};
#include "../../include/NiPoint3.h"
#include "../../include/NiPoint3.h"
#include "../../include/Setting.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiPoint3.h"
#include <string.h>
#pragma intrinsic(memcpy)
#include "../../include/AutoMemContext.h"
#include "../../include/AutoMemHelper.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/NiColorA.h"
#include "../../include/NiUpdateData.h"
#include "../../include/NiMemObject.h"
#include "../../include/BSMultiBoundShape.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
// The inline Gamebryo bodies the BSMultiBound constructor expands (/Ob1).
inline void NiRefObject::IncRefCount()
{
    InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
}
inline void NiRefObject::DecRefCount()
{
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&m_uiRefCount)) == 0)
        DeleteThis();
}
// Inline bodies used by BSMultiBound's constructor.
template <class T> inline NiPointer<T>::NiPointer()
{
    m_pObject = 0;
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(T* object) : m_pObject(object)
{
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::~NiPointer()
{
    if (m_pObject != 0)
        m_pObject->DecRefCount();
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* object)
{
    if (m_pObject != object)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = object;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}
#include "../../include/BSMultiBound.h"

// Initializes the two members of BSMultiBound to zero.
// @fnv 0x00c35e00
// pdb: BSMultiBound::BSMultiBound | BSMultiBound.obj | retail, upstream name already matches, high
BSMultiBound::BSMultiBound()
{
    uiBoundFrameCount = 0;
    spShape = 0;
}

// Keep the unrelated legacy world declarations separate from shared renderer types.
// fallout_shared/teswater.cpp: BGSPlaceableWater, TESObjectCELL, TESWaterSystem, Owner and more (135 functions)

#include "teswater_work.h"
#include "../../include/ImageSpaceEffectParam.h"

// Updates the exterior cell grid around location, queues neighbouring cells, refreshes worldspace and physics, and returns 1 when the grid changed or 0 otherwise.
// @fnv 0x00452580
// pdb: TES::UpdateCurrentGridCell | TES.obj | retail, call graph, high
// pdb params: apPos, abAllowPartialRemovals
// pdb locals: floadDistance, bmenudisplayed, inewY, ideltaY, irunningTasks, ideltaX, inewX, bsavegameLoading, x, y, icellx, icelly, iqueuex, ideltay, ideltax, ihalfgrid, iqueuey, iy, ix, bmoveImmediate
int TES::FindCellAtPosition(const NiPoint3* apPos, bool abAllowPartialRemovals)
{
    NiAVObject_GetWorldTranslate()->RemoveAll();
    InitFromMatrix();
    if (DAT_011c3c0c && !DAT_011f94aa && !IsCellInterior())
    {
        DAT_011c3c0c = false;
        InitSoundGrid();
    }
    if (g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading())
        ((LoadedAreaBound*)spLoadedAreaBound)->FUN_00628da0();
    ((LoadedAreaBound*)spLoadedAreaBound)->LoadedAreaBound_Update(GetDetailedActorPathHandler(), pGridCellA);
    if (!g_dataHandler)
        return 0;
    if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff)
    {
        if (apPos)
        {
            iCurrentGridX = TruncateFloatToInt(apPos->x) >> 12;
            iCurrentGridY = TruncateFloatToInt(apPos->y) >> 12;
            iCurrentQueuedX = iCurrentGridX;
            iCurrentQueuedY = iCurrentGridY;
        }
        RefreshWorldState(1, (int)pWorldSpace, 0);
        TES_InitGridCells(apPos, false);
        return 1;
    }
    struct WorldCoordinates
    {
        int x;
        int y;
    } position;
    position.x = TruncateFloatToInt(apPos->x);
    position.y = TruncateFloatToInt(apPos->y);
    int iGridDeltaX = position.x - ((iCurrentGridX << 12) + 2048);
    int iDeltaY = position.y - ((iCurrentGridY << 12) + 2048);
    float fThreshold = 4096.0f;
    if ((unsigned int)*DAT_011c63cc.Int() == 3)
        fThreshold = 3072.0f;
    fCell_delta_x = fThreshold - FUN_00ec7d40(iGridDeltaX);
    fCell_delta_y = fThreshold - FUN_00ec7d40(iDeltaY);
    bool bIsLoading = false;
    bIsLoading = g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading();
    if (fCell_delta_x > 0.0 && fCell_delta_y > 0.0 && !bIsLoading)
    {
        if (*DAT_011c9670.Bool() && !IsCellInterior())
        {
            int iQueueX = position.x >> 12;
            int iQueueY = position.y >> 12;
            if (iCurrentQueuedX != iQueueX || iCurrentQueuedY != iQueueY)
            {
                if (*DAT_011c3d40.Bool() && GetInteriorBufferCount(true))
                    SetTESActive(false);
                int iHalfGridCount = (unsigned int)*DAT_011c63cc.Int() >> 1;
                int iQueuedX = iCurrentQueuedX;
                int iQueueDX;
                if (iQueueDX = iQueueX - iCurrentQueuedX)
                {
                    iQueuedX += (iHalfGridCount + 1) * iQueueDX;
                    for (int j = -iHalfGridCount; j <= iHalfGridCount; j++)
                        DAT_011c9618->ExteriorCellLoader_QueueCellLoad(FindCellByGridCoordinates(iQueuedX, j + iCurrentQueuedY));
                }
                int iY = iCurrentQueuedY;
                int iQueueDY;
                if (iQueueDY = iQueueY - iCurrentQueuedY)
                {
                    iY += (iHalfGridCount + 1) * iQueueDY;
                    for (int j = -iHalfGridCount; j <= iHalfGridCount; j++)
                        DAT_011c9618->ExteriorCellLoader_QueueCellLoad(FindCellByGridCoordinates(j + iCurrentQueuedX, iY));
                }
                if (iQueueDX && iQueueDY)
                    DAT_011c9618->ExteriorCellLoader_QueueCellLoad(FindCellByGridCoordinates(iQueuedX, iY));
            }
            iCurrentQueuedX = iQueueX;
            iCurrentQueuedY = iQueueY;
        }
        return 0;
    }
    BSTaskThread_SetUpdateSleepEnabled(false);
    bool bIsLoadingMenu = Interface::IsGamePaused();
    if (!bIsLoadingMenu && DAT_011c9618->CallVirtual17() && !g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading())
    {
        TES_ShowLoadingAreaMessage("Loading Area (queued cells)...");
        bIsLoadingMenu = true;
    }
    int iGridX = position.x >> 12;
    int iGridY = position.y >> 12;
    if (g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading() && g_BGSSaveLoadGame->IsFlag20Set())
    {
        iGridX = iCurrentGridX;
        iGridY = iCurrentGridY;
    }
    iGridDeltaX = iGridX - iCurrentGridX;
    iDeltaY = iGridY - iCurrentGridY;
    iCurrentGridX = iGridX;
    iCurrentGridY = iGridY;
    iCurrentQueuedX = iCurrentGridX;
    iCurrentQueuedY = iCurrentGridY;
    DAT_011f9634 = DAT_011f962c;
    DAT_011f962c = NiPoint2((iCurrentGridX + 0.5) * 4096.0, (iCurrentGridY + 0.5) * 4096.0);
    if (DAT_011f9634.HasEqualFloatPair(DAT_011f4980) || FUN_00ec7d40(iGridDeltaX) > 1 || FUN_00ec7d40(iDeltaY) > 1)
        DAT_011f9634 = DAT_011f962c;
    DAT_011f94ac = BSShaderManager_GetTimer(false);
    DAT_011c3c0c = true;
    DAT_011f94aa = DAT_011c3c0c;
    InitFromMatrix();
    InitSoundGrid();
    DAT_011c9618->PostProcessCompletedTasks();
    int iQueued = DAT_011c9618->ExteriorCellLoader_TryCancelTasks();
    if (iQueued)
        DAT_011c9618->ExteriorCellLoader_WaitForTasks();
    if (!IsCellInterior() || bIsLoading)
    {
        if (*DAT_011c3d40.Bool() && GetInteriorBufferCount(true))
            SetTESActive(false);
        if (!GetParentWorldSpace())
            AssignWorldSpace(g_dataHandler->GetSourceFiles()->GetItem());
        bool bMovedFar = false;
        if (FUN_00ec7d40(iGridDeltaX) > 1 || FUN_00ec7d40(iDeltaY) > 1)
            bMovedFar = true;
        if (TESObjectCELL::GetExteriorbhkWorld())
        {
            if (bMovedFar || !abAllowPartialRemovals)
            {
                TESObjectCELL::GetExteriorbhkWorld()->bhkWorld_StopBatchingAdds(false);
                TESObjectCELL::GetExteriorbhkWorld()->SetWorldActive(false);
            }
            TESObjectCELL::GetExteriorbhkWorld()->bhkWorld_StartBatchingRemovals();
        }
        pGridCellA->SetGridPosition(iGridX, iGridY);
        if (TESObjectCELL::GetExteriorbhkWorld())
        {
            if (!bIsLoadingMenu && (!bMovedFar || !DAT_011c9618->CallVirtual17()))
                TESObjectCELL::GetExteriorbhkWorld()->RefreshWorld();
            if (bMovedFar)
                TESObjectCELL::GetExteriorbhkWorld()->SetWorldActive(false);
            else
                TESObjectCELL::GetExteriorbhkWorld()->SetWorldActive(abAllowPartialRemovals);
        }
        if (!bIsLoadingMenu && !IsCellBuffering() && !g_BGSSaveLoadGame->BGSSaveLoadGame_GetSaveGameLoading())
        {
            TES_ShowLoadingAreaMessage("Loading Area (unloaded cells)...");
            bIsLoadingMenu = true;
        }
        if (FUN_00ec7d40(iGridDeltaX) > 1 || FUN_00ec7d40(iDeltaY) > 1)
            SetSkyMode(0);
        if (TESObjectCELL::GetExteriorbhkWorld())
            TESObjectCELL::GetExteriorbhkWorld()->bhkWorld_StartBatchingAdds();
        GridArrayLoad();
        TES_SetUpdateGridString();
        if (TESObjectCELL::GetExteriorbhkWorld())
        {
            if (bMovedFar)
                TESObjectCELL::GetExteriorbhkWorld()->bhkWorld_StopBatchingAdds(false);
            else
                TESObjectCELL::GetExteriorbhkWorld()->bhkWorld_StopBatchingAdds(abAllowPartialRemovals);
        }
    }
    SetTESActive(false);
    RefreshWorldSpace();
    if (!IsCellInterior())
        pWorldSpace->GetWorldTerrainManager()->Update(*((const TESObjectREFR*)g_thePlayer)->GetPos(), 15);
    BSTaskThread_SetUpdateSleepEnabled(true);
    return 1;
}

// @fnv 0x004e59f0
// pdb: TESWaterSystem::FindWaterGroup | TESWater.obj | retail, call graph (shared callers), high
// pdb params: apWaterRef, apObjectRef, afWaterHeight
// pdb locals: pgroup, next, pwatertype, n, iter, p, reflplane, nextWater, iterWater, pwaterRef
WaterSurface* TESWaterSystem::GetWaterZone(TESObjectREFR* apWaterRef, TESObjectREFR* apObjectRef, float afWaterHeight)
{
    NiPoint3 kNormal(0.0f, 0.0f, 1.0f);
    NiPoint3 kPosition = NiPoint3::ZERO;
    TESWaterForm* m_pOwningWater = 0;
    if (apWaterRef)
    {
        if (!apWaterRef->GetNiNode())
            return 0;
        kNormal = apWaterRef->GetNiNode()->NiAVObject_GetWorldRotate().m_Rotate * kNormal;
        kNormal.ComputeMagnitude();
        kPosition = apWaterRef->GetNiNode()->NiAVObject_GetWorldTranslate();
        m_pOwningWater = ((const TESObject*)apWaterRef->GetObjectReference())->GetAssociatedWaterForm();
    }
    else
    {
        kPosition = NiPoint3(0.0f, 0.0f, afWaterHeight);
        m_pOwningWater = apObjectRef->GetParentCell()->GetAssociatedWaterForm();
    }
    NiPlane m_kFogPlane(kNormal, kPosition);
    void* pGroupPos = m_kWaterZoneList.GetHeadPos();
    {
        void* pNextPos = 0;
        WaterSurface* pWaterGroup = 0;
        while (pGroupPos)
        {
            pNextPos = m_kWaterZoneList.GetNextPos(pGroupPos);
            if (pGroupPos)
            {
                pWaterGroup = m_kWaterZoneList.Get(pGroupPos);
                if (AreVectorsEqual(pWaterGroup->m_kWaterPlane.GetPlaneNormal(), m_kFogPlane.GetPlaneNormal(), 0.01f) &&
                    IsApproximatelyEqual(pWaterGroup->m_kWaterPlane.FUN_0084d030(), m_kFogPlane.FUN_0084d030(),
                                         0.01f) &&
                    pWaterGroup->m_pOwningWater == m_pOwningWater)
                {
                    if (!apWaterRef)
                        return pWaterGroup;
                    else
                    {
                        void* pPlaceablePos = pWaterGroup->m_kWaterReferences.GetHeadPos();
                        for (void* pNextRef = 0; pPlaceablePos;)
                        {
                            pNextRef = pWaterGroup->m_kWaterReferences.GetNextPos(pPlaceablePos);
                            if (pPlaceablePos)
                            {
                                TESObjectREFR* pRef = pWaterGroup->m_kWaterReferences.Get(pPlaceablePos);
                                if (!apWaterRef || pRef == apWaterRef)
                                    return pWaterGroup;
                                pPlaceablePos = pNextRef;
                            }
                        }
                    }
                }
            }
            pGroupPos = pNextPos;
        }
    }
    return 0;
}

// @fnv 0x004e5df0
// pdb: TESWaterSystem::RemoveTESObjectFromWaterGroup | TESWater.obj | retail, call graph (shared callers), medium
// pdb params: apWaterRef, apObjectRef, afWaterHeight
// pdb locals: pwatergroup
void TESWaterSystem::UpdateWaterZone(TESObjectREFR* apWaterRef, TESObjectREFR* apLookupRef, float afHeight)
{
    if (!apWaterRef && (!apLookupRef || !apLookupRef->GetParentCell()))
        return;
    WaterSurface* pGroup = GetWaterZone(apWaterRef, apLookupRef, afHeight);
    if (!pGroup)
        return;
    RemoveTESObjectFromWaterGroup(apLookupRef, pGroup);
}



struct FUN_004e2120_s
{
    void f(bool abUnderWater);
};
// @fnv 0x004e2120
void FUN_004e2120_s::f(bool abUnderWater)
{
    *((bool*)this + 0x167) = abUnderWater;
}

struct BSMultiBoundNode;
struct BSParticleSystemManager;
struct BSRenderedTexture;
struct Controls;
struct EngineGraphicsType;
struct HINSTANCE__;
struct HWND__;
struct NiRenderedTexture;
struct GraphicsRenderer;
struct SceneGraph;
struct Sun;
// pdb: class Main, size 0xac (here 0xb4), 25 members
struct Main
{
    void Main_AudioInit();
    void SetSceneRoot(NiNode*);
    void InitRenderer();
    void PreSwapProcess();
    void Swap();
    void PostSwapProcess();
    void DrawWorld_BeginRenderTarget(BSRenderedTexture*, bool, bool);
    void DrawWorld_ClearRenderTarget(BSRenderedTexture*, bool);
    void DrawWorld_CopyRenderTarget(BSRenderedTexture*, bool);
    void DrawWorld_ResolveRenderTarget(BSRenderedTexture*, bool);
    void DrawWorld_EndRenderTarget(BSRenderedTexture*);
    void DrawWorld_DoSunShafts(BSRenderedTexture*, ImageSpaceManager*, GraphicsRenderer*, Sun*);
    void DrawWorld_StopRenderTarget(bool, BSRenderedTexture*);
    void DrawWorld_RenderGeometry(NiGeometry*, GraphicsRenderer*);
    void DrawWorld_CopyDepth(bool, BSRenderedTexture*, GraphicsRenderer*, BSRenderedTexture*);
    void DrawWorld_DoDepth(BSShaderAccumulator*, BSRenderedTexture*);
    void DrawWorld_DoVolumetricFog(BSShaderAccumulator*, BSRenderedTexture*);
    void DrawWorld_FinishRender();
    void DrawWorld_PrepareRender();
    void DrawWorld_RenderSunGeometry(GraphicsRenderer*, NiGeometry*, Sun*, BSRenderedTexture*);
    void DrawWorld_DoVelocity(ImageSpaceManager*, GraphicsRenderer*, BSRenderedTexture*);
    void DrawWorld_DoImageSpace(ImageSpaceManager*, GraphicsRenderer*, bool, BSRenderedTexture*);
    void DrawWorld_Navmesh();
    void DrawWorld_RestartRenderTexture(BSRenderedTexture*, bool, unsigned int);
    void DrawWorld_VATS(bool);
    void DrawWorld_RenderAccumulator(BSShaderAccumulator*, BSRenderedTexture*);
    void DrawWorld_ResolveColor(BSRenderedTexture*);
    void DrawWorld_ResolveDepth(BSRenderedTexture*);
    void DrawWorld_ClearRenderState();
    void DrawWorld_WaitForParallelUpdate();
    Sun* DrawWorld_Init();
    bool DrawWorld_VATSOcclusionQuery();
    void DrawWorld_PrepareScreenSplatter();
    BSRenderedTexture* DrawWorld_GetRenderTarget(GraphicsRenderer*, BSRenderedTexture*, bool, bool);
    void DrawWorld_RenderSun(Sun*, bool, bool, bool);
    void DrawWorld_ScreenSplatter(GraphicsRenderer*);
    void DrawWorld_PostScreenSplatter();
    void DrawWorld_Finalize();
    void OnIdle_ScaleLOD();
    void OnIdle_FixActorBones();
    void OnIdle_UpdateMessageBox();
    void OnIdle_UpdateTimer();
    void OnIdle_ProcessPostTimerTask();
    void OnIdle_ProcessTaskBeforeGridA();
    void OnIdle_ProcessTaskBeforeGridB();
    void OnIdle_ProcessTaskBeforeGridC();
    void OnIdle_ProcessTaskBeforeGridD();
    void OnIdle_UpdateCurrentGridCell();
    void OnIdle_ProcessTaskBeforeInterface();
    void OnIdle_DoInterfaceIdle();
    void OnIdle_UpdateImageSpace(bool);
    void OnIdle_ProcessPostImageSpaceTask();
    bool UpdateTextures(float);
    bool IsLocationHighDetail(void*);
    void ForceUpdateTextures();
    void RestoreTextureRangeDefaults();
    void RunCameraPath();
    void OnGameLoaded();
    void RunScripts();
    void DrawDebugText();
    static TESObjectREFR* GetDebugTextRef();
    static void ClearDebugTextRef();
    void QuitGame();
    void ResetGame();
    void SetGame();
    bool GameReset();
    bool GameOver();
    void GameInitialize();
    bool GameReload();
    bool IsSaveLoadActive();
    void ChangeSignedInPlayer();
    void SetSignedInState(bool);
    static void ForceFileCacheCallback(bool);
    static void ClearCustomLaunchData();
    void SetCustomLaunchData(EngineGraphicsType*);
    bool IsThisAReboot();
    void SetActive(bool);
    bool GetActive();
    void SetOnIdle(bool);
    bool GetOnIdle();
    HWND__* GetWindow();
    HINSTANCE__* GetInstance();
    unsigned long GetThread();
    void* GetThreadHandle();
    Controls* GetInputControls();
    bool WmMouseMove(int, int);
    void RefreshAfterSave();
    static NiAVObject* GetSceneGraph(int);
    static SceneGraph* GetWorldSceneGraph();
    static NiNode* WorldRootNode();
    static NiCamera* WorldRootCamera();
    static BSMultiBoundNode* SkyRootNode();
    static NiNode* WeatherRootNode();
    static SceneGraph* MenuRootNode();
    static NiCamera* MenuRootCamera();
    static SceneGraph* MenuRootNode3D();
    static NiCamera* MenuRootCamera3D();
    static void FreeMenuRootNode();
    static void FreeMenuRootNode3D();
    static void CreateMenuRootNode();
    static void CreateMenuRootNode3D();
    static NiNode* LandLODNode();
    static NiNode* ObjectLODNode();
    static NiNode* WaterLODNode();
    static void SetSceneIsComplex(bool);
    static bool GetSceneIsComplex();
    static BSParticleSystemManager* GetMasterParticleSystemManager();
    void RunFrame();
    bool QQuit();
    static unsigned int QFrameCount();
    bool GetFreezeTime();
    void SetFreezeTime(bool);
    bool GetFlyCamera();
    void SetFlyCamera(bool);
    NiRenderedTexture* GetMenuBGTexture();
    static float QFrameAnimTime();
    static bool QFaderToBlackVisible();
    static bool GetOpenConsole();
    static void SetOpenConsole(bool);
    BSShaderAccumulator* QDrawWorldAccum();
    void TakeMenuBackgroundPicture();
    bool ArePathsEqual(char*, char*);
    void* __vecDelDtor(unsigned int);
    bool m_bStateFlag;
    bool m_bSecondaryStateFlag;
    bool m_bTertiaryStateFlag;
    bool m_bFourthStateFlag;
    bool m_bFifthStateFlag;
    bool m_bSixthStateFlag;
    bool m_bSeventhStateFlag;
    bool m_bEighthStateFlag;
    EngineGraphicsType* m_pAssociatedObject;
    bool m_bWindowActive;
    char _pad_d[3];
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    unsigned long m_uiThreadId;
    void* m_pUserData;
    char m_cBuffer20A[20];
    char TaskProcessor[40];
    char m_cBuffer20B[20];
    char m_cBuffer40A[40];
    char m_acDataA[4];
    char m_acDataB[4];
    char m_acDataC[4];
    char m_acDataD[4];
    char m_acStateData[4];
    bool m_bStateDataFlag;
    char _pad_ad[3];
    char m_acTrailingData[4];
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 583
typedef char _sizecheck_Main[sizeof(Main) == 180 ? 1 : -1];
#endif
#line 584
struct FUN_004e2190_shell : public Main
{
    BSShaderAccumulator* Main_QDrawWorldAccum();
};

namespace teswater_detail {
}

// @fnv 0x004e2190
// src: XBOX_PDB 0x004e2190
// pdb: Main::QDrawWorldAccum | TESWater.obj | debug, upstream name already matches, high
BSShaderAccumulator* FUN_004e2190_shell::Main_QDrawWorldAccum()
{
    return (BSShaderAccumulator*)(const char*)(*(BSStringT<char>*)((char*)this + 0x88));
}

double __cdecl FUN_00ec9e10(double);

// @fnv 0x004e4450
// src: XBOX_PDB 0x004e4450
// pdb: ceilf | TESWater.obj | debug, upstream name already matches, high
// pdb params: _X
float __cdecl ceilf(float _X)
{
    return static_cast<float>(FUN_00ec9e10(_X));
}

float __cdecl fmodf(float, float);

// Wraps *aVal into [aMin, aMax] using FUN_004b1520 when it is out of range; returns early if aMin > aMax.
// @fnv 0x004e44f0
// src: XBOX_RETAIL_PDB 0x004e44f0
// pdb: BSWrap | TESWater.obj | retail, call graph (shared callers), high
// pdb params: aVal, aMin, aMax
void __cdecl BSWrap(float* aVal, float aMin, float aMax)
{
    if (aMin > aMax)
        return;

    if (*aVal > aMax)
    {
        *aVal = fmodf(*aVal - aMin, aMax - aMin) + aMin;
    }
    else if (*aVal < aMin)
    {
        *aVal = fmodf(*aVal - aMin, aMax - aMin) + aMax;
    }
}

namespace fnv_004e6540 {

// @fnv 0x004e6540
// src: XBOX_PDB 0x004e6540
// pdb: ShadowSceneLight::GetLight | TESWater.obj | debug, upstream name already matches, high
const char* __fastcall ShadowSceneLight_GetLight(char* this_ptr)
{
    return *(const BSStringT<char>*)(this_ptr + 0xf8);
}
}  // namespace fnv_004e6540

unsigned int __fastcall GetRendererFrameState(NiRenderer* renderer);

NiRenderer* __cdecl NiXenonRenderer_GetRenderer(void);

// @fnv 0x004e9510
// src: XBOX_DEBUG_PDB 0x004e9510 (was COMMUNITY)
// pdb: BSRenderedTexture::QOutsideFrame | TESWater.obj | debug, call graph (shared callers), high
bool __cdecl BSRenderedTexture_QOutsideFrame()
{
    return GetRendererFrameState(NiXenonRenderer_GetRenderer()) == 0;
}

// S9c10::GetPoint, S9c50::FUN_004e9c50 and FUN_004e8ec0_cls::UpdateWaterObjects construct a point with the out-of-line /Od NiPoint3() (0x006815c0), which the shared header's
// inline constructor does not reproduce under this unit's /Ob1.
struct NiPoint3_OutOfLineCtor : public NiPoint3
{
    NiPoint3_OutOfLineCtor();
    using NiPoint3::operator=;
};
struct M9c10
{
    void NiMatrix3_GetCol(unsigned int, NiPoint3&);
};
struct S9c10
{
    char pad[0x68];
    M9c10 m;
    NiPoint3 GetPoint();
};
// Calls m.FUN_00439f50 with 1 and an uninitialized NiPoint3, then returns that NiPoint3.
// @fnv 0x004e9c10
// pdb: NiCamera::GetWorldUpVector | TESWater.obj | debug, call graph (shared callers), high
// pdb locals: kUVector
NiPoint3 S9c10::GetPoint()
{
    NiPoint3_OutOfLineCtor k;
    m.NiMatrix3_GetCol(1, k);
    return k;
}

struct M9c50
{
    void NiMatrix3_GetCol(unsigned int, NiPoint3&);
};
struct S9c50
{
    char pad[0x68];
    M9c50 m;
    NiPoint3 NiCamera_GetWorldRightVector();
};
// Calls m.FUN_00439f50 with index 2 to fill a NiPoint3 and returns it.
// @fnv 0x004e9c50
// src: COMMUNITY 0x004e9c50
// pdb: NiCamera::GetWorldRightVector | TESWater.obj | debug, upstream name already matches, high
// pdb locals: kRVector
NiPoint3 S9c50::NiCamera_GetWorldRightVector()
{
    NiPoint3_OutOfLineCtor k;
    m.NiMatrix3_GetCol(2, k);
    return k;
}

// @fnv 0x004ea950
// src: XBOX_PDB 0x004ea950
int __fastcall BGSProjectile_GetData(int param_1)
{
    return param_1 + 0x60;
}

struct FUN_004eaf60_shell : public PlayerCharacter
{
    bool PlayerCharacter_Is3rdPerson();
};

// @fnv 0x004eaf60
// src: XBOX_PDB 0x004eaf60
// pdb: Main::WorldRootNode | TESWater.obj | debug, object-file gap fill, medium
bool FUN_004eaf60_shell::PlayerCharacter_Is3rdPerson()
{
    return *((bool*)this + 0x64a);
}

struct BSRenderedTexture;
struct ImageSpaceEffect;
struct ImageSpaceEffectParam;
struct ImageSpaceTexture;
struct NiScreenElements;
struct NiTexture;
struct GraphicsRenderer;
struct blob16
{
    char b[16];
};

#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 738
typedef char _sizecheck_ImageSpaceManager[sizeof(ImageSpaceManager) == 796 ? 1 : -1];
#endif
#line 739


// @fnv 0x004ebbc0
// src: XBOX_PDB 0x004ebbc0
ImageSpaceEffect* ImageSpaceManager::GetEffect_004ebbc0(int aiIndex)
{
    return (ImageSpaceEffect*)((BSSimpleArray<unsigned int, 1024>*)pEffectList)->GetAt(static_cast<unsigned int>(aiIndex));
}

extern double DAT_010231e8;

struct StackArgs_004ed230
{
    int aeType;
    float fScaledValue;
    float fMin;
};

// @fnv 0x004ed230
// src: XBOX_PDB 0x004ed230
float __fastcall TESWeather_GetWeatherData(const unsigned char* _this, StackArgs_004ed230 args)
{
    return (_this + args.aeType)[0xe0] * DAT_010231e8 * (args.fScaledValue - args.fMin) + args.fMin;
}

// @fnv 0x004ed270
bool __fastcall IsFlagBit2Set(const unsigned char* _this)
{
    return (_this[0xeb] & 4) != 0;
}

struct FUN_00507700_cls
{
    char pad[0xfc];
    float fMaxFarNearRatio;
    void NiCamera_SetMaxFarNearRatio(float fScaledValue);
};

// @fnv 0x00507700
// src: XBOX_PDB 0x00507700
void FUN_00507700_cls::NiCamera_SetMaxFarNearRatio(float afRatio)
{
    fMaxFarNearRatio = afRatio;
}

// @fnv 0x006447d0
// src: XBOX_PDB 0x006447d0
float __fastcall Sky_GetCurrentWeatherPct(const char* pThis)
{
    return *(const float*)(pThis + 0xf4);
}

struct S5460
{
    virtual void v0();
    virtual void* v1(unsigned int);
    void* data;
    unsigned int count;
    unsigned int cap;
    bool BSSimpleArray_NavMeshInfo_1024_ShouldGrow();
    unsigned int BSSimpleArray_NavMeshInfo_1024_GetNewSizeForGrow();
    void BSSimpleArray_NiPoint2_1024_ReallocateBuffer(unsigned int, unsigned int);
    unsigned int BSSimpleArray_NiPoint2_1024_AddUninitialized();
};
// @fnv 0x00845460
// src: XBOX_PDB 0x00845460
// pdb: BSSimpleArray<TESObjectWEAP *,1024>::Add | CombatState.obj | debug, object-file run extension, low
// pdb params: aValue
// pdb locals: iindex
unsigned int S5460::BSSimpleArray_NiPoint2_1024_AddUninitialized()
{
    if (BSSimpleArray_NavMeshInfo_1024_ShouldGrow())
    {
        if (cap == 0)
        {
            unsigned int uiNewCapacity = 4;
            data = v1(uiNewCapacity);
            cap = uiNewCapacity;
        }
        else
        {
            unsigned int uiNewCapacity = BSSimpleArray_NavMeshInfo_1024_GetNewSizeForGrow();
            BSSimpleArray_NiPoint2_1024_ReallocateBuffer(uiNewCapacity, count);
            cap = uiNewCapacity;
        }
    }
    count++;
    return count - 1;
}


extern Setting g_011c7b20;

// @fnv 0x004e2160
// src: COMMUNITY 0x004e2160
// pdb: TESWaterSystem::GetUseWaterShader | TESWater.obj | debug, upstream name already matches, high
bool TESWaterSystem_GetUseWaterShader()
{
    return *g_011c7b20.Bool();
}

extern unsigned char DAT_011c7a59;

// @fnv 0x004e2180
// src: COMMUNITY 0x004e2180
unsigned char TESWaterSystem_GetPlayerUnderwater()
{
    return DAT_011c7a59;
}

extern int g_011ca13c;

// @fnv 0x004e3260
// src: COMMUNITY 0x004e3260
int* __cdecl TESObjectCELL_GetAutoWaterReflectList()
{
    return &g_011ca13c;
}


// @fnv 0x004e32c0
// pdb: BGSPlaceableWater::IsLODWater | TESWater.obj | debug, call graph (shared callers), high
void __fastcall CheckWaterFlag8000000(BGSPlaceableWater* water)
{
    water->IsFlagSet(0x8000000);
}

struct FUN_004e45e0_shell
{
    float __thiscall GetFieldE8Float();
};

// @fnv 0x004e45e0
float __thiscall FUN_004e45e0_shell::GetFieldE8Float()
{
    return *(float*)((char*)this + 0xe8);
}

struct FUN_004e4600_shell
{
    float Projectile_GetSpreadLooking();
};

// @fnv 0x004e4600
// src: XBOX_PDB 0x004e4600
float FUN_004e4600_shell::Projectile_GetSpreadLooking()
{
    return *(float*)((char*)this + 0xf0);
}

struct FUN_004e4620_shell
{
    virtual ~FUN_004e4620_shell();
    float TESObjectWEAP_GetSpeed();
};

// @fnv 0x004e4620
// src: XBOX_PDB 0x004e4620
float FUN_004e4620_shell::TESObjectWEAP_GetSpeed()
{
    return *(float*)((char*)this + 0xf8);
}

struct FUN_004e4640_shell
{
    char GetByteAtOffset190();
};

// @fnv 0x004e4640
char FUN_004e4640_shell::GetByteAtOffset190()
{
    return *(char*)((char*)this + 0x190);
}

struct FUN_004e4660_shell
{
    void SetByteAtOffset190(unsigned char b);
};

// @fnv 0x004e4660
void FUN_004e4660_shell::SetByteAtOffset190(unsigned char abValue)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<unsigned char*>(this) + 0x190) = abValue;
}

extern int DAT_011ffe44;

// @fnv 0x004e4680
// src: COMMUNITY 0x004e4680
int ImageSpaceEffectNoise_GetInstance()
{
    return DAT_011ffe44;
}

struct FUN_004e4690_shell
{
    unsigned char GetByteAtOffset2B8();
};

// @fnv 0x004e4690
unsigned char FUN_004e4690_shell::GetByteAtOffset2B8()
{
    return *(unsigned char*)((char*)this + 0x2b8);
}

struct FUN_004e6560_class
{
    short __thiscall ShadowSceneLight_GetFrustumCull();
};

// @fnv 0x004e6560
// src: COMMUNITY 0x004e6560
short __thiscall FUN_004e6560_class::ShadowSceneLight_GetFrustumCull()
{
    return *reinterpret_cast<short*>(reinterpret_cast<char*>(this) + 0x110);
}

extern int DAT_011ff370;

// @fnv 0x004e69d0
// src: XBOX_PDB 0x004e69d0
int WaterShader_GetInstance()
{
    return DAT_011ff370;
}


struct FUN_004e69e0_shell
{
    NP m_NP;  // at offset 0x23c
    void WaterShader_SetWaterShaderReflectionTexture(void* ptexture);
};

// @fnv 0x004e69e0
// src: XBOX_PDB 0x004e69e0
// pdb: WaterShader::SetWaterShaderReflectionTexture | TESWater.obj | debug, upstream name already matches, high
// pdb params: ptexture
void FUN_004e69e0_shell::WaterShader_SetWaterShaderReflectionTexture(void* ptexture)
{
    *(NP*)((char*)this + 0x23c) = ptexture;
}

namespace fnv_004e6a00 {


struct FUN_004e6a00_shell
{
    NP* member_238;
    void AssignMember238(void* arg);
};

// @fnv 0x004e6a00
// pdb: WaterShader::SetWaterShaderNormalMapTexture | TESWater.obj | debug, object-file gap fill, medium
// pdb params: ptexture
void FUN_004e6a00_shell::AssignMember238(void* arg)
{
    ((NP*)(((char*)this) + 0x238))->operator=(arg);
}
}  // namespace fnv_004e6a00

namespace fnv_004e6a20 {


struct FUN_004e6a20_shell
{
    NP m_field;  // +0x248
    void SetParam(void* apParam);
};

// @fnv 0x004e6a20
// pdb: WaterShader::SetWaterShaderDetailTexture | TESWater.obj | debug, object-file gap fill, medium
// pdb params: ptexture
void FUN_004e6a20_shell::SetParam(void* apParam)
{
    *reinterpret_cast<NP*>(reinterpret_cast<char*>(this) + 0x248) = apParam;
}
}  // namespace fnv_004e6a20

namespace fnv_004e6a40 {


struct FUN_004e6a40_shell
{
    NP m_NP;  // +0x24c
    void WaterShader_SetWaterShaderNoiseMap(void* ptexture);
};

// @fnv 0x004e6a40
// src: XBOX_PDB 0x004e6a40
// pdb: WaterShader::SetWaterShaderNoiseMap | TESWater.obj | debug, upstream name already matches, high
// pdb params: ptexture
void FUN_004e6a40_shell::WaterShader_SetWaterShaderNoiseMap(void* ptexture)
{
    *(NP*)((char*)this + 0x24c) = ptexture;
}
}  // namespace fnv_004e6a40

extern int DAT_011ffff8;

// @fnv 0x004e6a60
// src: COMMUNITY 0x004e6a60
int ImageSpaceEffectWaterDisplacement_GetInstance()
{
    return DAT_011ffff8;
}

extern int DAT_0120006c;

// @fnv 0x004e6a70
// src: COMMUNITY 0x004e6a70
int __cdecl ImageSpaceEffectWaterFFT_GetInstance()
{
    return DAT_0120006c;
}

extern Setting g_011c7b2c;

struct FUN_004e7600_shell
{
    int __thiscall GetIntValue();
};

// @fnv 0x004e7600
int __thiscall FUN_004e7600_shell::GetIntValue()
{
    return *g_011c7b2c.Int();
}

// @fnv 0x004e9530
unsigned int __fastcall GetRendererFrameState(NiRenderer* renderer)
{
    return renderer->m_eFrameState;
}


extern unsigned short DAT_011f941c;

// Sets or clears bit (index % 16) of DAT_011f941c according to set.
// @fnv 0x004e9ce0
// src: COMMUNITY 0x004e9ce0
// pdb: BSShaderManager::SetRenderFlag | TESWater.obj | debug, upstream name already matches, high
// pdb params: aiFlag, abSetFlag
// pdb locals: uibit, uimask
void BSShaderManager_SetRenderFlag(int aiFlag, bool abSetFlag)
{
    unsigned int r = (unsigned int)aiFlag % 0x10;
    unsigned int uiMask = 1 << r;
    if (abSetFlag)
        DAT_011f941c |= uiMask;
    else
        DAT_011f941c &= ~uiMask;
}

struct FUN_004ea860_shell
{
    unsigned char bFlag;
    void BSShaderAccumulator_SetWaterReflection(unsigned char param);
};

// @fnv 0x004ea860
// src: COMMUNITY 0x004ea860
void FUN_004ea860_shell::BSShaderAccumulator_SetWaterReflection(unsigned char abFlag)
{
    *(unsigned char*)(this + 0x164) = abFlag;
}


// @fnv 0x004ea930
// pdb: BGSPlaceableWater::GetReflectsSky | TESWater.obj | debug, object-file run extension, low
bool BGSPlaceableWater::IsRestricted()
{
    return IsFlagSet(0x40);
}

extern "C" void __cdecl UpdateSpawnedObjectFlags(int, int, int, int, int, int, int);
extern int DAT_011ffa14;

// Subtracts param_1 from DAT_011ffa14, then calls UpdateSpawnedObjectFlags with all-zero arguments.
// @fnv 0x004eb510
// src: COMMUNITY 0x004eb510
// pdb: BSRenderState::RestoreUserClipPlaneEnables | TESWater.obj | debug, upstream name already matches, high
// pdb params: aeLock
void BSRenderState_RestoreUserClipPlaneEnables(int aeLock)
{
    DAT_011ffa14 = DAT_011ffa14 - aeLock;
    UpdateSpawnedObjectFlags(0, 0, 0, 0, 0, 0, 0);
}

extern int g_011ca144;

// @fnv 0x004ec7b0
// src: COMMUNITY 0x004ec7b0
int* TESObjectCELL_GetAutoWaterRefractList()
{
    return &g_011ca144;
}

struct FUN_004ec7c0_shell
{
    void BSShaderAccumulator_SetRenderWaterDepth(bool value);
};

// @fnv 0x004ec7c0
// src: COMMUNITY 0x004ec7c0
void FUN_004ec7c0_shell::BSShaderAccumulator_SetRenderWaterDepth(bool value)
{
    ((char*)this)[0x165] = value;
}


// @fnv 0x004ec7e0
// pdb: BGSPlaceableWater::GetRefractsActors | TESWater.obj | debug, object-file run extension, low
void __fastcall CheckWaterFlag400(BGSPlaceableWater* water)
{
    water->IsFlagSet(0x400);
}

struct FUN_004ecaf0_shell
{
    unsigned int __thiscall GetField8B8();
};

// @fnv 0x004ecaf0
unsigned int __thiscall FUN_004ecaf0_shell::GetField8B8()
{
    return *(unsigned int*)(this + 0x8b8);
}

extern int DAT_011ff9d8[];

// Decrements the counter at DAT_011ff9d8[a] if it is nonzero.
// @fnv 0x004ecb10
// src: COMMUNITY 0x004ecb10
void __cdecl BSRenderState_UnlockRenderState(int aiIndex)
{
    if (DAT_011ff9d8[aiIndex] != 0)
    {
        DAT_011ff9d8[aiIndex]--;
    }
}

extern "C" void __cdecl UpdateRendererStateCount(unsigned int, unsigned int);
extern unsigned int DAT_011ff9fc;

// @fnv 0x004ecb40
// src: COMMUNITY 0x004ecb40
// pdb: BSRenderState::RestoreStencilEnable | TESWater.obj | debug, upstream name already matches, high
// pdb params: aeLock
void __cdecl BSRenderState_RestoreStencilEnable(unsigned int aeLock)
{
    DAT_011ff9fc = DAT_011ff9fc - aeLock;
    UpdateRendererStateCount(0, 0);
}

// BSRenderStateManager_teswater: local type (was include/BSRenderStateManager.h, which had no evidence of one real class); its methods are 0x00b97fa0 BSRenderState::SetAlphaBlendEnable, 0x00b98380 BSRenderState::SetColorWriteEnable
#include "../../include/BSRENDERSTATE_LOCK.h"

class BSRenderStateManager_teswater
{
public:
    static void __cdecl SetDepthBufferEnabled(bool, BSRENDERSTATE_LOCK);
    static void __cdecl SetDepthBufferEnabled(bool, int);
    static void __cdecl SetColorWriteMask(unsigned int, BSRENDERSTATE_LOCK);
    static void __cdecl SetColorWriteMask(unsigned int, unsigned int);
};

extern unsigned int DAT_011ffa18;

// @fnv 0x004eced0
// src: COMMUNITY 0x004eced0
// pdb: BSRenderState::RestoreColorWriteEnable | TESWater.obj | debug, upstream name already matches, high
// pdb params: aeLock
void __cdecl BSRenderState_RestoreColorWriteEnable(unsigned int aeLock)
{
    DAT_011ffa18 -= aeLock;
    BSRenderStateManager_teswater::SetColorWriteMask(7, 0);
}

extern void* __cdecl _memmove(void* dst, const void* src, unsigned int count);

struct FUN_004ed110_shell
{
    void* __thiscall CopyFrom(const void* src);
};

// Copies 0x40 bytes from src into this object and returns this.
// @fnv 0x004ed110
// pdb: D3DXMATRIX::D3DXMATRIX | TESWater.obj | debug, object-file run extension, low
// pdb params: mat
void* FUN_004ed110_shell::CopyFrom(const void* apSource)
{
    _memmove(this, apSource, 0x40);
    return this;
}

extern NiPoint3 DAT_011f474c;

// @fnv 0x004ed180
// src: COMMUNITY 0x004ed180
NiPoint3* BSShader_GetCameraWorldTranslate()
{
    return &DAT_011f474c;
}

struct FUN_004ed1f0_shell
{
    void* GetOffset980();
};

// @fnv 0x004ed1f0
void* FUN_004ed1f0_shell::GetOffset980()
{
    return reinterpret_cast<char*>(this) + 0x980;
}

struct FUN_004ed210_shell
{
    void* GetOffsetPointer();
};

// @fnv 0x004ed210
void* FUN_004ed210_shell::GetOffsetPointer()
{
    return reinterpret_cast<char*>(this) + 0x9C0;
}

extern unsigned char DAT_01189624;

// @fnv 0x005d2a40
// src: XBOX_PDB 0x005d2a40
unsigned char TESWaterSystem_GetWaterEnabled()
{
    return DAT_01189624;
}

void UpdateSoundListItems();

// @fnv 0x006fd1b0
// src: COMMUNITY 0x006fd1b0
// pdb: BGSTerrainManager::ShowNormalDetail | BGSTerrainManager.obj | debug, upstream name already matches, high
void BGSTerrainManager_ShowNormalDetail()
{
    UpdateSoundListItems();
}

extern "C" void __cdecl BSSegmentedTriShape_SetSystemDisabled(int);

// @fnv 0x006fd1c0
// src: COMMUNITY 0x006fd1c0
// pdb: BGSTerrainManager::DisableBlockVisibility | BGSTerrainManager.obj | debug, upstream name already matches, high
void BGSTerrainManager_DisableBlockVisibility()
{
    BSSegmentedTriShape_SetSystemDisabled(1);
}

extern unsigned char DAT_011f5b3c;

// @fnv 0x006fd1d0
// src: COMMUNITY 0x006fd1d0
void BSSegmentedTriShape_SetSystemDisabled(unsigned char value)
{
    DAT_011f5b3c = value;
}

extern "C" void __cdecl BSSegmentedTriShape_SetSystemDisabled(int);

// @fnv 0x006fd1e0
// src: COMMUNITY 0x006fd1e0
// pdb: BGSTerrainManager::EnableBlockVisibility | BGSTerrainManager.obj | debug, upstream name already matches, high
void __cdecl BGSTerrainManager_EnableBlockVisibility()
{
    BSSegmentedTriShape_SetSystemDisabled(0);
}

struct FUN_004e2140_shell
{
    void SetValue(int value);
};

// @fnv 0x004e2140
void FUN_004e2140_shell::SetValue(int value)
{
    *(int*)((char*)this + 0x168) = value;
}


// @fnv 0x004e32a0
// pdb: BGSPlaceableWater::GetRefractsLand | TESWater.obj | debug, object-file gap fill, medium
void __fastcall SetWaterFlag800(BGSPlaceableWater* water)
{
    water->IsFlagSet(0x800);
}

struct FUN_004e45c0_shell
{
    float __thiscall GetField130();
};

// @fnv 0x004e45c0
float __thiscall FUN_004e45c0_shell::GetField130()
{
    return *(float*)((char*)this + 0x130);
}


extern Setting g_011c7bb0;

struct FUN_004e7620_shell
{
    int __thiscall GetGameSettingInt();
};

// @fnv 0x004e7620
int __thiscall FUN_004e7620_shell::GetGameSettingInt()
{
    return *g_011c7bb0.Int();
}



extern Setting g_011c7bd8;

struct FUN_004e7640_shell
{
    float Water_fNearWaterIndoorTolerance_Get();
};

// @fnv 0x004e7640
// src: COMMUNITY 0x004e7640
float __thiscall FUN_004e7640_shell::Water_fNearWaterIndoorTolerance_Get()
{
    return *g_011c7bd8.Float();
}


// @fnv 0x004ea8b0
// src: COMMUNITY 0x004ea8b0
// pdb: BGSPlaceableWater::GetReflectsLand | TESWater.obj | debug, upstream name already matches, high
bool BGSPlaceableWater::GetReflectsLand()
{
    return BGSPlaceableWater::IsFlagSet(4);
}


// @fnv 0x004ea8d0
// src: COMMUNITY 0x004ea8d0
// pdb: BGSPlaceableWater::GetReflectsLODLand | TESWater.obj | debug, upstream name already matches, high
bool BGSPlaceableWater::GetReflectsLODLand()
{
    return IsFlagSet(8);
}


// @fnv 0x004ea8f0
// src: COMMUNITY 0x004ea8f0
// pdb: BGSPlaceableWater::GetReflectsLODBuildings | TESWater.obj | debug, upstream name already matches, high
bool BGSPlaceableWater::GetReflectsLODBuildings()
{
    return IsFlagSet(0x10);
}


// @fnv 0x004ea910
// src: COMMUNITY 0x004ea910
// pdb: BGSPlaceableWater::GetReflectsLODTrees | TESWater.obj | debug, upstream name already matches, high
bool BGSPlaceableWater::GetReflectsLODTrees()
{
    return IsFlagSet(0x20);
}


namespace std {
float abs(float);
}
// Returns whether the absolute difference between afA and afB is less than or equal to afEpsilon.
// @fnv 0x0049e390
// pdb: CloseTo | BGSAutoWater.obj | debug, call graph, medium
// pdb params: afA, afB, afEpsilon
bool IsApproximatelyEqual(float afA, float afB, float afEpsilon)
{
    return std::abs(afA - afB) <= afEpsilon;
}

namespace fnv_004e32e0 {


// @fnv 0x004e32e0
// pdb: BGSPlaceableWater::IsDepthEnabled | TESWater.obj | debug, object-file gap fill, medium
void __fastcall SetWaterFlag10000000(BGSPlaceableWater* water)
{
    water->IsFlagSet(0x10000000);
}
}  // namespace fnv_004e32e0

struct Fake52
{
    void FUN_004ed3e0();
    void* FUN_004e52c0(unsigned int);
};
void __cdecl _Deallocate(void*);
// Calls FUN_004ed3e0, then if flags has bit 1 set deallocates this and returns this.
// @fnv 0x004e52c0
// pdb: PlaceableWaterGroup::`scalar deleting destructor' | TESWater.obj | debug, object-file gap fill, medium
void* Fake52::FUN_004e52c0(unsigned int flags)
{
    this->FUN_004ed3e0();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

namespace fnv_004e65d0 {
extern unsigned char DAT_01189624;
extern unsigned char DAT_011ad86e;

extern Setting g_011c7adc;
struct S_004e65d0
{
    void TESWaterSystem_DisplayWater(int, int, int);
    bool TESWaterSystem_EnableWaterSystem();
};
// @fnv 0x004e65d0
// src: XBOX_PDB 0x004e65d0
// pdb: TESWaterSystem::EnableWaterSystem | TESWater.obj | retail, upstream name already matches, high
bool S_004e65d0::TESWaterSystem_EnableWaterSystem()
{
    DAT_011ad86e = 1;
    if (!DAT_01189624)
    {
        if (*g_011c7adc.Bool())
        {
            DAT_01189624 = 1;
            TESWaterSystem_DisplayWater(1, 0, 0);
            return true;
        }
    }
    return false;
}
}  // namespace fnv_004e65d0

// Eight-byte NiPoint2 sound-centroid view: 0x004e7530 divides XY; the shared header lacks operator/= (or DivideBy).
struct WaterSoundVector2
{
    float x;
    float y;
    WaterSoundVector2& DivideBy(float);
    float NormalizeXY();
    WaterSoundVector2 operator*(float) const;
};
// Divides x and y by f and returns a reference to this object.
// @fnv 0x004e7530
WaterSoundVector2& WaterSoundVector2::DivideBy(float afDivisor)
{
    x /= afDivisor;
    y /= afDivisor;
    return *this;
}

namespace fnv_004e7660 {

extern Setting g_011c7ba4;

struct FUN_004e7660_shell
{
    float Water_fNearWaterOutdoorTolerance_Get();
};

// @fnv 0x004e7660
// src: COMMUNITY 0x004e7660
float FUN_004e7660_shell::Water_fNearWaterOutdoorTolerance_Get()
{
    return *g_011c7ba4.Float();
}
}  // namespace fnv_004e7660

struct Unk7730
{
    void TESWaterSystem_CreateQuadData(float, int, int, unsigned char, unsigned char);
    void TESWaterSystem_CreateQuadData_0(float, float, int, int, unsigned char, unsigned char);
};
// Forwards the arguments to FUN_004e7770, passing the same float value for both float parameters.
// @fnv 0x004e7730
// src: COMMUNITY 0x004e7730
// pdb: TESWaterSystem::CreateQuadData | TESWater.obj | retail, upstream name already matches, high
// pdb params: meshSize, textureSize, tile, bNormals, bColors
void Unk7730::TESWaterSystem_CreateQuadData(float meshSize, int textureSize, int tile, unsigned char bNormals, unsigned char bColors)
{
    TESWaterSystem_CreateQuadData_0(meshSize, meshSize, textureSize, tile, bNormals, bColors);
}

struct S148c0
{
    bool NiRenderer_Check_RenderTargetGroupActive(char const*, int);
    virtual void F0() = 0;
    virtual void F1() = 0;
    virtual void F2() = 0;
    virtual void F3() = 0;
    virtual void F4() = 0;
    virtual void F5() = 0;
    virtual void F6() = 0;
    virtual void F7() = 0;
    virtual void F8() = 0;
    virtual void F9() = 0;
    virtual void F10() = 0;
    virtual void F11() = 0;
    virtual void F12() = 0;
    virtual void F13() = 0;
    virtual void F14() = 0;
    virtual void F15() = 0;
    virtual void F16() = 0;
    virtual void F17() = 0;
    virtual void F18() = 0;
    virtual void F19() = 0;
    virtual void F20() = 0;
    virtual void F21() = 0;
    virtual void F22() = 0;
    virtual void F23() = 0;
    virtual void F24() = 0;
    virtual void F25() = 0;
    virtual void F26() = 0;
    virtual void F27() = 0;
    virtual void F28() = 0;
    virtual void F29() = 0;
    virtual void F30() = 0;
    virtual void F31() = 0;
    virtual void F32() = 0;
    virtual void F33() = 0;
    virtual void F34() = 0;
    virtual void F35() = 0;
    virtual void F36() = 0;
    virtual void F37() = 0;
    virtual void F38() = 0;
    virtual void F39() = 0;
    virtual void F40() = 0;
    virtual void F41() = 0;
    virtual void F42() = 0;
    virtual void F43() = 0;
    virtual void F44() = 0;
    virtual void F45() = 0;
    virtual void F46() = 0;
    virtual void F47() = 0;
    virtual void F48() = 0;
    virtual void F49() = 0;
    virtual void F50() = 0;
    virtual void F51() = 0;
    virtual void F52() = 0;
    virtual void F53() = 0;
    virtual void F54() = 0;
    virtual void F55() = 0;
    virtual void F56() = 0;
    virtual void F57() = 0;
    virtual void F58() = 0;
    virtual void F59() = 0;
    virtual void F60() = 0;
    virtual void F61() = 0;
    virtual void F62() = 0;
    virtual void F63() = 0;
    virtual void F64() = 0;
    virtual void F65() = 0;
    virtual void F66() = 0;
    virtual void F67() = 0;
    virtual void F68() = 0;
    virtual void F69() = 0;
    virtual void F70() = 0;
    virtual void F71() = 0;
    virtual void F72() = 0;
    virtual void F73() = 0;
    virtual void F74() = 0;
    virtual void F75() = 0;
    virtual void F76() = 0;
    virtual void F77() = 0;
    virtual void F78() = 0;
    virtual void F79() = 0;
    virtual void F80() = 0;
    virtual void F81() = 0;
    virtual void F82() = 0;
    virtual void F83() = 0;
    virtual void F84() = 0;
    virtual void F85() = 0;
    virtual void F86() = 0;
    virtual void F87() = 0;
    virtual void F88() = 0;
    virtual void F89() = 0;
    virtual void F90() = 0;
    virtual void F91() = 0;
    virtual void F92() = 0;
    virtual void F93() = 0;
    virtual void F94() = 0;
    virtual void F95() = 0;
    virtual void F96() = 0;
    virtual void F97() = 0;
    virtual void F98() = 0;
    virtual void F99(int, int, int, int, int, int) = 0;
    void NiRenderer_SetCameraData(int, int, int, int, int, int);
};
// @fnv 0x004e9c90
// src: COMMUNITY 0x004e9c90
// pdb: NiXenonRenderer::SetCameraData | TESWater.obj | debug, unique string literal, high
// pdb params: kWorldLoc, kWorldDir, kWorldUp, kWorldRight, kFrustum, kPort
void S148c0::NiRenderer_SetCameraData(int kWorldLoc, int kWorldDir, int kWorldUp, int kWorldRight, int kFrustum, int kPort)
{
    if (!NiRenderer_Check_RenderTargetGroupActive("SetCameraData", 1))
        return;
    F99(kWorldLoc, kWorldDir, kWorldUp, kWorldRight, kFrustum, kPort);
}

struct Flt
{
    operator unsigned int(void);
};
struct FUN_004ea980_shell
{
    unsigned int GetFloatAsUInt();
};
// @fnv 0x004ea980
// pdb: ShadowSceneNode::GetFogProperty | TESWater.obj | debug, object-file run extension, low
unsigned int FUN_004ea980_shell::GetFloatAsUInt()
{
    return ((Flt*)((char*)this + 0x134))->operator unsigned int();
}

void _Deallocate(void*);
// Calls FUN_004eba90, then deallocates this when flags has bit 0 set, and returns this.
// @fnv 0x004ebb00
// pdb: ImageSpaceEffectParam::`scalar deleting destructor' | TESWater.obj | retail, vtable slot, high
void* ImageSpaceEffectParam::DestroyIfFlagged(unsigned int flags)
{
    FUN_004eba90();
    if (flags & 1)
        _Deallocate(this);
    return this;
}

struct FUN_004ebb30_shell
{
    void ReleaseStorage_004edc60();
    void ForwardCall_004ebb30();
};

// @fnv 0x004ebb30
// src: GUESS 0x004ebb30 (confidence: low)
// pdb: NiTPrimitiveArray<enum BSTextureManager::eTextureType>::~NiTPrimitiveArray<enum BSTextureManager::eTextureType> | TESWater.obj | debug, call graph (shared callers), high
void FUN_004ebb30_shell::ForwardCall_004ebb30()
{
    ReleaseStorage_004edc60();
}

struct FUN_004ebb50_shell
{
    void InitAndDeallocate();
    void InitAndDeallocate_Thunk();
};

// @fnv 0x004ebb50
// src: GUESS 0x004ebb50 (confidence: medium)
// pdb: NiTPrimitiveArray<enum NiTexturingProperty::FilterMode>::~NiTPrimitiveArray<enum NiTexturingProperty::FilterMode> | TESWater.obj | debug, call graph (shared callers), high
void FUN_004ebb50_shell::InitAndDeallocate_Thunk()
{
    InitAndDeallocate();
}


struct FUN_004ebb70
{
    unsigned char a;
    unsigned char b;
    unsigned char c;
    GO g;
    int d;
    int e;
    FUN_004ebb70();
};
// Initializes all members of the object to zero.
// @fnv 0x004ebb70
// pdb: ImageSpaceTexture::ImageSpaceTexture | TESWater.obj | debug, object-file gap fill, medium
FUN_004ebb70::FUN_004ebb70() : a(0), b(0), c(0), g(0), d(0), e(0)
{}

struct R
{
    int a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16;
};
struct S
{
    R ProcessAndReturnValue_004ed140(int);
};
void __stdcall D3DXMatrixMultiply_00ee6de0(R*, S*, int);
// @fnv 0x004ed140
// src: GUESS 0x004ed140 (confidence: low)
// pdb: D3DXMATRIX::operator* | TESWater.obj | debug, object-file run extension, low
// pdb params: mat
// pdb locals: matT
R S::ProcessAndReturnValue_004ed140(int a)
{
    R tmp;
    ((NiPlane*)&tmp)->GetPlaneNormal();
    D3DXMatrixMultiply_00ee6de0(&tmp, this, a);
    return tmp;
}

// @fnv 0x006db840
template <>
unsigned int BSSimpleArray<NiPoint2, 1024>::Add(const NiPoint2& value)
{
    unsigned int index = ReserveIndex();
    InitializeItems(reinterpret_cast<NiPoint2*>(pBuffer) + index, 1);
    reinterpret_cast<NiPoint2*>(pBuffer)[index] = value;
    return index;
}


extern int g_TES;

struct FUN_00759d80_shell
{
    bool AnimatingText_IsDisplayFinished();
};

// @fnv 0x006fd150
// src: COMMUNITY 0x006fd150
// pdb: BGSTerrainManager::GetCurrentWorldHasLOD | BGSTerrainManager.obj | retail, upstream name already matches, high
// pdb locals: pworld
char BGSTerrainManager_GetCurrentWorldHasLOD()
{
    TESWorldSpace* ws = ((TES*)g_TES)->GetParentWorldSpace();
    if (ws && ws->GetWorldTerrainManager() && ((FUN_00759d80_shell*)ws->GetWorldTerrainManager())->AnimatingText_IsDisplayFinished())
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

extern float DAT_011ad834;
struct FUN_004e6580_shell
{
    char _pad[0xD8];
    float fD8;
    float fDC;
    bool ShadowSceneLight_IsFadedOut();
};
// Returns true when fDC is at least DAT_011ad834 and fD8 is at most 0.1.
// @fnv 0x004e6580
// src: COMMUNITY 0x004e6580
// pdb: ShadowSceneNode::GetLightCount | TESWater.obj | debug, object-file run extension, low
bool FUN_004e6580_shell::ShadowSceneLight_IsFadedOut()
{
    return fDC >= DAT_011ad834 && fD8 <= (double)0.1f;
}

struct FUN_004ea880_Data
{
    int a, b, c, d;
};

struct FUN_004ea880_shell
{
    char pad[0x154];
    FUN_004ea880_Data m_154;
    void BSShaderAccumulator_SetSilhouetteColor(const FUN_004ea880_Data* src);
};

// Copies the four-int data block pointed to by src into the m_154 member.
// @fnv 0x004ea880
// src: COMMUNITY 0x004ea880
void FUN_004ea880_shell::BSShaderAccumulator_SetSilhouetteColor(const FUN_004ea880_Data* apData)
{
    m_154 = *apData;
}

struct Vin_4ed190
{
    virtual void p00() = 0;
    virtual void p01() = 0;
    virtual void p02() = 0;
    virtual void p03() = 0;
    virtual void p04() = 0;
    virtual void p05() = 0;
    virtual void p06() = 0;
    virtual void p07() = 0;
    virtual void p08() = 0;
    virtual void p09() = 0;
    virtual void p10() = 0;
    virtual void p11() = 0;
    virtual void p12() = 0;
    virtual void p13() = 0;
    virtual void p14() = 0;
    virtual void p15() = 0;
    virtual void p16() = 0;
    virtual void p17() = 0;
    virtual void p18() = 0;
    virtual void p19() = 0;
    virtual void p20() = 0;
    virtual void p21() = 0;
    virtual void p22() = 0;
    virtual void p23() = 0;
    virtual void p24() = 0;
    virtual void p25() = 0;
    virtual void p26() = 0;
    virtual void p27() = 0;
    virtual void p28() = 0;
    virtual void p29() = 0;
    virtual void p30() = 0;
    virtual void p31() = 0;
    virtual void p32() = 0;
    virtual void p33() = 0;
    virtual void p34() = 0;
    virtual void p35() = 0;
    virtual void p36() = 0;
    virtual void p37() = 0;
    virtual void p38() = 0;
    virtual void p39() = 0;
    virtual void p40() = 0;
    virtual void p41() = 0;
    virtual void p42() = 0;
    virtual void p43() = 0;
    virtual void p44() = 0;
    virtual void p45() = 0;
    virtual void p46() = 0;
    virtual void p47() = 0;
    virtual void p48() = 0;
    virtual void p49() = 0;
    virtual void p50() = 0;
    virtual void p51() = 0;
    virtual void p52() = 0;
    virtual void p53() = 0;
    virtual void p54() = 0;
    virtual void __stdcall Foo(char*, int*) = 0;
};
struct Host_4ed190
{
    char _pad[0x288];
    Vin_4ed190* pm;
    void CallFooForEachElement(char*, int, int*);
};
// Calls pm->Foo on each of a2 elements, passing &a1[i] and &a3[i*4].
// @fnv 0x004ed190
void Host_4ed190::CallFooForEachElement(char* pcData, int iCount, int* a3)
{
    for (int i = 0; i < iCount; ++i)
        pm->Foo(&pcData[i], &a3[i * 4]);
}

namespace fnv_004e3520 {
struct Flt
{
    operator unsigned int();
};
struct FUN_006317a0_struct
{
    int AddEight(int);
};
struct FUN_004e3590_shell
{
    void TESWaterSystem_UpdateShader(void*, void*);
    void TESWaterSystem_UpdateWaterShaderProperties(void* apList);
};
// @fnv 0x004e3520
// src: COMMUNITY 0x004e3520
// pdb: TESWaterSystem::UpdateWaterShaderProperties | TESWater.obj | retail, call graph, medium
// pdb params: apWaterGroup
// pdb locals: next, iter, pref
void FUN_004e3590_shell::TESWaterSystem_UpdateWaterShaderProperties(void* apList)
{
    unsigned int uiCount2 = ((Flt*)((char*)apList + 0x24))->operator unsigned int();
    void* pvItem2 = 0;
    while (uiCount2)
    {
        pvItem2 = ((NiTPointerList<WaterSurface>*)((char*)apList + 0x24))->GetNextPos((void*)uiCount2);
        if (uiCount2)
        {
            void* pvNext = *(void**)((FUN_006317a0_struct*)((char*)apList + 0x24))->AddEight(uiCount2);
            TESWaterSystem_UpdateShader(apList, pvNext);
        }
        uiCount2 = (unsigned int)pvItem2;
    }
}
}  // namespace fnv_004e3520


extern double DAT_01017cf8;


// Computes the vector length; if it exceeds DAT_01017cf8, scales x and y by its inverse, otherwise zeroes x and y and returns 0.
// @fnv 0x004e7560
// pdb: NiPoint2::Unitize | TESWater.obj | debug, call graph (shared callers), medium
// pdb locals: fLength, fRecip
float __fastcall NormalizeWaterXY(LocalPoint3Ext* point)
{
    float len = point->Length();
    if (len > DAT_01017cf8)
    {
        float fInvLength = 1.0f / len;
        point->x *= fInvLength;
        point->y *= fInvLength;
    }
    else
    {
        point->x = 0.0f;
        point->y = 0.0f;
        len = 0.0f;
    }
    return len;
}

struct Helper62d0
{
    void* operator=(void const*);
};

struct FUN_004e45a0_shell
{
    char pad[0x1c];
    Helper62d0 member;

    void AssignMemberToSource(Helper62d0* source);
};

// @fnv 0x004e45a0
// pdb: TESWaterSystem::GetWaterNoiseTexture | TESWater.obj | debug, object-file run extension, low
// pdb params: aspTexture
void FUN_004e45a0_shell::AssignMemberToSource(Helper62d0* source)
{
    source->operator=(&member);
}

namespace fnv_004e5640 {
struct FUN_006317a0_struct : public NiTPointerList<WaterSurface*>
{
    int AddEight(int);
};


struct FUN_004e5640_shell
{
    char padding[0x3c];
    GO go;

    void TESWaterSystem_ResetStencilBitRefs();
};

// Iterates the go list, setting bit (1 << count) at offset 0xac of each item's object, incrementing count per item.
// @fnv 0x004e5640
// src: XBOX_DEBUG_PDB 0x004e5640
// pdb: TESWaterSystem::ResetStencilBitRefs | TESWater.obj | debug, call graph, high
// pdb locals: next, bitshift, iter, pgroup
void FUN_004e5640_shell::TESWaterSystem_ResetStencilBitRefs()
{
    void* current;
    unsigned int count;
    void* next;
    void* object;

    count = 1;
    current = reinterpret_cast<void*>(go.operator unsigned int());
    next = 0;

    while (current)
    {
        next = reinterpret_cast<NiTPointerList<WaterSurface*>*>(&go)->GetNextPos(current);

        if (current)
        {
            object = *reinterpret_cast<void**>(reinterpret_cast<void*>(reinterpret_cast<FUN_006317a0_struct*>(&go)->AddEight(reinterpret_cast<int>(current))));

            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(object) + 0xac) = 1 << count;

            ++count;
        }

        current = next;
    }
}
}  // namespace fnv_004e5640

namespace fnv_004e7680 {
struct A51BF0Base
{
    static void* operator new(unsigned int size);
    static void operator delete(void*, unsigned int);
};

struct FUN_00a74480 : A51BF0Base
{
    unsigned char padding[0xc4];

    FUN_00a74480(unsigned int value);
};

typedef FUN_00a74480 BSRenderedTexture;


extern const char str_0102301c[];

struct TESWaterSystem_shell
{
    BSRenderedTexture* CreateRenderedTexture(unsigned int value);
};

// @fnv 0x004e7680
// pdb: TESWaterSystem::RemovePlaceableWater | TESWater.obj | retail, object-file run extension, low
// pdb note: debug build links it to TESWaterSystem::CreateQuadShape
// pdb params: apWaterRef
// pdb locals: pos, rot
BSRenderedTexture* TESWaterSystem_shell::CreateRenderedTexture(unsigned int value)
{
    AutoMemHelper tempMemContext(0x1d, true, str_0102301c, 0xb91);
    return new BSRenderedTexture(value);
}
}  // namespace fnv_004e7680

struct S_004e46b0_Obj
{
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void vfn_c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual void vfn_180();
    virtual void vfn_184();
    virtual void vfn_188();
    virtual void vfn_18c();
    virtual void vfn_190();
    virtual void vfn_194();
    virtual void vfn_198();
    virtual void vfn_19c();
    virtual void vfn_1a0();
    virtual void vfn_1a4();
    virtual void vfn_1a8();
    virtual void vfn_1ac();
    virtual void vfn_1b0();
    virtual void vfn_1b4();
    virtual void vfn_1b8();
    virtual void vfn_1bc();
    virtual void vfn_1c0();
    virtual void vfn_1c4();
    virtual void vfn_1c8();
    virtual void vfn_1cc();
    virtual NiNode* vfn_1d0();
};
struct S_004e46b0_Cls
{
    void TESWaterSystem_AddPlaceableWater_004e4730(S_004e46b0_Obj*, const NiPoint3*, const NiMatrix3*);
    void TESWaterSystem_AddPlaceableWater(S_004e46b0_Obj* a);
};
// @fnv 0x004e46b0
// src: COMMUNITY 0x004e46b0
// pdb: TESWaterSystem::AddPlaceableWater | TESWater.obj | debug, object-file run extension, low
// pdb params: apWaterRef
// pdb locals: pos, rot
void S_004e46b0_Cls::TESWaterSystem_AddPlaceableWater(S_004e46b0_Obj* pObj)
{
    NiPoint3 pos = pObj->vfn_1d0()->NiAVObject_GetWorldTranslate();
    NiMatrix3 rot;
    rot = pObj->vfn_1d0()->NiAVObject_GetWorldRotate().m_Rotate;
    TESWaterSystem_AddPlaceableWater_004e4730(pObj, &pos, &rot);
}

struct Ref5140;

struct List5140
{
    void* GetHeadPos() const;
    void* GetNextPos(void* iterPos) const;
    Ref5140*& GetAt(void* iterPos) const;
    Ref5140* RemovePos(void*& iterPos);
    int IsEmpty();
};

struct Owner5140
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
    List5140 kList;
    void* FUN_004e52c0(unsigned int flags);
};

struct Ref5140
{
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void r15();
    virtual void r16();
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void r20();
    virtual void r21();
    virtual void r22();
    virtual void r23();
    virtual void r24();
    virtual void r25();
    virtual void r26();
    virtual void r27();
    virtual void r28();
    virtual void r29();
    virtual void r30();
    virtual void r31();
    virtual void r32();
    virtual void r33();
    virtual void r34();
    virtual void r35();
    virtual void r36();
    virtual void r37();
    virtual void r38();
    virtual void r39();
    virtual void r40();
    virtual void r41();
    virtual void r42();
    virtual void r43();
    virtual void r44();
    virtual void r45();
    virtual void r46();
    virtual void r47();
    virtual void r48();
    virtual void r49();
    virtual void r50();
    virtual void r51();
    virtual void r52();
    virtual void r53();
    virtual void r54();
    virtual void r55();
    virtual void r56();
    virtual void r57();
    virtual void r58();
    virtual void r59();
    virtual void r60();
    virtual void r61();
    virtual void r62();
    virtual void r63();
    virtual void r64();
    virtual void r65();
    virtual void r66();
    virtual void r67();
    virtual void r68();
    virtual void r69();
    virtual void r70();
    virtual void r71();
    virtual void r72();
    virtual void r73();
    virtual void r74();
    virtual void r75();
    virtual void r76();
    virtual void r77();
    virtual void r78();
    virtual void r79();
    virtual void r80();
    virtual void r81();
    virtual void r82();
    virtual void r83();
    virtual void r84();
    virtual void r85();
    virtual void r86();
    virtual void r87();
    virtual void r88();
    virtual void r89();
    virtual void r90();
    virtual void r91();
    virtual void r92();
    virtual void r93();
    virtual void r94();
    virtual void r95();
    virtual void r96();
    virtual void r97();
    virtual void r98();
    virtual void r99();
    virtual void r100();
    virtual void r101();
    virtual void r102();
    virtual void r103();
    virtual void r104();
    virtual void r105();
    virtual void r106();
    virtual void r107();
    virtual void r108();
    virtual void r109();
    virtual void r110();
    virtual void r111();
    virtual void r112();
    virtual void r113();
    virtual void r114();
    virtual void r115();
    virtual void* GetBase();
};

struct Target5140
{
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    virtual void t15();
    virtual void t16();
    virtual void t17();
    virtual void t18();
    virtual void t19();
    virtual void t20();
    virtual void t21();
    virtual void t22();
    virtual void t23();
    virtual void t24();
    virtual void t25();
    virtual void t26();
    virtual void t27();
    virtual void t28();
    virtual void t29();
    virtual void t30();
    virtual void t31();
    virtual void t32();
    virtual void t33();
    virtual void t34();
    virtual void t35();
    virtual void t36();
    virtual void t37();
    virtual void t38();
    virtual void t39();
    virtual void t40();
    virtual void t41();
    virtual void t42();
    virtual void t43();
    virtual void t44();
    virtual void t45();
    virtual void t46();
    virtual void t47();
    virtual void t48();
    virtual void t49();
    virtual void t50();
    virtual void t51();
    virtual void t52();
    virtual void t53();
    virtual void t54();
    virtual void t55();
    virtual void t56();
    virtual void t57();
    virtual void SetBase(void* base);
};

struct NP5140
{
    NP5140& operator=(void* p);
};

struct Prop5140
{
    char unk00[0x13c];
    NP5140 spTex;
};

struct NiAV5140
{
    Prop5140* GetProperty(unsigned int idx);
};

struct Arr5140
{
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() const;
};

extern int DAT_011c7a4c;

struct Cls5140
{
    int unk00[15];
    Arr5140 kArr;
    int unk40;
    int unk44;
    Owner5140* pOwner;
    NiAV5140* TESWaterSystem_GetWaterGeometry(Ref5140* apWaterRef);
    void TESWaterSystem_DisableWaterSystem(int a, int b);
    void DetachRef(Ref5140* apRef, int aiUnused, Target5140* apTarget);
};

// @fnv 0x004e5140
// pdb: TESWaterSystem::RemoveLODWater | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apLODWaterRef, apWorldSpace, apWaterLODRoot
// pdb locals: nextWater, iterWater, pwaterRef, pobj, pprop, pkWaterProp
void Cls5140::DetachRef(Ref5140* apRef, int aiUnused, Target5140* apTarget)
{
    apTarget->SetBase(apRef->GetBase());
    if (pOwner)
    {
        void* iterPos = pOwner->kList.GetHeadPos();
        void* next = 0;
        while (iterPos)
        {
            next = pOwner->kList.GetNextPos(iterPos);
            if (iterPos)
            {
                Ref5140* item = pOwner->kList.GetAt(iterPos);
                if (item == apRef)
                {
                    pOwner->kList.RemovePos(iterPos);
                    DAT_011c7a4c--;
                    NiAV5140* node = TESWaterSystem_GetWaterGeometry(item);
                    if (node)
                    {
                        Prop5140* prop = node->GetProperty(3);
                        Prop5140* tex = prop;
                        tex->spTex = 0;
                    }
                    if (!pOwner->kList.IsEmpty())
                    {
                        Owner5140* pDel = pOwner;
                        Owner5140* pDel2 = pDel;
                        pDel2 ? pDel2->FUN_004e52c0(1) : 0;
                        pOwner = 0;
                    }
                    if (kArr.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() && !pOwner)
                    {
                        TESWaterSystem_DisableWaterSystem(1, 0);
                    }
                }
                iterPos = next;
            }
        }
    }
}

class FUN_004e52f0_arg
{
  public:
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void vfn_c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void vfn_c4();
    virtual void vfn_c8();
    virtual void vfn_cc();
    virtual void vfn_d0();
    virtual void vfn_d4();
    virtual void vfn_d8();
    virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void vfn_e4();
    virtual void vfn_e8();
    virtual void vfn_ec();
    virtual void vfn_f0();
    virtual void vfn_f4();
    virtual void vfn_f8();
    virtual void vfn_fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual void vfn_180();
    virtual void vfn_184();
    virtual void vfn_188();
    virtual void vfn_18c();
    virtual void vfn_190();
    virtual void vfn_194();
    virtual void vfn_198();
    virtual void vfn_19c();
    virtual void vfn_1a0();
    virtual void vfn_1a4();
    virtual void vfn_1a8();
    virtual void vfn_1ac();
    virtual void vfn_1b0();
    virtual void vfn_1b4();
    virtual void vfn_1b8();
    virtual void vfn_1bc();
    virtual void vfn_1c0();
    virtual void vfn_1c4();
    virtual void vfn_1c8();
    virtual void vfn_1cc();
    virtual NiNode* vfn_1d0();
};

class FUN_004e52f0_cls
{
  public:
    void RemoveWaterRef(FUN_004e52f0_arg* a, const NiPoint3* pos, const NiMatrix3* mat);
    void TESWaterSystem_RemoveWaterRefFromWaterSystem(FUN_004e52f0_arg* arg);
};

// @fnv 0x004e52f0
// src: COMMUNITY 0x004e52f0
// pdb: TESWaterSystem::RemovePlaceableWater | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apWaterRef
// pdb locals: pos, rot
void FUN_004e52f0_cls::TESWaterSystem_RemoveWaterRefFromWaterSystem(FUN_004e52f0_arg* arg)
{
    NiPoint3 pos = arg->vfn_1d0()->NiAVObject_GetWorldTranslate();
    NiMatrix3 mat;
    mat = arg->vfn_1d0()->NiAVObject_GetWorldRotate().m_Rotate;
    RemoveWaterRef(arg, &pos, &mat);
}

struct Settings
{
    void FUN_006e5cc0(const Settings*);
};
struct Property
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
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
    Settings settings;
};
struct SceneObject
{
    Property* FUN_00a59d30(int);
};
struct Water
{
    bool FUN_004e32c0();
};
struct Form
{
    bool TESObjectCELL_GetAttached();
};
struct Reference
{
    Water* BGSSaveFormBuffer_GetForm();
    Form* FUN_008d6f30();
};
struct Handle
{
    void* value;
    void* Modelloader_GetReferencedThis();
    Reference** NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(void**);
};
struct Context
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    Handle list;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    Settings settings;
    Handle object;
    bool enabled;
};
struct Player
{
    int FUN_005f36f0();
};
extern Player* DAT_011dea10;
extern int DAT_011fa018;
extern Settings DAT_011c7ad4;
extern Settings DAT_011c7c2c;
bool __cdecl NiObject_IsExactKindOf(int*, Property*);
struct Worker
{
    SceneObject* TESWaterSystem_GetWaterGeometry(Reference*);
    void UpdateWaterSettings(Context*);
};
// Iterates the context's reference list and applies water settings to matching properties, then applies settings to the context's own object.
// @fnv 0x004e56c0
// pdb: TESWaterSystem::UpdateReflectionTexturePointers | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apGroup
// pdb locals: iter, pwater, pref, pobj, pprop, pkWaterProp, pkWadingWaterProp
void Worker::UpdateWaterSettings(Context* context)
{
    void* position = context->list.Modelloader_GetReferencedThis();
    while (position)
    {
        Reference* reference = *context->list.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(&position);
        Water* water = reference->BGSSaveFormBuffer_GetForm();
        if (reference && ((reference->FUN_008d6f30() && reference->FUN_008d6f30()->TESObjectCELL_GetAttached()) ||
                          (water && water->FUN_004e32c0() && !DAT_011dea10->FUN_005f36f0())))
        {
            SceneObject* object = TESWaterSystem_GetWaterGeometry(reference);
            if (object)
            {
                Property* property = object->FUN_00a59d30(3);
                Property* base = 0;
                if (NiObject_IsExactKindOf(&DAT_011fa018, property))
                    base = property;
                if (base)
                {
                    if (DAT_011dea10->FUN_005f36f0())
                        base->settings.FUN_006e5cc0(&context->settings);
                    else if (context->enabled)
                        base->settings.FUN_006e5cc0(&DAT_011c7ad4);
                    else
                        base->settings.FUN_006e5cc0(&DAT_011c7c2c);
                }
            }
        }
    }
    if (context->object.Modelloader_GetReferencedThis())
    {
        Property* pObjectProperty = static_cast<SceneObject*>(context->object.Modelloader_GetReferencedThis())->FUN_00a59d30(3);
        Property* base2 = pObjectProperty;
        if (DAT_011dea10->FUN_005f36f0())
            base2->settings.FUN_006e5cc0(&context->settings);
        else if (context->enabled)
            base2->settings.FUN_006e5cc0(&DAT_011c7ad4);
        else
            base2->settings.FUN_006e5cc0(&DAT_011c7c2c);
    }
}

struct FUN_004e62e0_cls
{
    bool TESWaterSystem_IsWaterNodeVisible(TESObjectREFR* apWaterRef, void* apCamera);
};

struct SceneNodeOps
{
    void* GetChild(int i);
};

struct SceneValue
{
    void* Resolve();
};

struct SceneValue2
{
    void* Resolve();
};

struct SceneValue3
{
    int Count();
};

extern char DAT_01202e74;
bool __cdecl CheckFlagPair(void* aFlags, void* aValue);
bool __cdecl ProcessNode(void* aNode, void* aParam);

// Gets the reference's NiNode; if its first child matches DAT_01202e74, returns whether the resolved value's count is 1, otherwise calls ProcessNode.
// @fnv 0x004e62e0
// src: COMMUNITY 0x004e62e0
// pdb: TESWaterSystem::IsWaterNodeVisible | TESWater.obj | retail, upstream name already matches, high
// pdb params: apWaterRef, apCamera
// pdb locals: pnode, pmbnode
bool FUN_004e62e0_cls::TESWaterSystem_IsWaterNodeVisible(TESObjectREFR* apWaterRef, void* apCamera)
{
    NiNode* node = apWaterRef->GetNiNode();
    if (node != 0)
    {
        if (CheckFlagPair(&DAT_01202e74, reinterpret_cast<SceneNodeOps*>(node)->GetChild(0)))
        {
            void* w = reinterpret_cast<SceneNodeOps*>(node)->GetChild(0);
            return reinterpret_cast<SceneValue3*>(
                       reinterpret_cast<SceneValue2*>(reinterpret_cast<SceneValue*>(w)->Resolve())->Resolve())
                       ->Count() == 1;
        }
        else
        {
            return ProcessNode(node, apCamera);
        }
    }
    return false;
}

struct WaterAVObject : NiNode
{
    bool GetAppCulled();
    void SetAppCulled(bool abCulled);
};

struct PlaceableWaterBase
{
    bool IsEnabled();
};

struct WaterRefr : TESObjectREFR
{
    PlaceableWaterBase* GetPlaceableWaterBase();
};

struct WaterSystem6370 : TESWaterSystem
{
    void TESWaterSystem_DisplayWater(bool abVisible, bool abLOD, bool abInverseCull);
};

// Iterates water groups and their refs, toggling or setting each water node's app-culled flag based on abShow, abToggle and abCheckBase.
// @fnv 0x004e6370
// src: XBOX_PDB 0x004e6370
// pdb: TESWaterSystem::DisplayWater | TESWater.obj | retail, upstream name already matches, high
// pdb params: abVisible, abLOD, abInverseCull
// pdb locals: next, iter, pgroup, waternext, wateriter, pref, pwat
void WaterSystem6370::TESWaterSystem_DisplayWater(bool abVisible, bool abLOD, bool abInverseCull)
{
    void* pos2 = m_kWaterZoneList.GetHeadPos();
    void* next_ = 0;
    while (pos2)
    {
        next_ = m_kWaterZoneList.GetNextPos(pos2);
        if (pos2)
        {
            WaterSurface* pGroup3 = m_kWaterZoneList.Get(pos2);
            void* waterPosB = pGroup3->m_kWaterReferences.GetHeadPos();
            void* waterNext9 = 0;
            while (waterPosB)
            {
                waterNext9 = pGroup3->m_kWaterReferences.GetNextPos(waterPosB);
                if (waterPosB)
                {
                    if (abLOD)
                    {
                        WaterRefr* pRef = static_cast<WaterRefr*>(pGroup3->m_kWaterReferences.Get(waterPosB));
                        PlaceableWaterBase* pBase = pRef->GetPlaceableWaterBase();
                        if (pBase->IsEnabled())
                        {
                            if (abInverseCull)
                            {
                                static_cast<WaterAVObject*>(pRef->GetNiNode())
                                    ->SetAppCulled(!static_cast<WaterAVObject*>(pRef->GetNiNode())->GetAppCulled());
                            }
                            else
                            {
                                static_cast<WaterAVObject*>(pRef->GetNiNode())->SetAppCulled(!abVisible);
                            }
                        }
                    }
                    else
                    {
                        TESObjectREFR* pRef = pGroup3->m_kWaterReferences.Get(waterPosB);
                        if (abInverseCull)
                        {
                            static_cast<WaterAVObject*>(pRef->GetNiNode())
                                ->SetAppCulled(!static_cast<WaterAVObject*>(pRef->GetNiNode())->GetAppCulled());
                        }
                        else
                        {
                            static_cast<WaterAVObject*>(pRef->GetNiNode())->SetAppCulled(!abVisible);
                        }
                    }
                }
                waterPosB = waterNext9;
            }
        }
        pos2 = next_;
    }
}


extern Setting DAT_011c7b54;
struct WaterList_004e83e0
{
    void* Modelloader_GetReferencedThis() const;
    void* DereferenceIfNotNull(void*) const;
    TESObjectREFR*& AddEight(void*) const;
};
struct WaterScanner_004e83e0
{
    bool TESWaterSystem_ActorWithinRangeOfWadingWater(void* apGroup);
};
// Scans the collection's water list and returns true if the player is an entry or within the configured distance of a non-excluded actor.
// @fnv 0x004e83e0
// src: XBOX_RETAIL_PDB 0x004e83e0
// pdb: TESWaterSystem::ActorWithinRangeOfWadingWater | TESWater.obj | retail, call graph (shared callers), high
// pdb params: apGroup
// pdb locals: actoriter, actornext, pactor, dist, actorpos, playerpos
bool WaterScanner_004e83e0::TESWaterSystem_ActorWithinRangeOfWadingWater(void* apGroup)
{
    void* position;
    void* nextPosition =
        reinterpret_cast<WaterList_004e83e0*>(reinterpret_cast<char*>(apGroup) + 0x3c)->Modelloader_GetReferencedThis();
    position = 0;
    while (nextPosition)
    {
        position = reinterpret_cast<WaterList_004e83e0*>(reinterpret_cast<char*>(apGroup) + 0x3c)
                       ->DereferenceIfNotNull(nextPosition);
        if (nextPosition)
        {
            TESObjectREFR* object =
                reinterpret_cast<WaterList_004e83e0*>(reinterpret_cast<char*>(apGroup) + 0x3c)
                    ->AddEight(nextPosition);
            if (g_thePlayer == object)
                return true;
            else if (!object->HasHealth(0))
            {
                LocalPoint3Ext vPlayerPos = *reinterpret_cast<const LocalPoint3Ext*>(((const TESObjectREFR*)g_thePlayer)->GetPos());
                LocalPoint3Ext distance = *reinterpret_cast<const LocalPoint3Ext*>(((const TESObjectREFR*)object)->GetPos());
                vPlayerPos.z = 0.0f;
                distance.z = 0.0f;
                float playerPos = vPlayerPos.SubtractIntoVector(distance).FUN_00457990();
                if (playerPos <= *DAT_011c7b54.Setting_Float_00403e20())
                    return true;
            }
        }
        nextPosition = position;
    }
    return false;
}

namespace fnv_004e8a00 {

struct Pt2
{
    float x, y;
    Pt2();
};

struct WRef
{
    virtual void v0();
    TESObjectREFR* dummy();
    char pad[0x4];
    const NiPoint3& GetPos_v();
    float FUN_008d6f30(float);
    bool Actor_IsPointDeepUnderWater(const NiPoint3&, float);
    bool IsMoving_004938e0();
};

struct WPlayerV
{
    virtual void vfn_0();
};

struct RefPos
{
    virtual void f000();
    virtual void f004();
    virtual void f008();
    virtual void f00c();
};

struct WList
{
    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
    void* Modelloader_GetReferencedThis() const;
    void* DereferenceIfNotNull(void*) const;
    void*& AddEight(void*) const;
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() const;
    void FUN_0066b0d0(void*);
};

struct WList4
{
    void* m_pkHead;
    void* Modelloader_GetReferencedThis() const;
    void FUN_0066b0d0(void*);
};

struct WGroup
{
    void* m_pOwningWater;
    NiPlane plane;
    char pad14[0x3c - 0x14];
    WList refs;
    char pad48[0x58 - 0x48];
    WList4 list58;
    char pad5c;
    bool bActive;
};

struct WData
{
    float f0, f4, f8, fc;
    NiPoint3 m5;
    WData();
};

struct WMap
{
    bool FUN_00853130(void*, WData*&);
    void FUN_00844700(void*, WData*);
    void RemoveKey(void*);
};

struct WSetting
{
    float* Setting_Float_00403e20();
};
struct WGame
{
    void* FUN_005f36f0();
};
struct WCell
{
    bool FUN_004518e0();
};

extern WGame* DAT_011dea10;
extern WSetting DAT_011c7b54;
extern float DAT_010231a0, DAT_0102319c, DAT_01016248, DAT_0102295c;
float LinearInterpolate(float, float, float, float, float);
int __stdcall TESWaterSystem_GetWaterRoot(float);

struct PosObj;
struct VRef
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
};

struct WObj;
extern WObj* DAT_011dea3c;
struct WObj
{
    void* vt;
};

struct WVirt
{
    virtual void p00();
    virtual void p01();
    virtual void p02();
    virtual void p03();
    virtual void p04();
    virtual void p05();
    virtual void p06();
    virtual void p07();
    virtual void p08();
    virtual void p09();
    virtual void p0a();
    virtual void p0b();
    virtual void p0c();
    virtual void p0d();
    virtual void p0e();
    virtual void p0f();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual void p14();
    virtual void p15();
    virtual void p16();
    virtual void p17();
    virtual void p18();
    virtual void p19();
    virtual void p1a();
    virtual void p1b();
    virtual void p1c();
    virtual void p1d();
    virtual void p1e();
    virtual void p1f();
    virtual void p20();
    virtual void p21();
    virtual void p22();
    virtual void p23();
    virtual void p24();
    virtual void p25();
    virtual void p26();
    virtual void p27();
    virtual void p28();
    virtual void p29();
    virtual void p2a();
    virtual void p2b();
    virtual void p2c();
    virtual void p2d();
    virtual void p2e();
    virtual void p2f();
    virtual void p30();
    virtual void p31();
    virtual void p32();
    virtual void p33();
    virtual void p34();
    virtual void p35();
    virtual void p36();
    virtual void p37();
    virtual void p38();
    virtual void p39();
    virtual void p3a();
    virtual void p3b();
    virtual void p3c();
    virtual void p3d();
    virtual void p3e();
    virtual void p3f();
    virtual void p40();
    virtual void p41();
    virtual void p42();
    virtual void p43();
    virtual void p44();
    virtual void p45();
    virtual void p46();
    virtual void p47();
    virtual void p48();
    virtual void p49();
    virtual void p4a();
    virtual void p4b();
    virtual void p4c();
    virtual void p4d();
    virtual void p4e();
    virtual void p4f();
    virtual void p50();
    virtual void p51();
    virtual void p52();
    virtual void p53();
    virtual void p54();
    virtual void p55();
    virtual void p56();
    virtual void p57();
    virtual void p58();
    virtual void p59();
    virtual void p5a();
    virtual void p5b();
    virtual void p5c();
    virtual void p5d();
    virtual void p5e();
    virtual void p5f();
    virtual void p60();
    virtual void p61();
    virtual void p62();
    virtual void p63();
    virtual void p64();
    virtual void p65();
    virtual void p66();
    virtual void p67();
    virtual void p68();
    virtual void p69();
    virtual void p6a();
    virtual void p6b();
    virtual void p6c();
    virtual void p6d();
    virtual void p6e();
    virtual void p6f();
    virtual void p70();
    virtual void p71();
    virtual void p72();
    virtual void p73();
    virtual void p74();
    virtual void p75();
    virtual void p76();
    virtual void p77();
    virtual void p78();
    virtual void p79();
    virtual void p7a();
    virtual void p7b();
    virtual void p7c();
    virtual const NiPoint3& GetPos();
    void* FUN_008d6f30(float);
    bool Actor_IsPointDeepUnderWater(const NiPoint3&, void*);
    bool IsMoving_004938e0();
};

extern WVirt* g_thePlayerW;

struct WSys
{
    char pad[0x3c];
    WList groups;
    char pad48[0x7c - 0x48];
    WMap map;
    bool TESWaterSystem_ActorWithinRangeOfWadingWater(WGroup*);
    void* CreateWaterShaderNode(WGroup*, int);
    void TESWaterSystem_UpdateActorsInWater();
};

// @fnv 0x004e8a00
// src: XBOX_PDB 0x004e8a00
// pdb: TESWaterSystem::UpdateActorsInWater | TESWater.obj | retail, upstream name already matches, high
// pdb locals: bfoundActorInWater, next, iter, pCell, pgroup, actoriter, actornext, bunderWater, pactor, dir, actorpos, pdata, playerpos, lastpos
void WSys::TESWaterSystem_UpdateActorsInWater()
{
    WCell* ct = (WCell*)DAT_011dea10->FUN_005f36f0();
    if (ct && !ct->FUN_004518e0())
        return;
    bool f1 = false;
    void* m5 = groups.Modelloader_GetReferencedThis();
    void* nd = 0;
    while (m5)
    {
        nd = groups.DereferenceIfNotNull(m5);
        if (m5)
        {
            WGroup* group = (WGroup*)groups.AddEight(m5);
            if (group->bActive && !group->refs.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() && TESWaterSystem_ActorWithinRangeOfWadingWater(group))
            {
                void* pos2 = group->refs.Modelloader_GetReferencedThis();
                void* ne = 0;
                while (pos2)
                {
                    ne = group->refs.DereferenceIfNotNull(pos2);
                    if (pos2)
                    {
                        f1 = true;
                        WVirt* ref = (WVirt*)group->refs.AddEight(pos2);
                        bool inside = ref->Actor_IsPointDeepUnderWater(ref->GetPos(), ref->FUN_008d6f30(1.0f));
                        if (!inside && ref->IsMoving_004938e0())
                        {
                            if (!group->list58.Modelloader_GetReferencedThis())
                                group->list58.FUN_0066b0d0(
                                    CreateWaterShaderNode(group, TESWaterSystem_GetWaterRoot(*DAT_011c7b54.Setting_Float_00403e20())));
                            NiPoint3 ny = ((WVirt*)DAT_011dea3c)->GetPos();
                            NiPoint3 refPos = ref->GetPos();
                            refPos.z = group->plane.FUN_0084d030();
                            WData* ea = 0;
                            if (!map.FUN_00853130(ref, ea))
                            {
                                ea = new WData;
                                ea->m5 = refPos;
                                map.FUN_00844700(ref, ea);
                            }
                            Pt2 da;
                            Pt2 m7;
                            da.x = refPos.x - ny.x;
                            da.y = refPos.y - ny.y;
                            m7.x = ea->m5.x - ny.x;
                            m7.y = ea->m5.y - ny.y;
                            ea->m5 = refPos;
                            ea->f0 = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, da.x);
                            ea->f4 = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, da.y);
                            ea->f8 = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, m7.x);
                            ea->fc = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, m7.y);
                        }
                        else
                        {
                            WData* old = 0;
                            if (map.FUN_00853130(ref, old))
                                map.RemoveKey(ref);
                        }
                    }
                    pos2 = ne;
                }
            }
        }
        m5 = nd;
    }
}
}  // namespace fnv_004e8a00

struct Vec2
{
    unsigned int x;
    unsigned int y;
    void FUN_006815c0();
};

extern NiPoint3 DAT_011f426c;

struct FUN_004e8e40_owner
{
    Vec2 first;
    Vec2 second;
    NiPoint3 third;
    FUN_004e8e40_owner* WadingWaterData_WadingWaterData();
};
// Calls FUN_006815c0 on first, second and third, then assigns DAT_011f4980 to first and second and DAT_011f426c to third, returning this.
// @fnv 0x004e8e40
// src: COMMUNITY 0x004e8e40
// pdb: WadingWaterData::WadingWaterData | TESWater.obj | debug, upstream name already matches, high
FUN_004e8e40_owner* FUN_004e8e40_owner::WadingWaterData_WadingWaterData()
{
    first.FUN_006815c0();
    second.FUN_006815c0();
    third.FUN_006815c0();
    first = *reinterpret_cast<const Vec2*>(&DAT_011f4980);
    second = *reinterpret_cast<const Vec2*>(&DAT_011f4980);
    memcpy(&third, &DAT_011f426c, sizeof(third));
    return this;
}

extern void* DAT_010231cc;

struct FUN_004eba20_Sub
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;

    FUN_004eba20_Sub(int aFlag, int aCount);
    ~FUN_004eba20_Sub();
};

struct FUN_004eba20_Tail
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;

    FUN_004eba20_Tail(int aFlag, int aCount);
};

struct FUN_004eba20_Base
{
    void* m_vptr;

    // Sets the object's vtable pointer to DAT_010231cc.
// @fnv 0x004eba20
// pdb: NiTPrimitiveArray<enum NiTexturingProperty::FilterMode>::NiTPrimitiveArray<enum NiTexturingProperty::FilterMode> | TESWater.obj | retail, object-file run extension, low
// pdb note: debug build links it to ImageSpaceEffectParam::ImageSpaceEffectParam
// pdb params: uiMaxSize, uiGrowBy
    FUN_004eba20_Base()
    {
        m_vptr = &DAT_010231cc;
    }
};

struct FUN_004eba20_cls : FUN_004eba20_Base
{
    FUN_004eba20_Sub m_sub04;
    FUN_004eba20_Tail m_sub14;

    FUN_004eba20_cls();
};

FUN_004eba20_cls::FUN_004eba20_cls() : m_sub04(0, 1), m_sub14(0, 1)
{}

struct FUN_004ebb30_m
{
    int pad[4];
    ~FUN_004ebb30_m();
};
struct FUN_004ebb50_m
{
    int pad[4];
    ~FUN_004ebb50_m();
};
struct FUN_004eba90
{
    // Empty constructor that takes an int argument and does nothing.
// @fnv 0x004eba90
// pdb: ImageSpaceEffectParam::~ImageSpaceEffectParam | TESWater.obj | retail, object-file run extension, high
    FUN_004eba90(int)
    {}
    virtual ~FUN_004eba90();
    FUN_004ebb30_m m4;
    FUN_004ebb50_m m14;
};
FUN_004eba90::~FUN_004eba90()
{}

#include "../../include/MEM_CONTEXT.h"


struct NiRenderTargetGroup;
struct WaterRenderedTexture
{
    NiRenderTargetGroup* GetGroup();
};

struct WaterRenderer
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
    virtual void SetBackgroundColor(const NiColorA& kColor);
    virtual void v44();
    virtual void GetBackgroundColor(NiColorA& kColor);
};

struct WaterTextureManager
{
    WaterRenderedTexture* CreateTexture(WaterRenderer* pRenderer, int iType, int a, int b, int c);
};

WaterRenderer* GetWaterRenderer();
WaterTextureManager* __stdcall GetWaterTextureManager();
void SetRenderTargetGroup(unsigned int aiClearMode, NiRenderTargetGroup* apTarget);
void ClearRenderTarget();

struct TESWaterStub
{
    WaterRenderedTexture* TESWaterSystem_InitializeGreyTexture();
};

// @fnv 0x004ed290
// src: COMMUNITY 0x004ed290
// pdb: TESWaterSystem::InitializeGreyTexture | TESWater.obj | retail, upstream name already matches, high
// pdb locals: apTextureToInit, tempMemContext, tmpcolor
WaterRenderedTexture* TESWaterStub::TESWaterSystem_InitializeGreyTexture()
{
    AutoMemContext kMemContext(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                               0x138a);
    NiColorA kOldColor2(0.0f, 0.0f, 0.0f, 0.0f);
    WaterRenderedTexture* pTexture7 = GetWaterTextureManager()->CreateTexture(GetWaterRenderer(), 8, 0, 0, 0);
    GetWaterRenderer()->GetBackgroundColor(kOldColor2);
    GetWaterRenderer()->SetBackgroundColor(NiColorA(0.5f, 0.5f, 0.5f, 0.5f));
    SetRenderTargetGroup(7, pTexture7->GetGroup());
    ClearRenderTarget();
    GetWaterRenderer()->SetBackgroundColor(kOldColor2);
    return pTexture7;
}

struct FUN_00a69940
{
    unsigned int word0, word1, word2, word3;
    FUN_00a69940();
};
struct FUN_0048f200
{
    float x, y, z;
    FUN_0048f200();
    ~FUN_0048f200();
};
struct FUN_00633c90
{
    void* object;
    FUN_00633c90(int);
    ~FUN_00633c90();
    void FUN_0066b0d0(int);
};
struct FUN_004ed5f0
{
    unsigned int state;
    FUN_00a69940 first;
    FUN_00a69940 second;
    FUN_0048f200 translation0;
    FUN_0048f200 translation1;
    FUN_0048f200 translation2;
    FUN_0048f200 translation3;
    FUN_00633c90 pointer0;
    FUN_00633c90 pointer1;
    bool enabled;
    bool flag5d;
    bool flag5e;
    bool visible;
    bool selected;
    FUN_0048f200 rotation0;
    FUN_0048f200 rotation1;
    FUN_0048f200 rotation2;
    FUN_0048f200 rotation3;
    FUN_00633c90 pointer2;
    FUN_00633c90 pointer3;
    void* resource;
    void* listener;
    FUN_00633c90 pointer4;
    FUN_00633c90 pointer5;
    FUN_004ed5f0();
};
// @fnv 0x004ed5f0
FUN_004ed5f0::FUN_004ed5f0() : pointer0(0), pointer1(0), pointer2(0), pointer3(0), pointer4(0), pointer5(0)
{
    pointer2.FUN_0066b0d0(0);
    pointer3.FUN_0066b0d0(0);
    pointer1.FUN_0066b0d0(0);
    selected = false;
    visible = false;
    enabled = false;
}

struct WaterPoint
{
    float x, y, z;
    void Unitize_004a0c10();
};
struct WaterColor
{
    float x, y, z, w;
    WaterColor(float, float, float, float);
};
struct WaterCell
{
    float TESObjectCELL_GetWaterHeight();
};
struct WaterPlayer
{
    WaterCell* FUN_008d6f30();
};
struct WaterContext
{
    int old;
    WaterContext(int, bool, const char*, int);
    ~WaterContext();
};
struct WaterTime
{
    void FUN_00483710();
};
// pdb: class WaterShader, size 0x250 (here 0x1), bases: BSShader, 11 members
struct WaterShader
{
    void FUN_004e2120(bool);
    void SetValue(int);
    void SetByteAtOffset166(bool);
};
struct WaterMain
{
    WaterShader* Main_QDrawWorldAccum();
};
struct WaterVectorSource
{
    WaterPoint& GetTranslate_0043c490();
};
struct WaterData
{
    WaterVectorSource* NiAVObject_GetParent();
};
struct WaterLight
{
    WaterData* FUN_005585e0();
    float GetLinkedValueFloat();
};
struct WaterSky
{
    WaterLight* FUN_0045cd60();
    WaterPoint& FUN_0043b5d0();
};
WaterSky* WaterGetSky();
struct WaterWorld
{
    void* FUN_005f36f0();
};
struct WaterState
{
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty();
};
extern WaterPlayer* waterPlayer;
extern WaterMain* waterMain;
extern WaterWorld* waterWorld;
extern WaterTime waterTime;
extern bool waterSkip, waterEnabled, waterOverride, waterUnder, waterRenderUnder, waterShaderUnder, waterWorldUnder,
    waterHasWorld, waterNewFrame, waterForceA, waterForceB;
extern float waterCameraZ, waterLightX, waterLightY, waterLightZ, waterIntensity, waterOffsetX, waterOffsetY,
    waterOffsetZ, waterBlend;
extern NiCamera* waterCamera;
void WaterSetUpdate(int);
void WaterSetColor(int, WaterColor);
void WaterSetFlag(int);
double WaterMin(float, double);
double WaterMax(float, double);
bool WaterDisableBlend();
bool WaterRenderEnabled();
int WaterRenderMode(int);
struct WaterUpdate
{
    unsigned unk00;
    unsigned unk04;
    unsigned unk08;
    unsigned unk0c;
    unsigned unk10;
    unsigned unk14;
    unsigned unk18;
    unsigned unk1c;
    unsigned unk20;
    unsigned unk24;
    unsigned unk28;
    unsigned unk2c;
    unsigned unk30;
    unsigned unk34;
    unsigned unk38;
    WaterState state;
    void TESWaterSystem_UpdateLODWater(NiCamera*, bool);
    void TESWaterSystem_UpdatePlaceableWater(NiCamera*, bool);
    bool TESWaterSystem_CheckUpdateActorsInWater();
    void TESWaterSystem_UpdateActorsInWater();
    void UpdateWaterObjects();
    void UpdateWaterSound();
    void TESWaterSystem_UpdateWaterSystem(NiCamera*, void*);
};
// @fnv 0x004e1bc0
// src: COMMUNITY 0x004e1bc0
// pdb: TESWaterSystem::UpdateWaterSystem | TESWater.obj | retail, upstream name already matches, high
// pdb params: apCamera, apNode
// pdb locals: eyepos, tempMemContext, sundir, suncolor
void WaterUpdate::TESWaterSystem_UpdateWaterSystem(NiCamera* apCamera, void* apNode)
{
    WaterContext context(29, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp", 279);
    unk00 = 0;
    unk04 = 0;
    if (!waterPlayer->FUN_008d6f30())
        return;
    if (waterSkip)
    {
        waterSkip = false;
        return;
    }
    WaterSetUpdate(0);
    waterTime.FUN_00483710();
    WaterPoint position4 = reinterpret_cast<const WaterPoint&>(apCamera->NiAVObject_GetWorldTranslate());
    WaterSetColor(30, WaterColor(position4.x, position4.y, position4.z, 0.0f));
    waterCamera = apCamera;
    if (!waterEnabled)
    {
        waterTime.FUN_00483710();
        return;
    }
    WaterSetFlag(0);
    if (waterPlayer && waterPlayer->FUN_008d6f30())
    {
        if (waterOverride || apCamera->NiAVObject_GetWorldTranslate().z < waterPlayer->FUN_008d6f30()->TESObjectCELL_GetWaterHeight())
        {
            waterUnder = true;
            waterMain->Main_QDrawWorldAccum()->FUN_004e2120(true);
            waterRenderUnder = true;
            waterCameraZ = apCamera->NiAVObject_GetWorldTranslate().z;
        }
        else
        {
            waterUnder = false;
            waterMain->Main_QDrawWorldAccum()->FUN_004e2120(false);
            waterRenderUnder = false;
        }
        waterShaderUnder = waterUnder;
        waterMain->Main_QDrawWorldAccum()->SetValue((int)waterPlayer->FUN_008d6f30()->TESObjectCELL_GetWaterHeight());
        waterMain->Main_QDrawWorldAccum()->SetByteAtOffset166(true);
    }
    else
        waterMain->Main_QDrawWorldAccum()->SetByteAtOffset166(false);
    waterShaderUnder = waterUnder;
    WaterPoint lightDir = WaterGetSky()->FUN_0045cd60()->FUN_005585e0()->NiAVObject_GetParent()->GetTranslate_0043c490();
    lightDir.Unitize_004a0c10();
    waterLightX = lightDir.x;
    waterLightY = lightDir.y;
    waterLightZ = lightDir.z;
    waterIntensity =
        (float)WaterMin(1.0f, WaterMax(0.0f, WaterGetSky()->FUN_0045cd60()->GetLinkedValueFloat() * 100.0));
    WaterPoint skyOffset = WaterGetSky()->FUN_0043b5d0();
    waterOffsetX = skyOffset.x;
    waterOffsetY = skyOffset.y;
    waterOffsetZ = skyOffset.z;
    if (waterIntensity == 0.0)
        waterBlend = 0.0f;
    else
        waterBlend = waterIntensity;
    if (WaterDisableBlend())
        waterBlend = 0.0f;
    if (waterWorld->FUN_005f36f0())
        waterHasWorld = true;
    else
        waterHasWorld = false;
    TESWaterSystem_UpdateLODWater(apCamera, waterNewFrame);
    if (!state.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() || waterForceA || waterForceB)
    {
        TESWaterSystem_UpdatePlaceableWater(apCamera, waterNewFrame);
        waterNewFrame = false;
        if (WaterRenderEnabled() && WaterRenderMode(0) >= 2 && !state.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
        {
            if (TESWaterSystem_CheckUpdateActorsInWater())
                TESWaterSystem_UpdateActorsInWater();
            UpdateWaterObjects();
        }
        UpdateWaterSound();
    }
    waterForceB = false;
    waterForceA = false;
    WaterSetFlag(1);
    waterTime.FUN_00483710();
}

namespace fnv_004e21b0 {
struct WPtr
{
    void* m_p;
    void* Get();
    void Set(void* p);
};
struct WListPos;
struct WPosList
{
    void* m_pFirstNode;
    void* m_pTail;
    unsigned int m_uiItemCount;
    WListPos* GetHead();
    WListPos* GetNext(WListPos* pos);
    void*& GetAt(WListPos* pos);
};
struct WSetting
{
    int unk0;
    bool* Get();
};
struct WClearable
{
    int unk0;
    void Clear();
};
struct WClearable2
{
    int unk0;
    void Reset();
};
struct WCountList
{
    int unk0;
    int Count();
};
struct WCheck
{
    int unk0;
    bool Test();
};
struct WFlag2;
struct WHolder
{
    WFlag2* GetGeom();
};
struct WFade
{
    WHolder* GetHolder();
};
WFlag2* GetGlobalFlag();
struct WFlagObj
{
    bool IsSet();
};
struct WFlag2
{
    bool Check();
};
struct WCell
{
    bool GetFlagObj();
};
struct WBase
{
    bool IsA();
    bool IsB();
    bool IsC();
    bool IsD();
    bool IsE();
    bool IsF();
};
struct WNode;
struct WShaderProp
{
    char pad[0x63];
    bool b63;
    char pad2[0x80 - 0x64];
    bool b80;
    bool b81;
    char pad3[0x138 - 0x82];
    WPtr p138;
    WPtr p13c;
    WPtr p140;
    WPtr p144;
};
struct WTex
{
    int Type();
};
struct WNode
{
    bool IsHidden();
    WTex* GetTex();
    WShaderProp* GetProperty(int i);
};
struct WWorld
{
    bool IsB();
};
struct WRef
{
    virtual void w0();
    virtual void w4();
    virtual void w8();
    virtual void wc();
    virtual void w10();
    virtual void w14();
    virtual void w18();
    virtual void w1c();
    virtual void w20();
    virtual void w24();
    virtual void w28();
    virtual void w2c();
    virtual void w30();
    virtual void w34();
    virtual void w38();
    virtual void w3c();
    virtual void w40();
    virtual void w44();
    virtual void w48();
    virtual void w4c();
    virtual void w50();
    virtual void w54();
    virtual void w58();
    virtual void w5c();
    virtual void w60();
    virtual void w64();
    virtual void w68();
    virtual void w6c();
    virtual void w70();
    virtual void w74();
    virtual void w78();
    virtual void w7c();
    virtual void w80();
    virtual void w84();
    virtual void w88();
    virtual void w8c();
    virtual void w90();
    virtual void w94();
    virtual void w98();
    virtual void w9c();
    virtual void wa0();
    virtual void wa4();
    virtual void wa8();
    virtual void wac();
    virtual void wb0();
    virtual void wb4();
    virtual void wb8();
    virtual void wbc();
    virtual void wc0();
    virtual void wc4();
    virtual void wc8();
    virtual void wcc();
    virtual void wd0();
    virtual void wd4();
    virtual void wd8();
    virtual void wdc();
    virtual void we0();
    virtual void we4();
    virtual void we8();
    virtual void wec();
    virtual void wf0();
    virtual void wf4();
    virtual void wf8();
    virtual void wfc();
    virtual void w100();
    virtual void w104();
    virtual void w108();
    virtual void w10c();
    virtual void w110();
    virtual void w114();
    virtual void w118();
    virtual void w11c();
    virtual void w120();
    virtual void w124();
    virtual void w128();
    virtual void w12c();
    virtual void w130();
    virtual void w134();
    virtual void w138();
    virtual void w13c();
    virtual void w140();
    virtual void w144();
    virtual void w148();
    virtual void w14c();
    virtual void w150();
    virtual void w154();
    virtual void w158();
    virtual void w15c();
    virtual void w160();
    virtual void w164();
    virtual void w168();
    virtual void w16c();
    virtual void w170();
    virtual void w174();
    virtual void w178();
    virtual void w17c();
    virtual void w180();
    virtual void w184();
    virtual void w188();
    virtual void w18c();
    virtual void w190();
    virtual void w194();
    virtual void w198();
    virtual void w19c();
    virtual void w1a0();
    virtual void w1a4();
    virtual void w1a8();
    virtual void w1ac();
    virtual void w1b0();
    virtual void w1b4();
    virtual void w1b8();
    virtual void w1bc();
    virtual void w1c0();
    virtual void w1c4();
    virtual void w1c8();
    virtual void w1cc();
    virtual WNode* Get3D();

    WBase* GetBase();
    WCell* GetContainingCell();
    WHolder* GetHolder();
};
struct WWater
{
    virtual void w0();
    virtual void w4();
    virtual void w8();
    virtual void wc();
    virtual void w10();
    virtual void w14();
    virtual void w18();
    virtual void w1c();
    virtual void w20();
    virtual void w24();
    virtual void w28();
    virtual void w2c();
    virtual void w30();
    virtual void w34();
    virtual void w38();
    virtual void w3c();
    virtual void w40();
    virtual void w44();
    virtual void w48();
    virtual void w4c();
    virtual void w50();
    virtual void w54();
    virtual void w58();
    virtual void w5c();
    virtual void w60();
    virtual void w64();
    virtual void w68();
    virtual void w6c();
    virtual void w70();
    virtual void w74();
    virtual void w78();
    virtual void w7c();
    virtual void w80();
    virtual void w84();
    virtual void w88();
    virtual void w8c();
    virtual void w90();
    virtual void w94();
    virtual void w98();
    virtual void w9c();
    virtual void wa0();
    virtual void wa4();
    virtual void wa8();
    virtual void wac();
    virtual void wb0();
    virtual void wb4();
    virtual void wb8();
    virtual void wbc();
    virtual void wc0();
    virtual void wc4();
    virtual void wc8();
    virtual void wcc();
    virtual void wd0();
    virtual void wd4();
    virtual void wd8();
    virtual void wdc();
    virtual void we0();
    virtual void we4();
    virtual void we8();
    virtual void wec();
    virtual void wf0();
    virtual void wf4();
    virtual void wf8();
    virtual void wfc();
    virtual void w100();
    virtual void w104();
    virtual void w108();
    virtual void w10c();
    virtual void w110();
    virtual void w114();
    virtual void w118();
    virtual void w11c();
    virtual void w120();
    virtual void w124();
    virtual void w128();
    virtual void w12c();
    virtual const char* GetEditorID();

    char pad[0x30 - 4];
    WPtr p30;
};
struct WPlane
{
    float x, y, z, d;
    float Height() const;
};
struct WAccum
{
    int unk0;
    void Accum();
};
struct WGroup
{
    WWater* water;
    WPlane plane1;
    WPlane plane2;
    WPosList refs;
    WCheck c30;
    int unk34;
    int unk38;
    WCheck c3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54;
    WPtr p58;
    bool b5c;
    bool b5d;
    bool b5e;
    bool b5f;
    bool b60;
    char pad61[0x7c - 0x61];
    WAccum a7c;
    char pad80[0x88 - 0x80];
    WAccum a88;
    char pad8c[0x9c - 0x8c];
    int i9c;
    int ia0;
    int ia4;
    WPtr pa8;
    unsigned short usac;
};
struct WRect
{
    float l, r, t, b;
    WRect(float a, float b2, float c, float d);
};
struct WRenderer
{
    virtual void w0();
    virtual void w4();
    virtual void w8();
    virtual void wc();
    virtual void w10();
    virtual void w14();
    virtual void w18();
    virtual void w1c();
    virtual void w20();
    virtual void w24();
    virtual void w28();
    virtual void w2c();
    virtual void w30();
    virtual void w34();
    virtual void w38();
    virtual void w3c();
    virtual void w40();
    virtual void w44();
    virtual void w48();
    virtual void w4c();
    virtual void w50();
    virtual void w54();
    virtual void w58();
    virtual void w5c();
    virtual void w60();
    virtual void w64();
    virtual void w68();
    virtual void w6c();
    virtual void w70();
    virtual void w74();
    virtual void w78();
    virtual void w7c();
    virtual void w80();
    virtual void w84();
    virtual void w88();
    virtual void w8c();
    virtual void w90();
    virtual void w94();
    virtual void w98();
    virtual void w9c();
    virtual void wa0();
    virtual void wa4();
    virtual void wa8();
    virtual void SetViewport(WRect* r);
    virtual void wb0();
    virtual void GetViewport(WRect* r);
};
struct WSys
{
    int IsMenuMode();
};
struct WCam
{
    void Update();
};
struct WTexObj
{
    int Index();
};
struct WSPtrHolder
{
    void Apply();
};
struct WOffscreen
{
    char data[0x84];
    WOffscreen();
    ~WOffscreen();
    void SetFlags(int aiVSize, int aiPSize);
    void SetClear(int a, float r, float g, float b2, float al);
};
struct WDrawer
{
    void Draw(WRenderer* r, void* tex, WOffscreen* o, int z);
};
struct WObj2
{
    void Release();
};

extern int DAT_011c7a68;
extern bool DAT_011c7a66;
extern bool DAT_011c7a67;
extern int DAT_011c7a6c;
extern int DAT_011c7a70;
extern int DAT_011c7a74;
extern WSys* DAT_011dea10;
extern WSetting DAT_011c7a90;
extern WSetting DAT_011c7aa8;
extern WSetting DAT_011c7b6c;
extern WSetting DAT_011c7c60;
extern WSetting DAT_011c7bbc;
extern WSetting DAT_011c7c00;
extern WPtr DAT_011c7b68;
extern WPtr DAT_011c7b64;
extern WRect DAT_011a9bd0;

bool IsDisabled();
WCam* GetCamera();
WRenderer* GetRenderer();
WObj2* __stdcall GetRenderedTex(void* p);
WDrawer* __stdcall GetDrawer(int i);
int sprintf_s_(char* buf, int n, const char* fmt, ...);
void ConsolePrint(const char* fmt, ...);
void SetRenderTarget(int aiClearMode, int apTarget);
void BeginScene();
void SetStencil(int aeFunc, int auiRef, int auiTestMask, int aeLock);
void EndScene();
void RenderGroupPass(int count, WRect rect);
struct WTarget
{
    int GetIdx();
};

struct WPos3
{
    float x, y, z;
};
struct WActor
{
    WPos3* GetPos();
};

struct FUN_004e21b0_cls
{
    int m_uiItemCount;
    char pad04[0x3c - 4];
    WPosList groups;
    int unk48;
    WClearable l4c;
    int unk50, unk54, unk58;
    WClearable l5c;
    int unk60, unk64, unk68;
    WClearable l6c;
    void TESWaterSystem_UpdatePlaceableWater(WActor* apCamera, bool abForceUpdate);
    bool ShouldShow(WRef* apWaterRef, WActor* apCamera);
    WNode* GetRefNode(WRef* apWaterRef);
    void Cleanup(WGroup* g, int a, int b);
    void DoReflect(WActor* apCamera);
    void DoRefract(WActor* actor);
    void RenderReflect(WActor* apCamera, WGroup* apWaterGroup, bool abLOD);
    void RenderRefract(WActor* actor, WGroup* g);
    void FinishReflect();
    void FinishRefract();
    void Finalize(WGroup* g);
    void FinalizeReflect(WGroup* apWaterGroup);
    void SetupDepth(void* tex, WGroup* g, bool first, unsigned short id);
    void FinishDepth(WGroup* apWaterGroup, unsigned short auReadMask);
    void UpdateA(WGroup* g);
    void UpdateB(WGroup* apWaterGroup);
};

// Scans water groups and their refs, flags visible groups, renders reflection/refraction passes, and finalizes or cleans up each group.
// @fnv 0x004e21b0
// src: XBOX_RETAIL_PDB 0x004e21b0
// pdb: TESWaterSystem::UpdatePlaceableWater | TESWater.obj | retail, string-set bridge, high
// pdb params: apCamera, abForceUpdate
// pdb locals: bfoundGroupToRender, next, iter, bfoundDepthToRender, pgroup, waternext, wateriter, pwater, pref, pobj, pshader, pgeom, pprop, pkWaterProp, pkWadingWaterProp, newClearColor, eyepos, bclearAll, oldClearColor, tmp, pparams
void FUN_004e21b0_cls::TESWaterSystem_UpdatePlaceableWater(WActor* apCamera, bool abForceUpdate)
{
    WListPos* aPos3;
    WListPos* next;
    bool b = false;
    bool B = false;
    DAT_011c7a68 = 0;
    aPos3 = groups.GetHead();
    next = 0;
    while (aPos3)
    {
        next = groups.GetNext(aPos3);
        if (aPos3)
        {
            WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
            g4->b5d = false;
            g4->b5f = false;
            g4->b5e = false;
            g4->b60 = false;
            WListPos* ipos;
            WListPos* inext;
            ipos = g4->refs.GetHead();
            inext = 0;
            while (ipos)
            {
                inext = g4->refs.GetNext(ipos);
                if (ipos)
                {
                    WRef* ref = (WRef*)g4->refs.GetAt(ipos);
                    WBase* obj = ref->GetBase();
                    if (ref && ref->Get3D() &&
                        ((ref->GetContainingCell() && ref->GetContainingCell()->GetFlagObj()) ||
                         (obj->IsA() && !DAT_011dea10->IsMenuMode())) &&
                        ((!ref->Get3D()->IsHidden() && ShouldShow(ref, apCamera)) || abForceUpdate))
                    {
                        if (!g4->b5d)
                        {
                            DAT_011c7a68++;
                            g4->b5d = true;
                            b = true;
                            if (!IsDisabled())
                            {
                                if (DAT_011dea10->IsMenuMode())
                                    g4->b5f = true;
                                else if (g4->b5c)
                                    DAT_011c7a66 = true;
                                else
                                    DAT_011c7a67 = true;
                            }
                        }
                        if (obj->IsB() && obj->IsC())
                        {
                            if (!g4->c3c.Test() || !g4->c30.Test() ||
                                (ref->GetHolder()->GetGeom() && !ref->GetHolder()->GetGeom()->Check()) || obj->IsD() ||
                                (obj->IsE() && !GetGlobalFlag()->Check()))
                            {
                                g4->b5e = true;
                                B = true;
                            }
                        }
                        if (!DAT_011dea10->IsMenuMode() && *DAT_011c7a90.Get() &&
                            (obj->IsE() || *DAT_011c7aa8.Get() || obj->IsF()))
                        {
                            g4->b60 = true;
                        }
                    }
                    if (!g4 || (ref && g4 && !g4->b5d))
                    {
                        WNode* node = GetRefNode(ref);
                        if (node)
                        {
                            WNode* n = node;
                            WTex* tex = n->GetTex();
                            if (tex && tex->Type() == 13)
                            {
                                WShaderProp* raw = node->GetProperty(3);
                                WShaderProp* pMat4 = raw;
                                pMat4->p13c.Set(0);
                                pMat4->p140.Set(0);
                                pMat4->p138.Set(0);
                                pMat4->p144.Set(0);
                            }
                        }
                    }
                    else
                    {
                        WNode* node = GetRefNode(ref);
                        if (node)
                        {
                            WNode* n = node;
                            WTex* tex = n->GetTex();
                            if (tex && tex->Type() == 13)
                            {
                                WShaderProp* raw = node->GetProperty(3);
                                WShaderProp* pMat4 = raw;
                                if (!pMat4->b80 || !*DAT_011c7b6c.Get())
                                    pMat4->p13c.Set(0);
                                if (!pMat4->b81 || !*DAT_011c7c60.Get())
                                    pMat4->p140.Set(0);
                                if (!pMat4->b63 || !*DAT_011c7bbc.Get())
                                    pMat4->p144.Set(0);
                                pMat4->p138.Set(0);
                            }
                        }
                    }
                }
                ipos = inext;
            }
            if (g4 && !g4->b5d)
            {
                if (g4->p58.Get())
                {
                    WShaderProp* raw = ((WNode*)g4->p58.Get())->GetProperty(3);
                    WShaderProp* prop = raw;
                    prop->p13c.Set(0);
                    prop->p140.Set(0);
                    prop->p144.Set(0);
                    prop->p138.Set(0);
                }
                Cleanup(g4, 0, 0);
            }
            else if (g4)
            {
                if (g4->p58.Get())
                {
                    WShaderProp* raw = ((WNode*)g4->p58.Get())->GetProperty(3);
                    WShaderProp* prop = raw;
                    if (!prop->b80 || !*DAT_011c7b6c.Get())
                        prop->p13c.Set(0);
                    if (!prop->b81 || !*DAT_011c7c60.Get())
                        prop->p140.Set(0);
                    if (!prop->b63 || !*DAT_011c7bbc.Get())
                        prop->p144.Set(0);
                    prop->p138.Set(0);
                }
                if (!*DAT_011c7b6c.Get())
                    Cleanup(g4, 0, 0);
                if (!*DAT_011c7bbc.Get())
                {
                    if (DAT_011c7b68.Get())
                        GetRenderedTex(DAT_011c7b68.Get())->Release();
                    DAT_011c7b68.Set(0);
                }
            }
        }
        aPos3 = next;
    }

    if (b || DAT_011c7a66 || DAT_011c7a67)
    {
        if (!DAT_011dea10->IsMenuMode())
        {
            if (DAT_011c7a66)
            {
                DAT_011c7a6c = m_uiItemCount;
                m_uiItemCount++;
                DoReflect(apCamera);
            }
            if (DAT_011c7a67)
            {
                DAT_011c7a70 = m_uiItemCount;
                m_uiItemCount++;
                DoRefract(apCamera);
            }
        }
        aPos3 = groups.GetHead();
        next = 0;
        while (aPos3)
        {
            next = groups.GetNext(aPos3);
            if (aPos3)
            {
                WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                if (g4->b5d && !IsDisabled())
                {
                    l4c.Clear();
                    l5c.Clear();
                    g4->a7c.Accum();
                    g4->a88.Accum();
                    if (m_uiItemCount + 1 < 16)
                    {
                        if (*DAT_011c7b6c.Get() && g4->b5f)
                        {
                            g4->i9c = m_uiItemCount;
                            m_uiItemCount++;
                            if (*DAT_011c7c00.Get() || DAT_011dea10->IsMenuMode())
                                RenderReflect(apCamera, g4, false);
                            else
                                RenderReflect(apCamera, g4, true);
                        }
                        if (g4->b5e && *DAT_011c7bbc.Get())
                        {
                            g4->ia0 = m_uiItemCount;
                            m_uiItemCount++;
                            RenderRefract(apCamera, g4);
                        }
                    }
                    else
                    {
                        char buf[256];
                        sprintf_s_(
                            buf, 256,
                            "WATER: Can not render water group at height %f using water type %s. You are using too many water groups : %d",
                            g4->plane1.Height(), g4->water->GetEditorID(), ((WCountList*)&groups)->Count());
                        ConsolePrint("%s", buf);
                        g4->b5d = false;
                    }
                }
            }
            aPos3 = next;
        }
        if (!DAT_011dea10->IsMenuMode())
        {
            if (DAT_011c7a66 && !IsDisabled())
                FinishReflect();
            if (DAT_011c7a67 && !IsDisabled())
                FinishRefract();
            aPos3 = groups.GetHead();
            next = 0;
            while (aPos3)
            {
                next = groups.GetNext(aPos3);
                if (aPos3)
                {
                    WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                    if (g4->b5d && !IsDisabled())
                        Finalize(g4);
                    else
                        Cleanup(g4, 0, 0);
                }
                aPos3 = next;
            }
        }
        else
        {
            aPos3 = groups.GetHead();
            next = 0;
            while (aPos3)
            {
                next = groups.GetNext(aPos3);
                if (aPos3)
                {
                    WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                    if (g4->b5d && !IsDisabled())
                    {
                        if (*DAT_011c7b6c.Get() && g4->b5f)
                            FinalizeReflect(g4);
                        Finalize(g4);
                    }
                    else
                    {
                        Cleanup(g4, 0, 0);
                    }
                }
                aPos3 = next;
            }
        }
        bool first = true;
        aPos3 = groups.GetHead();
        next = 0;
        WRect old(0.0f, 0.0f, 0.0f, 0.0f);
        GetRenderer()->GetViewport(&old);
        WRect full = DAT_011a9bd0;
        GetRenderer()->SetViewport(&full);
        WPos3 p9 = *apCamera->GetPos();
        RenderGroupPass(30, WRect(p9.x, p9.y, p9.z, 0.0f));
        while (aPos3)
        {
            next = groups.GetNext(aPos3);
            if (aPos3)
            {
                WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                if (g4->b5d && *DAT_011c7bbc.Get() && g4->b5e && !IsDisabled())
                {
                    if (first)
                        SetRenderTarget(7, ((WTexObj*)DAT_011c7b68.Get())->Index());
                    else
                        SetRenderTarget(0, ((WTexObj*)DAT_011c7b68.Get())->Index());
                    SetupDepth(g4->pa8.Get(), g4, first, g4->usac);
                    BeginScene();
                    DAT_011c7a74 = *(int*)&g4->usac;
                    WOffscreen off;
                    off.SetFlags(0, 1);
                    off.SetClear(0, 1.0f, 0.0f, 0.0f, 1.0f);
                    SetStencil(2, 0xff, *(int*)&g4->usac, 0);
                    GetDrawer(0x28)->Draw(GetRenderer(), DAT_011c7b68.Get(), &off, 0);
                    FinishDepth(g4, g4->usac);
                    EndScene();
                    first = false;
                }
            }
            aPos3 = next;
        }
        GetRenderer()->SetViewport(&old);
        l6c.Clear();
        aPos3 = groups.GetHead();
        next = 0;
        while (aPos3)
        {
            next = groups.GetNext(aPos3);
            if (aPos3)
            {
                WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                if (g4->b5d)
                {
                    UpdateA(g4);
                    UpdateB(g4);
                }
            }
            aPos3 = next;
        }
    }
    else
    {
        if (DAT_011c7b68.Get())
            GetRenderedTex(DAT_011c7b68.Get())->Release();
        if (DAT_011c7b64.Get())
            GetRenderedTex(DAT_011c7b64.Get())->Release();
        aPos3 = groups.GetHead();
        next = 0;
        while (aPos3)
        {
            next = groups.GetNext(aPos3);
            if (aPos3)
            {
                WGroup* g4 = (WGroup*)groups.GetAt(aPos3);
                if (g4->water && g4->water->p30.Get())
                {
                    GetRenderedTex(g4->water->p30.Get())->Release();
                    g4->water->p30.Set(0);
                }
            }
            aPos3 = next;
        }
        DAT_011c7b68.Set(0);
        DAT_011c7b64.Set(0);
    }
}
}  // namespace fnv_004e21b0

class NiProperty;
namespace fnv_004e3320 {
struct WaterGroup : WaterSurface
{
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
    unsigned char unk5c;
    bool needsUpdate;
};
struct WaterNodeLink
{
    void FUN_006e5cc0(const WaterNodeLink*);
    void FUN_0066b0d0(void*);
};
struct WaterShaderProperty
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
    unsigned short unk60;
    bool reflected;
    unsigned char unk63;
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
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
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
    WaterNodeLink node;
};


struct InteriorState
{
    void* FUN_005f36f0();
};
extern WaterNodeLink DAT_011c7ad4, DAT_011c7c2c;
extern bool DAT_011c7a66, DAT_011c7a67;
void FNV_Warning(const char*);
struct WaterSystemUpdate : TESWaterSystem
{
    WaterGroup* group;
    bool TESWaterSystem_IsWaterNodeVisible(TESObjectREFR*, void*);
    NiGeometry* TESWaterSystem_GetWaterGeometry(TESObjectREFR*);
    void ClearTextureAndShaderTextures(WaterGroup*, int, int);
    void TESWaterSystem_UpdateWaterShaderProperties(WaterGroup*);
    void TESWaterSystem_UpdateLODWater(void* apCamera, bool abForceUpdate);
};
// Iterates the group's water references, marks the group for update when a reference needs it or force is set, and updates or clears each water shader property.
// @fnv 0x004e3320
// src: XBOX_RETAIL_PDB 0x004e3320
// pdb: TESWaterSystem::UpdateLODWater | TESWater.obj | retail, string-set bridge, high
// pdb params: apCamera, abForceUpdate
// pdb locals: waternext, wateriter, pref, pobj, pprop, pkWaterProp
void WaterSystemUpdate::TESWaterSystem_UpdateLODWater(void* apCamera, bool abForceUpdate)
{
    if (group)
    {
        if (reinterpret_cast<InteriorState*>(g_TES)->FUN_005f36f0())
        {
            FNV_Warning("WATER: LOD Water objects still trying to update in an interior when they should not be.");
            return;
        }
        group->needsUpdate = false;
        void* position = group->m_kWaterReferences.GetHeadPos();
        void* nextPosition = 0;
        while (position)
        {
            nextPosition = group->m_kWaterReferences.GetNextPos(position);
            if (position)
            {
                TESObjectREFR* reference = group->m_kWaterReferences.Get(position);
                if ((reference->GetNiNode() &&
                     !reinterpret_cast<NiAVObject*>(reference->GetNiNode())->GetAppCulled_00456610() &&
                     TESWaterSystem_IsWaterNodeVisible(reference, apCamera)) ||
                    abForceUpdate)
                {
                    group->needsUpdate = true;
                    NiGeometry* geometry = TESWaterSystem_GetWaterGeometry(reference);
                    if (geometry)
                    {
                        NiProperty* property = reinterpret_cast<NiProperty*>(geometry->GetProperty(3));
                        WaterShaderProperty* waterProperty = reinterpret_cast<WaterShaderProperty*>(property);
                        if (!TESWaterSystem_GetPlayerUnderwater())
                        {
                            if (waterProperty->reflected)
                            {
                                DAT_011c7a66 = true;
                                waterProperty->node.FUN_006e5cc0(&DAT_011c7ad4);
                            }
                            else
                            {
                                DAT_011c7a67 = true;
                                waterProperty->node.FUN_006e5cc0(&DAT_011c7c2c);
                            }
                        }
                        else
                        {
                            ClearTextureAndShaderTextures(group, 0, 0);
                        }
                    }
                }
                else if (reference->GetNiNode())
                {
                    NiGeometry* geometry = TESWaterSystem_GetWaterGeometry(reference);
                    if (geometry)
                    {
                        NiProperty* property = reinterpret_cast<NiProperty*>(geometry->GetProperty(3));
                        WaterShaderProperty* waterProperty = reinterpret_cast<WaterShaderProperty*>(property);
                        waterProperty->node.FUN_0066b0d0(0);
                    }
                }
            }
            position = nextPosition;
        }
        if (group->needsUpdate)
            TESWaterSystem_UpdateWaterShaderProperties(group);
    }
}
}  // namespace fnv_004e3320

namespace PlaneRegistry {
struct Matrix
{
    ::NiPoint3 FUN_004b4500(const ::NiPoint3&);
};
struct Plane
{
    float x, y, z, d;
    Plane(const ::NiPoint3&, const ::NiPoint3&);
    const ::NiPoint3& FUN_006815c0();
    float FUN_0084d030();
};
struct Update
{
    float time;
    int flags, extra;
    Update(float, int, int);
};
struct String
{
    const char* FUN_0043b1b0();
};
struct Node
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
    virtual void UpdateNode(Update*);
    const ::NiPoint3& NiAVObject_GetWorldTranslate();
    void NiAVObject_SetTranslate(const ::NiPoint3&);
    String* FUN_00413f40();
};
struct Physics
{
    void TESObjectCELL_SetWaterHeight(float);
};
struct Base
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
    virtual void* GetType();
};
struct Object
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
    virtual bool IsSpecial();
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
    virtual Node* GetNode();
    Base* BGSSaveFormBuffer_GetForm();
    void TESObjectREFR_SetLocationOnReference(const ::NiPoint3&);
    Physics* FUN_008d6f30();
};
struct ReferenceListNode
{
    void* head;
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(Object**);
};
struct Record
{
    void* type;
    Plane first, second;
    ReferenceListNode objects;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    bool active;
    char unk5d, unk5e, unk5f;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    Record();
    static void* operator new(unsigned int);
};
struct List
{
    void* head;
    void* Modelloader_GetReferencedThis();
    void* DereferenceIfNotNull(void*);
    Record*& AddEight(void*);
    void NiTPointerListBase_InsertBefore_0(void*, Record**);
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_BSMultiBoundRoom_AddTail(Record**);
};
struct BoolSetting
{
    const bool& FUN_00408d60();
};
extern BoolSetting DAT_011c7adc;
struct FloatSetting
{
    const float& Setting_Float_00403e20();
};
extern FloatSetting DAT_011c7a7c;
extern float DAT_01012054, DAT_01013ea4;
extern char DAT_01023130[];


void Warning_005b5e40(const char*, ...);
struct Water
{
    float FUN_0045cd80();
};
struct World
{
    int FUN_005f36f0();
    Water* FUN_004fd3e0();
};
extern World* DAT_011dea10;
struct Owner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    List records;
    void TESWaterSystem_UpdateShader(Record*, Object*);
    void TESWaterSystem_EnableWaterSystem();
    void TESWaterSystem_ResetStencilBitRefs();
    bool TESWaterSystem_AddPlaceableWater_004e4730(Object*, const ::NiPoint3*, Matrix*);
};
// @fnv 0x004e4730
// src: XBOX_PDB 0x004e4730
// pdb: TESWaterSystem::AddPlaceableWater | TESWater.obj | debug, unique string literal, high
// pdb params: apWaterRef, arPosition, arRotation
// pdb locals: n2, reflectplane, insertbefore, pwater, next, n1, refractplane, iter, bfoundGroup, pgroup, pwatertype, UpdateData, newpos, pnewgroup
bool Owner::TESWaterSystem_AddPlaceableWater_004e4730(Object* apWaterRef, const ::NiPoint3* arPosition, Matrix* arRotation)
{
    if (!DAT_011c7adc.FUN_00408d60())
        return false;
    ::NiPoint3 normal9(0.0f, 0.0f, 1.0f);
    ::NiPoint3 oppositeX(0.0f, 0.0f, DAT_01012054);
    normal9 = arRotation->FUN_004b4500(normal9);
    normal9.Unitize();
    oppositeX = arRotation->FUN_004b4500(oppositeX);
    oppositeX.Unitize();
    Plane plane(normal9, *arPosition);
    Plane reverse4(oppositeX, *arPosition);
    Base* base = apWaterRef->BGSSaveFormBuffer_GetForm();
    void* pos2 = records.Modelloader_GetReferencedThis();
    void* next2 = 0;
    void* beforeB = 0;
    bool found = false;
    while (pos2)
    {
        next2 = records.DereferenceIfNotNull(pos2);
        if (pos2)
        {
            Record* record = records.AddEight(pos2);
            if (AreVectorsEqual(record->first.FUN_006815c0(), plane.FUN_006815c0(), DAT_01013ea4) &&
                IsApproximatelyEqual(record->first.FUN_0084d030(), plane.FUN_0084d030(), DAT_011c7a7c.Setting_Float_00403e20()))
            {
                void* type = base->GetType();
                if (type == record->type)
                {
                    if (!apWaterRef->IsSpecial() &&
                        !IsApproximatelyEqual(record->first.FUN_0084d030(), plane.FUN_0084d030(), DAT_01013ea4))
                    {
                        ::NiPoint3 location = apWaterRef->GetNode()->NiAVObject_GetWorldTranslate();
                        location.z = (float)record->first.FUN_0084d030();
                        apWaterRef->GetNode()->NiAVObject_SetTranslate(location);
                        apWaterRef->TESObjectREFR_SetLocationOnReference(location);
                        Update update(0.0f, 0, 0);
                        apWaterRef->GetNode()->UpdateNode(&update);
                        if (apWaterRef->FUN_008d6f30())
                            apWaterRef->FUN_008d6f30()->TESObjectCELL_SetWaterHeight(location.z);
                        Warning_005b5e40(DAT_01023130, apWaterRef->GetNode()->FUN_00413f40()->FUN_0043b1b0(),
                                     plane.FUN_0084d030(), (double)location.z);
                    }
                    found = true;
                    TESWaterSystem_UpdateShader(record, apWaterRef);
                    record->objects.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(&apWaterRef);
                }
            }
            else if (plane.FUN_0084d030() > record->first.FUN_0084d030())
            {
                beforeB = pos2;
                break;
            }
        }
        pos2 = next2;
    }
    if (!found)
    {
        Record* added = new Record;
        added->first = plane;
        added->second = reverse4;
        added->type = base->GetType();
        TESWaterSystem_UpdateShader(added, apWaterRef);
        added->objects.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(&apWaterRef);
        if (beforeB)
            records.NiTPointerListBase_InsertBefore_0(beforeB, &added);
        else
            records.NiTPointerListBase_NiTPointerAllocator_unsigned_int_BSMultiBoundRoom_AddTail(&added);
        if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() &&
            IsApproximatelyEqual(DAT_011dea10->FUN_004fd3e0()->FUN_0045cd80(), added->first.FUN_0084d030(),
                                 DAT_01013ea4))
            added->active = true;
    }
    TESWaterSystem_EnableWaterSystem();
    TESWaterSystem_ResetStencilBitRefs();
    return true;
}
}

namespace fnv_004e4c80 {
struct Node61;
struct Reference61;
struct Form61;
struct Vec61
{
    float x, y, z;
    Vec61(float, float, float);
    void Unitize_004a0c10();
};
struct Plane61
{
    float x, y, z, w;
    Plane61(const Vec61&, const Vec61&);
};
struct Matrix61
{
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    Vec61 FUN_004b4500(const Vec61&);
};
struct Update61
{
    float time;
    int unk04, unk08;
    Update61(float, int, int);
};
struct Shader61
{
    static void* operator new(unsigned int);
    static void operator delete(void*, unsigned int);
    Shader61();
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
    unsigned char unk060, enabled, extra, unk063;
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
};
struct Material61
{
    static void* operator new(unsigned int);
    static void operator delete(void*, unsigned int);
    Material61();
    void NiStencilProperty_SetDrawMode(int);
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
struct Node61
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
    virtual void Attach(Node61*, int);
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
    static void* operator new(unsigned int);
    static void operator delete(void*, unsigned int);
    Node61();
    void NiAVObject_RemoveProperty(void*);
    void NiAVObject_AttachProperty(void*);
    void UpdateProperties();
    void NiAVObject_Update(const Update61&);
};
struct Reference61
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
    virtual void Attach(Node61*, int);
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    Reference61();
    void FUN_00484490();
    void TESObjectREFR_SetObjectReference(void*);
    Form61* BGSSaveFormBuffer_GetForm();
};
struct Form61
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
    virtual unsigned int Kind();
};
struct ReferenceList61
{
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(Reference61* const&);
};
struct Water61
{
    unsigned int kind;
    Plane61 plane;
    int unk14, unk18, unk1c, unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    bool enabled;
    unsigned char unk61, unk62, unk63;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    Water61();
};
struct Cell61
{
    void* GetPlaceableLODWater();
};
struct World61
{
    World61* FUN_004fd3e0();
    bool IsFlagSet();
    Cell61* GetLODWaterType();
    float FUN_0045cd80();
};
struct Toggle61
{
    bool* FUN_00408d60();
};
extern World61* DAT_011dea10;
extern Matrix61 DAT_011a9448;
extern unsigned int DAT_011c7a4c;
extern Toggle61 DAT_011c7c00;
void* NiShadeProperty_GetType();
void* NiStencilProperty_GetType();
void FUN_00b57e30(Node61*, int, int);
struct Main61
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    Water61* water;
    void TESWaterSystem_EnableWaterSystem();
    Reference61* CreateWaterReference(Node61*, World61*, Node61*, Node61*, bool);
};
// @fnv 0x004e4c80
// pdb: TESWaterSystem::AddLODWater | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apLODWater, apWorldSpace, apWaterLODRoot, apBound, abLODWaterHeight
// pdb locals: pos, pwaterRef, pfadenode, pstencilprop, rot, pnode, pwaterProp, foo, reflectplane, pwater, n1, pnewgroup
Reference61* Main61::CreateWaterReference(Node61* geometry, World61* world, Node61* parent, Node61* intermediate,
                                          bool extra)
{
    if (!DAT_011dea10->FUN_004fd3e0()->IsFlagSet() && !world->IsFlagSet())
    {
        Reference61* reference2 = new Reference61;
        reference2->FUN_00484490();
        Shader61* shader82 = new Shader61;
        shader82->enabled = 1;
        if (extra)
            shader82->extra = 1;
        geometry->NiAVObject_RemoveProperty(NiShadeProperty_GetType());
        geometry->NiAVObject_AttachProperty(shader82);
        geometry->UpdateProperties();
        FUN_00b57e30(geometry, 0, 0);
        Material61* material11 = new Material61;
        material11->NiStencilProperty_SetDrawMode(3);
        geometry->NiAVObject_RemoveProperty(NiStencilProperty_GetType());
        geometry->NiAVObject_AttachProperty(material11);
        reference2->TESObjectREFR_SetObjectReference(world->GetLODWaterType()->GetPlaceableLODWater());
        Node61* node15 = new Node61;
        Node61* attachment2 = node15;
        if (intermediate)
        {
            attachment2 = intermediate;
            node15->Attach(attachment2, 1);
            attachment2->Attach(geometry, 1);
        }
        else
            node15->Attach(geometry, 1);
        reference2->Attach(node15, 1);
        Update61 update5(0.0f, 0, 0);
        geometry->NiAVObject_Update(update5);
        node15->NiAVObject_Update(update5);
        attachment2->NiAVObject_Update(update5);
        Vec61 position4(0.0f, 0.0f, world->FUN_0045cd80());
        Matrix61 rotation14 = DAT_011a9448;
        if (water)
        {
            ((ReferenceList61*)&water->unk24)->NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(reference2);
            DAT_011c7a4c++;
        }
        else
        {
            Water61* created43 = new Water61;
            Vec61 normal3(0.0f, 0.0f, 1.0f);
            normal3 = rotation14.FUN_004b4500(normal3);
            normal3.Unitize_004a0c10();
            Plane61 plane2(normal3, position4);
            created43->plane = plane2;
            Form61* form15 = reference2->BGSSaveFormBuffer_GetForm();
            created43->kind = form15->Kind();
            ((ReferenceList61*)&created43->unk24)->NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(reference2);
            if (!*DAT_011c7c00.FUN_00408d60())
                created43->enabled = 1;
            water = created43;
        }
        parent->Attach(node15, 1);
        TESWaterSystem_EnableWaterSystem();
        return reference2;
    }
    return 0;
}
}  // namespace fnv_004e4c80

extern Setting g_011c7adc;

struct WaterPtrList
{
    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
    void* GetHeadPos() const;
    void* DereferenceIfNotNull(void*) const;
    void*& AddEight(void*) const;
    void* RemovePos(void*&);
    unsigned int FUN_0044ddc0() const;
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() const;
    ~WaterPtrList();
};

struct PlaneEquation
{
    float nx, ny, nz, c;
    ~PlaneEquation();
    const NiPoint3& GetPlaneNormal() const;
    float FUN_0084d030() const;
};

struct WaterGroup
{
    TESWaterForm* m_pOwningWater;
    PlaneEquation m_kWaterPlane;
    PlaneEquation m_kSecondaryPlane;
    WaterPtrList m_kWaterReferences;
};

template <int N> struct WaterNodePtr
{
    void* m_pObject;
    WaterNodePtr& operator=(void*);
};

struct WaterShaderProp
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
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
    WaterNodePtr<2> unk138;
    WaterNodePtr<0> unk13c;
    WaterNodePtr<1> unk140;
    WaterNodePtr<3> unk144;
};

struct WaterGeom
{
    void* GetProperty(unsigned int);
};

struct WaterRotation
{
    NiPoint3 FUN_004b4500(const NiPoint3*) const;
};

class WaterSystem5370
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    WaterPtrList m_kWaterZoneList;
    WaterGeom* TESWaterSystem_GetWaterGeometry(TESObjectREFR*);
    void TESWaterSystem_DisableWaterSystem(int, int);
    void TESWaterSystem_ResetStencilBitRefs();
    bool RemoveWaterRef(TESObjectREFR* apRef, const NiPoint3* apPos, const WaterRotation* apRot);
};

// @fnv 0x004e5370
// pdb: TESWaterSystem::RemovePlaceableWater | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apWaterRef, arPosition, arRotation
// pdb locals: next, n, iter, p, reflplane, pgroup, nextWater, iterWater, pwaterRef, pobj, pprop, pkWaterProp
bool WaterSystem5370::RemoveWaterRef(TESObjectREFR* apRef, const NiPoint3* apPos, const WaterRotation* apRot)
{
    if (DAT_01189624 && *g_011c7adc.Bool())
    {
        NiPoint3 kNormal2(0.0f, 0.0f, 1.0f);
        NiPoint3 kPoint3 = NiPoint3::ZERO;
        kNormal2 = apRot->FUN_004b4500(&kNormal2);
        kNormal2.ComputeMagnitude();
        kPoint3 = *apPos;
        NiPlane m_kFogPlane(kNormal2, kPoint3);
        void* pos5 = m_kWaterZoneList.GetHeadPos();
        void* nextPos5 = 0;
        while (pos5)
        {
            nextPos5 = m_kWaterZoneList.DereferenceIfNotNull(pos5);
            if (pos5)
            {
                WaterGroup* pGroup = (WaterGroup*)m_kWaterZoneList.AddEight(pos5);
                if (AreVectorsEqual(pGroup->m_kWaterPlane.GetPlaneNormal(), m_kFogPlane.GetPlaneNormal(), 0.01f) &&
                    IsApproximatelyEqual(pGroup->m_kWaterPlane.FUN_0084d030(), m_kFogPlane.FUN_0084d030(), 0.01f))
                {
                    void* refPos5 = pGroup->m_kWaterReferences.GetHeadPos();
                    void* nextRefPos6 = 0;
                    while (refPos5)
                    {
                        nextRefPos6 = pGroup->m_kWaterReferences.DereferenceIfNotNull(refPos5);
                        if (refPos5)
                        {
                            TESObjectREFR* pRefB = (TESObjectREFR*)pGroup->m_kWaterReferences.AddEight(refPos5);
                            if (pRefB == apRef)
                            {
                                pGroup->m_kWaterReferences.RemovePos(refPos5);
                                WaterGeom* aPGeom = TESWaterSystem_GetWaterGeometry(pRefB);
                                if (aPGeom)
                                {
                                    void* pPropTmp = aPGeom->GetProperty(3);
                                    WaterShaderProp* pRawProp = (WaterShaderProp*)pPropTmp;
                                    pRawProp->unk13c = 0;
                                    pRawProp->unk140 = 0;
                                    pRawProp->unk138 = 0;
                                    pRawProp->unk144 = 0;
                                }
                                if (!pGroup->m_kWaterReferences.FUN_0044ddc0())
                                {
                                    m_kWaterZoneList.RemovePos(pos5);
                                    delete pGroup;
                                    pGroup = 0;
                                }
                                if (m_kWaterZoneList.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
                                {
                                    TESWaterSystem_DisableWaterSystem(1, 0);
                                }
                                TESWaterSystem_ResetStencilBitRefs();
                                return true;
                            }
                            refPos5 = nextRefPos6;
                        }
                    }
                }
            }
            pos5 = nextPos5;
        }
    }
    return false;
}

struct Texture58a0;
struct TextureManager58a0
{
    void ReleaseTexture(Texture58a0* apTexToReturn);
};
TextureManager58a0* __stdcall GetTextureManager58a0();

struct TexPtr58a0
{
    Texture58a0* m_pObject;
    operator Texture58a0*() const;
    TexPtr58a0& operator=(Texture58a0* p);
};
struct NodePtr58a0
{
    NiAV5140* m_pObject;
    operator NiAV5140*() const;
};

struct Shader58a0
{
    int FUN_008d8520();
};
struct Geom58a0
{
    Shader58a0* CombatController_GetTarget();
};

struct Owner58a0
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
    List5140 kList;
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
    TexPtr58a0 spTexture;
    NodePtr58a0 m_pController;
};

struct Cls58a0 : Cls5140
{
    void ClearTextureAndShaderTextures(Owner58a0* apOwner, int aiUnused1, int aiUnused2);
};

// Releases the owner's texture, clears the texture pointer, and clears the texture on shader properties of nodes in its list and its node pointer.
// @fnv 0x004e58a0
// pdb: TESWaterSystem::ClearReflectionTexturePointers | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apGroup, abRemovingGroup, abRecurse
// pdb locals: nextWater, iterWater, pwaterRef, pobj, pshader, pgeom, pprop, pkWaterProp, pkWadingWaterProp
void Cls58a0::ClearTextureAndShaderTextures(Owner58a0* apOwner, int aiUnused1, int aiUnused2)
{
    if (apOwner)
    {
        if (apOwner->spTexture)
        {
            GetTextureManager58a0()->ReleaseTexture(apOwner->spTexture);
            apOwner->spTexture = 0;
        }
        void* pos2 = apOwner->kList.GetHeadPos();
        void* next2 = 0;
        while (pos2)
        {
            next2 = apOwner->kList.GetNextPos(pos2);
            Ref5140* ref = apOwner->kList.GetAt(pos2);
            if (ref && ref->GetBase())
            {
                NiAV5140* nodeB = TESWaterSystem_GetWaterGeometry(ref);
                if (nodeB)
                {
                    Shader58a0* shader7;
                    Geom58a0* pGeom = (Geom58a0*)nodeB;
                    shader7 = pGeom->CombatController_GetTarget();
                    if (shader7 && shader7->FUN_008d8520() == 0xd)
                    {
                        Prop5140* prop9 = nodeB->GetProperty(3);
                        Prop5140* shadeProp9 = prop9;
                        shadeProp9->spTex = 0;
                    }
                }
            }
            pos2 = next2;
        }
        if (apOwner->m_pController)
        {
            Prop5140* prop_ = ((NiAV5140*)apOwner->m_pController)->GetProperty(3);
            Prop5140* shadeProp4 = prop_;
            shadeProp4->spTex = 0;
        }
    }
}

struct Node5c80
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* GetData();
};
struct Object5c80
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
    virtual bool IsSpecial();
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
    virtual Node5c80* GetNode();
    int FUN_008d6f30();
    bool TESForm_GetDestructible();
    bool TESObjectREFR_GetLoadedDataFlag(int);
};
struct List5c80
{
    int unk00, unk04, unk08;
    void* Modelloader_GetReferencedThis();
    void* DereferenceIfNotNull(void*);
    Object5c80** AddEight(void*);
    int FUN_0049c680(Object5c80**, int);
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(Object5c80**);
};
struct Entry5c80
{
    int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c;
    List5c80 first;
    List5c80 second;
};
void __cdecl TESObjectREFR_RemoveMasterParticleAddonNodes(void*);
struct Target5c80
{
    Entry5c80* FUN_004e59f0(void*, Object5c80*, float);
    void TESWaterSystem_AddTESObjectToWaterGroup(void*, Object5c80*, float);
};
// @fnv 0x004e5c80
// src: XBOX_RETAIL_PDB 0x004e5c80
// pdb: TESWaterSystem::AddTESObjectToWaterGroup | TESWater.obj | retail, call graph (shared callers), high
// pdb params: apWaterRef, apObjectRef, afWaterHeight
// pdb locals: bFound, nextobj, iterobj, pwatergroup, pobjref
void Target5c80::TESWaterSystem_AddTESObjectToWaterGroup(void* apWaterRef, Object5c80* apObjectRef, float afWaterHeight)
{
    if (!apWaterRef && !apObjectRef->FUN_008d6f30())
        return;
    void* found;
    Entry5c80* current = FUN_004e59f0(apWaterRef, apObjectRef, afWaterHeight);
    if (!current)
        return;
    found = current->first.Modelloader_GetReferencedThis();
    void* next = 0;
    bool entry = false;
    while (found && !entry)
    {
        next = current->first.DereferenceIfNotNull(found);
        if (found)
        {
            Object5c80* value = *current->first.AddEight(found);
            if (value == apObjectRef)
                entry = true;
            found = next;
        }
    }
    if (entry)
        return;
    else
    {
        if (apObjectRef->IsSpecial())
        {
            if (!current->second.FUN_0049c680(&apObjectRef, 0))
                current->second.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(&apObjectRef);
        }
        else
            current->first.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(&apObjectRef);
        if (apObjectRef->TESForm_GetDestructible() && apObjectRef->GetNode() && apObjectRef->TESObjectREFR_GetLoadedDataFlag(2))
        {
            TESObjectREFR_RemoveMasterParticleAddonNodes(apObjectRef->GetNode()->GetData());
        }
    }
}

namespace fnv_004e6620 {
struct ClearPtr
{
    void* get() const;
    ClearPtr& FUN_0066b0d0(void*);
    void* value;
};
struct WaterProperty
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
    ClearPtr texture138, texture13c, texture140, texture144;
    __forceinline void Clear()
    {
        texture13c.FUN_0066b0d0(0);
        texture140.FUN_0066b0d0(0);
        texture138.FUN_0066b0d0(0);
        texture144.FUN_0066b0d0(0);
    }
};
struct GeometryFUN_004030b0
{
    int FUN_008d8520();
};
struct WaterGeometry
{
    WaterProperty* Property(int);
    GeometryFUN_004030b0* CombatController_GetTarget();
};
struct WaterList
{
    void* Head() const;
    void* Next(void*) const;
    void*& Item(void*) const;
    int head, tail, count;
};
struct WaterGroup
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
    WaterList objects;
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
    ClearPtr geometry;
};
struct TexturePool
{
    void BSTextureManager_ReturnRenderedTexture(void*);
};
TexturePool* __stdcall BSShaderManager_GetTextureManager();
struct WaterService
{
    void AssignMember238(int);
    void WaterShader_SetWaterShaderReflectionTexture(int);
    void SetParam(int);
    void WaterShader_SetWaterShaderNoiseMap(int);
};
struct OtherService
{
    void ImageSpaceEffectWaterFFT_FreeUpTextureMemory();
    void Object_DoNothing();
};
extern unsigned char DAT_01189624, DAT_011ad86e;
extern int DAT_011c7a68;
extern ClearPtr DAT_011c7b68, DAT_011c7b64;

struct WaterCleanup
{
    int unk000, unk004;
    ClearPtr texture08;
    int unk00c;
    ClearPtr texture10, texture14, texture18;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    WaterList groups;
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
    BSSoundHandle sound;
    WaterGeometry* TESWaterSystem_GetWaterGeometry(void*);
    void TESWaterSystem_DisplayWater(int, int, int);
    bool TESWaterSystem_DisableWaterSystem(bool release, bool keep);
};
// Clears water textures and geometry properties, releases pooled textures and services, and optionally resets the water system.
// @fnv 0x004e6620
// src: XBOX_DEBUG_PDB 0x004e6620
// pdb: TESWaterSystem::DisableWaterSystem | TESWater.obj | debug, call graph (shared callers), high
// pdb params: abFreeMemory, abFinal
// pdb locals: next, iter, pgroup, waternext, wateriter, pkWadingWaterProp, pprop, pref, pobj, pshader, pgeom, pkWaterProp
bool WaterCleanup::TESWaterSystem_DisableWaterSystem(bool release, bool keep)
{
    DAT_01189624 = 0;
    DAT_011ad86e = 0;
    if (release)
    {
        void* pos2 = groups.Head();
        void* next2 = 0;
        while (pos2)
        {
            next2 = groups.Next(pos2);
            if (pos2)
            {
                WaterGroup* group;
                group = (WaterGroup*)groups.Item(pos2);
                if (group->geometry.get())
                {
                    WaterProperty* n;
                    n = ((WaterGeometry*)group->geometry.get())->Property(3);
                    {
                        WaterProperty* clearFirst5 = n;
                        clearFirst5->texture13c.FUN_0066b0d0(0);
                        clearFirst5->texture140.FUN_0066b0d0(0);
                        clearFirst5->texture138.FUN_0066b0d0(0);
                        clearFirst5->texture144.FUN_0066b0d0(0);
                    }
                }
                void* child = group->objects.Head();
                void* childNext9 = 0;
                while (child)
                {
                    childNext9 = group->objects.Next(child);
                    if (child)
                    {
                        void* geomAlias2 = group->objects.Item(child);
                        if (geomAlias2)
                        {
                            WaterGeometry* kRef;
                            kRef = TESWaterSystem_GetWaterGeometry(geomAlias2);
                            if (kRef)
                            {
                                WaterGeometry* s;
                                s = kRef;
                                GeometryFUN_004030b0* geom9;
                                geom9 = s->CombatController_GetTarget();
                                if (geom9 && geom9->FUN_008d8520() == 13)
                                {
                                    WaterProperty* j;
                                    j = kRef->Property(3);
                                    WaterProperty* kClearSecond = j;
                                    kClearSecond->texture13c.FUN_0066b0d0(0);
                                    kClearSecond->texture140.FUN_0066b0d0(0);
                                    kClearSecond->texture138.FUN_0066b0d0(0);
                                    kClearSecond->texture144.FUN_0066b0d0(0);
                                }
                            }
                        }
                    }
                    child = childNext9;
                }
            }
            pos2 = next2;
        }
        if (texture08.get())
            BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(texture08.get());
        if (texture10.get())
            BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(texture10.get());
        if (texture14.get())
            BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(texture14.get());
        if (DAT_011c7b68.get())
            BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(DAT_011c7b68.get());
        texture08.FUN_0066b0d0(0);
        texture10.FUN_0066b0d0(0);
        texture14.FUN_0066b0d0(0);
        texture18.FUN_0066b0d0(0);
        DAT_011c7b68.FUN_0066b0d0(0);
        if (DAT_011c7b64.get())
            BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(DAT_011c7b64.get());
        DAT_011c7b64.FUN_0066b0d0(0);
        if (((WaterService*)WaterShader_GetInstance()))
        {
            ((WaterService*)WaterShader_GetInstance())->AssignMember238(0);
            ((WaterService*)WaterShader_GetInstance())->WaterShader_SetWaterShaderReflectionTexture(0);
            ((WaterService*)WaterShader_GetInstance())->SetParam(0);
        }
        if (((OtherService*)ImageSpaceEffectWaterFFT_GetInstance()))
            ((OtherService*)ImageSpaceEffectWaterFFT_GetInstance())->ImageSpaceEffectWaterFFT_FreeUpTextureMemory();
        if (((OtherService*)ImageSpaceEffectWaterDisplacement_GetInstance()))
            ((OtherService*)ImageSpaceEffectWaterDisplacement_GetInstance())->Object_DoNothing();
        if (sound.IsValid())
            sound.Clear();
        if (((WaterService*)WaterShader_GetInstance()))
            ((WaterService*)WaterShader_GetInstance())->WaterShader_SetWaterShaderNoiseMap(0);
    }
    DAT_011c7a68 = 0;
    if (!keep)
        TESWaterSystem_DisplayWater(0, 0, 0);
    return true;
}
}  // namespace fnv_004e6620

float BSMAX_00404010(float, float);
struct WaterCell098
{
    bool FUN_004518e0() const;
    bool IsInterior();
    float TESObjectCELL_GetWaterHeight();
    bool FUN_00550200(const NiPoint3*);
};
struct DebugNode098
{
    void NiAVObject_SetTranslate(const NiPoint3*);
};
DebugNode098* CreateOctahedron(float, const NiColorA*, bool);
DebugNode098* MakeLine(const NiPoint3*, const NiColorA*, const NiPoint3*, const NiColorA*, bool);
struct SoundData098
{
    unsigned int flags0, flags;
    unsigned int frequency, unk0c, unk10, unk14, unk18, unk1c, unk20;
};
struct Sound098
{
    SoundData098 CopyBig();
    unsigned int GetHavokWorldObjectCountInSceneGraph_0084e3a0();
};
struct WaterForm098
{
    Sound098* FUN_00407840();
};
struct CellWater098
{
    WaterForm098* Actor_GetRadiationLevel();
};
struct Player098 : PlayerCharacter
{
    WaterCell098* PlayerCharacter_GetWaterCell(float);
    NiPoint3* FUN_00436aa0();
    CellWater098* FUN_008d6f30();
};
struct World098
{
    WaterCell098* GetCellFromWorldCoord();
};
struct TES098
{
    WaterCell098* FUN_00457070();
    World098* FUN_004fd3e0(const NiPoint3*);
    bool GetLandHeightAt(const NiPoint3*, float*);
    void FUN_00458e20(DebugNode098*, float);
};
struct Audio098
{
    BSSoundHandle GetSoundHandleByFormID_00ad73b0(unsigned int, unsigned int);
};
Audio098* BSAudio_QInstance();
struct WaterSound098
{
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30, unk34,
        unk38, unk3c, unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68, unk6c, unk70, unk74,
        unk78, unk7c, unk80, unk84, unk88;
    BSSoundHandle handle;
    unsigned int GetIntValue();
    unsigned int GetGameSettingInt();
    double Water_fNearWaterIndoorTolerance_Get();
    double Water_fNearWaterOutdoorTolerance_Get();
    void UpdateWaterSound();
};
extern unsigned char DAT_011c7a64;
extern unsigned char DAT_011c7cfc;
unsigned int GetFlagMask(unsigned int);
extern float DAT_01015f5c;
// @fnv 0x004e6a80
void WaterSound098::UpdateWaterSound()
{
    WaterCell098* cell;
    if (g_thePlayer)
        cell = ((Player098*)g_thePlayer)->PlayerCharacter_GetWaterCell((float)GetIntValue());
    else
        cell = ((TES098*)DAT_011dea10)->FUN_00457070();
    if (cell && cell->FUN_004518e0())
    {
        float center = cell->TESObjectCELL_GetWaterHeight();
        WaterSoundVector2 amount = *(WaterSoundVector2*)&DAT_011f4980;
        float height;
        if (cell->IsInterior())
        {
            double pos = Water_fNearWaterIndoorTolerance_Get();
            NiPoint3 range = *(((Player098*)g_thePlayer)->FUN_00436aa0());
            if (TESWaterSystem_GetPlayerUnderwater())
                height = 0.0f;
            else if (std::abs(center - range.z) < pos)
                height = (pos - std::abs(center - range.z)) / pos;
            else
                height = 0.0f;
        }
        else
        {
            float step = (float)GetGameSettingInt();
            float count = (float)GetIntValue();
            double point = Water_fNearWaterOutdoorTolerance_Get();
            unsigned int current = 0;
            float range = 0.0f;
            float x;
            int y = 0;
            int pos = 0;
            x = 2.0 * count / (step - 1.0);
            NiPoint3 samples = NiPoint3::ZERO;
            NiPoint3 distance = *(((Player098*)g_thePlayer)->FUN_00436aa0());
            WaterCell098* terrain = 0;
            for (y = 0; y < step; y++)
            {
                for (pos = 0; pos < step; pos++)
                {
                    samples = *(((Player098*)g_thePlayer)->FUN_00436aa0());
                    range = 0.0f;
                    samples.x += -1.0 * count + y * x;
                    samples.y += -1.0 * count + pos * x;
                    if (!terrain || !terrain->FUN_00550200(&NiPoint3(samples.x, samples.y, 0.0f)))
                        terrain = ((TES098*)DAT_011dea10)
                                      ->FUN_004fd3e0(&NiPoint3(samples.x, samples.y, 0.0f))
                                      ->GetCellFromWorldCoord();
                    float water = terrain ? terrain->TESObjectCELL_GetWaterHeight() : DAT_01015f5c;
                    if (((TES098*)DAT_011dea10)->GetLandHeightAt(&samples, &range) && range < water)
                    {
                        current++;
                        amount.x += samples.x;
                        amount.y += samples.y;
                        if (DAT_011c7a64)
                        {
                            DebugNode098* node = CreateOctahedron(10.0f, &NiColorA(0, 1, 0, 0), true);
                            node->NiAVObject_SetTranslate(
                                &NiPoint3(samples.x, samples.y, BSMAX_00404010(cell->TESObjectCELL_GetWaterHeight(), range) + 10.0));
                            ((TES098*)DAT_011dea10)->FUN_00458e20(node, 10.0f);
                        }
                    }
                    else if (DAT_011c7a64)
                    {
                        DebugNode098* node = CreateOctahedron(10.0f, &NiColorA(0, 0, 1, 0), true);
                        node->NiAVObject_SetTranslate(
                            &NiPoint3(samples.x, samples.y, BSMAX_00404010(cell->TESObjectCELL_GetWaterHeight(), range) + 10.0));
                        ((TES098*)DAT_011dea10)->FUN_00458e20(node, 10.0f);
                    }
                }
            }
            amount.DivideBy((float)current);
            amount.x -= ((Player098*)g_thePlayer)->FUN_00436aa0()->x;
            amount.y -= ((Player098*)g_thePlayer)->FUN_00436aa0()->y;
            height = 2.0 * current / (step * step);
            if (TESWaterSystem_GetPlayerUnderwater())
                height = 0.0f;
            else if (std::abs(center - distance.z) < point)
                height *= (float)((point - std::abs(center - distance.z)) / point);
            else
                height = 0.0f;
        }
        if (height > 1.0)
            height = 1.0f;
        amount.NormalizeXY();
        amount = amount * (float)((1.0 - height) * GetIntValue());
        amount.x += ((Player098*)g_thePlayer)->FUN_00436aa0()->x;
        amount.y += ((Player098*)g_thePlayer)->FUN_00436aa0()->y;
        if (handle.IsValid())
        {
            if (DAT_011c7a64)
            {
                NiPoint3 line = *((const TESObjectREFR*)g_thePlayer)->GetPos();
                line.z += 10.0;
                NiPoint3 node(amount.x, amount.y, line.z);
                DebugNode098* point = CreateOctahedron(10.0f, &NiColorA(1, 0, 0, 0), true);
                point->NiAVObject_SetTranslate(&node);
                ((TES098*)DAT_011dea10)->FUN_00458e20(point, 10.0f);
                DebugNode098* range = MakeLine(&line, &NiColorA(1, 1, 0, 0), &node, &NiColorA(1, 1, 0, 0), true);
                ((TES098*)DAT_011dea10)->FUN_00458e20(range, 10.0f);
            }
            handle.SetPosition(amount.x, amount.y, cell->TESObjectCELL_GetWaterHeight());
            if (handle.IsPlaying() && height <= 0.0)
            {
                DAT_011c7cfc = 0;
                handle.Stop();
                handle.Clear();
            }
            else if (!handle.IsPlaying() && height > 0.0)
            {
                DAT_011c7cfc = 1;
                handle.Play(true);
            }
        }
        else if (height > 0.0 && g_thePlayer && ((Player098*)g_thePlayer)->FUN_008d6f30() &&
                 ((Player098*)g_thePlayer)->FUN_008d6f30()->Actor_GetRadiationLevel() &&
                 ((Player098*)g_thePlayer)->FUN_008d6f30()->Actor_GetRadiationLevel()->FUN_00407840())
        {
            unsigned int sound;
            Sound098* flags = ((Player098*)g_thePlayer)->FUN_008d6f30()->Actor_GetRadiationLevel()->FUN_00407840();
            sound = GetFlagMask(flags->CopyBig().flags);
            sound |= (flags->CopyBig().flags & 0x40) ? 0x8000001 : 2;
            handle = BSAudio_QInstance()->GetSoundHandleByFormID_00ad73b0(
                ((Player098*)g_thePlayer)->FUN_008d6f30()->Actor_GetRadiationLevel()->FUN_00407840()->GetHavokWorldObjectCountInSceneGraph_0084e3a0(), sound);
        }
    }
    else if (DAT_011c7cfc && handle.IsValid())
    {
        DAT_011c7cfc = 0;
        handle.Stop();
    }
    DAT_011c7a64 = 0;
}


struct SpRef4e8
{
    void* m_pObject;
    SpRef4e8& FUN_006e5cc0(const SpRef4e8& kOther);
    SpRef4e8& FUN_0066b0d0(void* pkObject);
};

class FUN_00b6abb0 : public NiMemObject
{
  public:
    char pad000[0x60];
    unsigned char b60;
    char pad061[0x6c - 0x61];
    float f6c;
    float f70;
    char pad074[0x84 - 0x74];
    unsigned int ui84;
    char pad088[0x138 - 0x88];
    SpRef4e8 sp138;
    SpRef4e8 sp13c;
    char pad140[4];
    SpRef4e8 sp144;
    SpRef4e8 sp148;
    char pad14c[4];

    FUN_00b6abb0();
    // NiMemObject's operator delete (0x00aa1460) takes the size; the shared header also declares a one-argument form.
    static void operator delete(void*, unsigned int);
};

struct Prop4e8
{
    void WaterShaderProperty_Copy(FUN_00b6abb0* pDest);
};

// 0x004030b0 returns geometry +0xC0 (its shader); 0x008d8520 reads shader +0x68, not the 12-byte Type name record.
struct WaterShaderInfo
{
    unsigned int FUN_008d8520();
};

struct Geom4e8
{
    WaterShaderInfo* CombatController_GetTarget();
    Prop4e8* FUN_00a59d30(unsigned int uiType);
};

struct Node4e8
{
    void NiAVObject_SetTranslate(const NiPoint3* pkPos);
    void NiAVObject_AttachProperty(FUN_00b6abb0* pkProperty);
};


struct Player4e8
{
    const NiPoint3* FUN_00436aa0();
};
extern Player4e8* DAT_011dea3c;

struct TES4e8
{
    unsigned int FUN_005f36f0();
};

struct Texture4e8
{
    void* BSRenderedTexture_GetTexture(int iValue);
};

struct Name4e8
{
    Texture4e8* Modelloader_GetReferencedThis();
};
extern Name4e8 DAT_011c7b64;
extern SpRef4e8 DAT_011c7b68;

struct WaterBase4e8
{
    char pad00[0x30];
    SpRef4e8 sp30;
};

struct Item4e8
{
    void** NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetHead();
};

struct Water4e8
{
    WaterBase4e8* pkBase;
    char pad04[0x20];
    Item4e8 kItem;
    char pad28[0x54 - 0x28];
    SpRef4e8 sp54;
    char pad58[4];
    unsigned char b5c;
    char pad5d[0xac - 0x5d];
    unsigned int uiac;
};

::NiNode* __cdecl TESWaterSystem_GetWaterRoot();
void __cdecl FUN_00b57e30(Node4e8* apObject, int abFaceGenModel, int abSkipPreCache);

struct FUN_004e8160_shell
{
    char pad00[0x98];
    float f98;

    void* TESWaterSystem_CreateQuadData(float meshSize, int textureSize, int tile, unsigned char bNormals, unsigned char bColors);
    Node4e8* CreateRenderedTexture(void* pkGeometry);
    Geom4e8* TESWaterSystem_GetWaterGeometry(void* apWaterRef);
    Node4e8* CreateWaterShaderNode(Water4e8* pkWater, int iUnused, float fSize);
};

// @fnv 0x004e8160
// pdb: TESWaterSystem::CreateWadingWaterGeometry | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apGroup, pParentNode, fMeshSize
// pdb locals: pwaterref, data, pkWadingWaterProp, tmp, pgeom, pobj, pshader, pprop, pkWaterProp
Node4e8* FUN_004e8160_shell::CreateWaterShaderNode(Water4e8* pkWater, int iUnused, float fSize)
{
    void* pkMGeometry = TESWaterSystem_CreateQuadData(fSize, 0x200, 1, 1, 1);
    Node4e8* pkANode = CreateRenderedTexture(pkMGeometry);
    NiPoint3 kPos(0.0f, 0.0f, 0.0f);
    if (DAT_011dea3c)
        pkANode->NiAVObject_SetTranslate(DAT_011dea3c->FUN_00436aa0());
    else
        pkANode->NiAVObject_SetTranslate(&kPos);
    TESWaterSystem_GetWaterRoot()->AttachChildInAvailableSlot(reinterpret_cast<::NiAVObject*>(pkANode), true);
    FUN_00b6abb0* pkShader = new FUN_00b6abb0;
    pkANode->NiAVObject_AttachProperty(pkShader);
    FUN_00b57e30(pkANode, 0, 0);
    pkShader->f70 = 1.0f;
    void* pkRef = *pkWater->kItem.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetHead();
    if (pkRef)
    {
        Geom4e8* pkGeom = TESWaterSystem_GetWaterGeometry(pkRef);
        if (pkGeom)
        {
            Geom4e8* pkFTemp = pkGeom;
            WaterShaderInfo* pkType = pkFTemp->CombatController_GetTarget();
            if (pkType && pkType->FUN_008d8520() == 0xd)
            {
                Prop4e8* pkProp = pkGeom->FUN_00a59d30(3);
                Prop4e8* pkProp2 = pkProp;
                pkProp2->WaterShaderProperty_Copy(pkShader);
            }
        }
    }
    if (((TES4e8*)DAT_011dea10)->FUN_005f36f0())
        pkShader->sp13c.FUN_006e5cc0(pkWater->sp54);
    else if (pkWater->b5c)
        pkShader->sp13c.FUN_006e5cc0((SpRef4e8&)DAT_011c7ad4);
    else
        pkShader->sp13c.FUN_006e5cc0((SpRef4e8&)DAT_011c7c2c);
    pkShader->sp144.FUN_006e5cc0(DAT_011c7b68);
    pkShader->sp138.FUN_006e5cc0(pkWater->pkBase->sp30);
    pkShader->sp148.FUN_0066b0d0(DAT_011c7b64.Modelloader_GetReferencedThis()->BSRenderedTexture_GetTexture(0));
    pkShader->b60 = 1;
    pkShader->f6c = 1.0f;
    pkShader->ui84 = pkWater->uiac;
    f98 = 0.0f;
    return pkANode;
}

namespace fnv_004e8510 {
struct Point2W
{
    float x, y;
    Point2W();
    Point2W(float, float);
    Point2W operator-(const Point2W&) const;
    float Length() const;
    Point2W& operator+=(const Point2W&);
    Point2W& operator-=(const Point2W&);
};
struct FloatSettingW
{
    float* Float();
};
struct BoolSettingW
{
    bool* Bool();
};
struct UpdateW
{
    float time;
    bool a, b, c, d, e;
    UpdateW(float, bool, bool);
};
struct NodeW
{
    void SetPosition(const NiPoint3&);
    void Update(UpdateW&);
};
struct PtrW
{
    NodeW* Get() const;
    PtrW& operator=(NodeW*);
};
struct PlaneW
{
    float x, y, z, w;
    float Height() const;
};
struct GroupW
{
    int unk00;
    PlaneW plane;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    PtrW node;
};
struct ListW
{
    void* Head() const;
    void* Next(void*) const;
    GroupW*& At(void*) const;
};
struct OwnerW
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    ListW groups;
    NodeW* MakeShared();
    NodeW* CalculateNode(GroupW*, unsigned int, float);
    void SpawnGroupNodeNearPlayer(float, float, float, float);
};
extern BoolSettingW DAT_011c7c80, DAT_011c7ac4;
extern FloatSettingW DAT_011c7a7c;
extern PtrW DAT_011c7b64;
extern bool DAT_011fffec;
extern const float DAT_010231a0, DAT_0102319c, DAT_01016248, DAT_0102295c;
struct SinkW
{
    void Set(const Point2W&);
};
extern SinkW DAT_011ada00, DAT_011ada10;
unsigned int TESWaterSystem_GetWaterRoot();
float LinearInterpolate(float, float, float, float, float);
// @fnv 0x004e8510
// pdb: TESWaterSystem::AddRipple | TESWater.obj | debug, call graph (shared callers), high
// pdb params: arPosition, afSize
// pdb locals: dist, ripplepos, playerpos, next, iter, pgroup, UpdateData
void OwnerW::SpawnGroupNodeNearPlayer(float x, float y, float z, float size)
{
    if (*DAT_011c7c80.Bool() && *DAT_011c7ac4.Bool())
    {
        Point2W playerPos7;
        Point2W offset_;
        playerPos7.x = ((const TESObjectREFR*)g_thePlayer)->GetPos()->x;
        playerPos7.y = ((const TESObjectREFR*)g_thePlayer)->GetPos()->y;
        offset_.x = x;
        offset_.y = y;
        float distance8 = (playerPos7 - offset_).Length();
        if (distance8 <= *DAT_011c7b54.Setting_Float_00403e20())
        {
            void* _pos = groups.Head();
            void* next4 = 0;
            while (_pos)
            {
                next4 = groups.Next(_pos);
                if (_pos)
                {
                    GroupW* group8 = groups.At(_pos);
                    if (IsApproximatelyEqual(group8->plane.Height(), z, *DAT_011c7a7c.Float()) && !group8->node.Get())
                    {
                        if (!DAT_011c7b64.Get())
                        {
                            DAT_011c7b64 = MakeShared();
                            DAT_011fffec = true;
                        }
                        group8->node = CalculateNode(group8, TESWaterSystem_GetWaterRoot(), *DAT_011c7b54.Setting_Float_00403e20());
                        NiPoint3 position6 = *((const TESObjectREFR*)g_thePlayer)->GetPos();
                        position6.z = group8->plane.Height();
                        group8->node.Get()->SetPosition(position6);
                        UpdateW update(0.0f, false, false);
                        group8->node.Get()->Update(update);
                    }
                }
                _pos = next4;
            }
            offset_.x = x - ((const TESObjectREFR*)g_thePlayer)->GetPos()->x;
            offset_.y = y - ((const TESObjectREFR*)g_thePlayer)->GetPos()->y;
            offset_.x = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, offset_.x);
            offset_.y = LinearInterpolate(DAT_0102295c, DAT_01016248, DAT_0102319c, DAT_010231a0, offset_.y);
            offset_ += Point2W(size / 2.0, size / 2.0);
            DAT_011ada00.Set(offset_);
            offset_ -= Point2W(size / 2.0, size / 2.0);
            DAT_011ada10.Set(offset_);
        }
    }
}
}  // namespace fnv_004e8510

namespace fnv_004e8ec0 {
struct WObj;
struct WWaterType
{
    int unk00[12];
    int unk30;
};
struct WStr
{
    int unk0;
    void Set(const void* s);
};
struct WObjPtr
{
    WObj* m_p;
    WObj* Get();
    void Set(WObj* p);
};
struct WProp
{
    char pad00[0x84];
    int unk84;
    char pad88[0x138 - 0x88];
    WStr str138;
    char pad13c[0x144 - 0x13c];
    WStr str144;
    WObjPtr ptr148;
};
struct WRot
{
    float a, b, c;
    WRot(float x, int y, int z);
};
struct WObj
{
    const NiPoint3& GetWorldPos();
    void SetPos(const NiPoint3& p);
    void SetRot(const WRot& r);
    WProp* GetProp(int i);
    int GetTag();
    WObj* GetChild(int i);
};
struct WGroup
{
    WWaterType* waterType;
    NiPlane plane;
    char pad14[0x58 - 0x14];
    WObjPtr obj;
    char pad5c[0xac - 0x5c];
    int unkac;
};
struct WGroupList
{
    void* m_pFirstNode;
    void* m_pTail;
    unsigned int m_uiItemCount;
    void* GetHead();
    void* GetNext(void* pos);
    WGroup*& GetAt(void* pos);
};
struct WMapVal
{
    int unk0;
    int unk4;
    int unk8;
};
struct WMap
{
    int unk0;
    void* GetFirst();
    void GetNext(void** pos, int* key, WMapVal** val);
};
struct WSet
{
    int unk0;
    void Add(void* p);
    int IsEmpty();
};
struct WVec2
{
    float x, y;
    WVec2();
};
struct WMgr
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
    virtual void RemoveObject(WObj* o);
};
struct WRenderer
{
    void Init(WObj* o, int a, int b);
};
struct WRenderer2
{
    void Reset();
};
struct WRange
{
    int unk0;
    float* Get();
};

bool __cdecl BSRenderedTexture_QOutsideFrame();
void __cdecl FUN_00b6b790();
void __cdecl BSRenderedTexture_StartOffscreen(int aiClearMode, int apTarget);
float __cdecl FUN_00408840(float f);
float __cdecl FUN_00406cc0(float f);
float __cdecl LinearInterpolate(float a, float b, float c, float d, float e);
int __cdecl FUN_004dc060(int a);
WMgr* __cdecl TESWaterSystem_GetWaterRoot();
void* __stdcall BSShaderManager_GetRenderer(WObj* o);
WRenderer* __stdcall BSShaderManager_GetImageSpaceManager(int a, void* b);
WRenderer2* __stdcall BSShaderManager_GetTextureManager(WObj* o);

extern WObjPtr DAT_011c7b64;
extern bool DAT_011fffec;
extern bool DAT_011fffed;
extern bool DAT_011ad832;
extern bool DAT_01200000;
extern int DAT_011c7b68;
extern float DAT_01200024;
extern float DAT_01200028;
extern float DAT_01200014;
extern float DAT_01200018;
extern float DAT_0120001c;
extern float DAT_01200020;
extern WSet DAT_011ada00;
extern WSet DAT_011ada10;

struct FUN_004e8ec0_cls
{
    char pad00[0x3c];
    WGroupList list;
    char pad48[0x7c - 0x48];
    WMap map7c;
    char pad80[0x98 - 0x80];
    float m_fPackageValue;
    WObj* CreateObject();
    void Refresh();
    void UpdateWaterObjects();
};

// @fnv 0x004e8ec0
// pdb: TESWaterSystem::UpdateWaterDisplacementSimulation | TESWater.obj | debug, object-file gap fill, medium
// pdb locals: pgroup, bupdate, dir, next, oldmeshpos, playerpos, iter, pkWadingWaterProp, pprop, UpdateData, pdata, pref
void FUN_004e8ec0_cls::UpdateWaterObjects()
{
    if (m_fPackageValue < 10.0)
    {
        if (!BSRenderedTexture_QOutsideFrame())
            FUN_00b6b790();
        if (!DAT_011c7b64.Get())
        {
            DAT_011c7b64.Set(CreateObject());
            DAT_011fffec = true;
        }
        BSRenderedTexture_StartOffscreen(6, DAT_011c7b64.Get()->GetTag());
        if (DAT_011ad832)
            Refresh();
        if (!BSRenderedTexture_QOutsideFrame())
            FUN_00b6b790();

        void* cur = list.GetHead();
        void* next = 0;
        WGroup* group9 = list.GetAt(cur);
        while (cur && !group9->obj.Get())
        {
            next = list.GetNext(cur);
            if (cur)
                group9 = list.GetAt(cur);
            cur = next;
        }
        NiPoint3 _pos = *((const TESObjectREFR*)g_thePlayer)->GetPos();
        NiPoint3_OutOfLineCtor pos4;
        if (group9->obj.Get())
        {
            pos4 = group9->obj.Get()->GetWorldPos();
        }
        else
        {
            pos4 = _pos;
        }
        WVec2 delta;
        delta.x = _pos.x - pos4.x;
        delta.y = _pos.y - pos4.y;
        bool movedX = false;
        if (FUN_00408840(delta.x) > 4.0 || FUN_00408840(delta.y) > 4.0)
        {
            movedX = true;
            _pos.x = FUN_00406cc0(_pos.x / 4.0) * 4.0;
            _pos.y = FUN_00406cc0(_pos.y / 4.0) * 4.0;
        }
        cur = list.GetHead();
        next = 0;
        while (cur)
        {
            next = list.GetNext(cur);
            if (cur)
            {
                WGroup* g = list.GetAt(cur);
                if (g->obj.Get())
                {
                    _pos.z = g->plane.FUN_0084d030();
                    if (movedX)
                    {
                        g->obj.Get()->SetPos(_pos);
                        WRot rot(0.0f, 0, 0);
                        g->obj.Get()->SetRot(rot);
                    }
                    WProp* raw = g->obj.Get()->GetProp(3);
                    WProp* prop = raw;
                    prop->unk84 = g->unkac;
                    prop->str144.Set(&DAT_011c7b68);
                    prop->str138.Set(&g->waterType->unk30);
                    prop->ptr148.Set(DAT_011c7b64.Get()->GetChild(0));
                }
            }
            cur = next;
        }
        if (movedX)
        {
            DAT_01200024 = LinearInterpolate(-0.5f, 0.5f, -(*DAT_011c7b54.Setting_Float_00403e20() / 2.0),
                                             *DAT_011c7b54.Setting_Float_00403e20() / 2.0, _pos.x - pos4.x);
            DAT_01200028 = LinearInterpolate(0.5f, -0.5f, -(*DAT_011c7b54.Setting_Float_00403e20() / 2.0),
                                             *DAT_011c7b54.Setting_Float_00403e20() / 2.0, _pos.y - pos4.y);
        }
        else
        {
            DAT_01200024 = 0.0f;
            DAT_01200028 = 0.0f;
        }
        if (FUN_004dc060(0) >= 2)
        {
            DAT_011fffed = true;
            DAT_01200014 = 0.4f;
            DAT_01200018 = 0.6f;
            DAT_0120001c = 0.985f;
            DAT_01200020 = 0.01f;
            void* it = map7c.GetFirst();
            while (it)
            {
                WMapVal* val = 0;
                int key = 0;
                map7c.GetNext(&it, &key, &val);
                DAT_011ada00.Add(val);
                DAT_011ada10.Add(&val->unk8);
            }
            if (DAT_011ada00.IsEmpty())
            {
                m_fPackageValue = 0.0f;
            }
            else
            {
                m_fPackageValue += BSShaderManager_GetTimer(true);
            }
            BSShaderManager_GetImageSpaceManager(0x20, BSShaderManager_GetRenderer(DAT_011c7b64.Get()))->Init(DAT_011c7b64.Get(), 0, 1);
            DAT_011fffed = false;
        }
    }
    else
    {
        void* pos2 = list.GetHead();
        void* next2 = 0;
        while (pos2)
        {
            next2 = list.GetNext(pos2);
            if (pos2)
            {
                WGroup* g2 = list.GetAt(pos2);
                if (g2->obj.Get())
                {
                    TESWaterSystem_GetWaterRoot()->RemoveObject(g2->obj.Get());
                    g2->obj.Set(0);
                }
            }
            pos2 = next2;
        }
        if (DAT_011c7b64.Get())
        {
            BSShaderManager_GetTextureManager(DAT_011c7b64.Get())->Reset();
            DAT_011c7b64.Set(0);
        }
        DAT_01200000 = false;
    }
}
}  // namespace fnv_004e8ec0

namespace fnv_004e9550 {
extern NiPoint3 DAT_011a9478;
struct Frustum9550
{
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
    Frustum9550(bool);
};
struct WUpdate
{
    float time;
    int flags04, flags08;
    WUpdate(float, bool, bool);
};
struct Culler9550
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
    Culler9550(void*);
    ~Culler9550();
    void FUN_0041fd00(NiCamera*);
    void NiCullingProcess_SetFrustum(const Frustum9550&);
};

struct WPlayer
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
    virtual const NiPoint3& GetPosition();
};
extern WPlayer* DAT_011dea3c;
struct WRenderer
{
    void NiRenderer_SetScreenSpaceCameraData(void*);
    void SetFromCamera(NiCamera*);
};

extern bool DAT_011ff375;
struct WForm
{
    bool TESObjectCELL_GetAttached();
};
struct WRef
{
    WForm* FUN_008d6f30();
};
struct WData
{
    int unk00;
    unsigned short count;
};
struct WGeometry;
struct WProperty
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
    int mode;
    WData* WaterShaderProperty_GetWaterPass(WGeometry*);
};
struct WShader
{
    int FUN_008d8520();
};
struct WGeometry
{
    WShader* CombatController_GetTarget();
    WProperty* FUN_00a59d30(int);
};
struct WObject
{
    WShader* CombatController_GetTarget();
};
struct WLevel
{
    float FUN_0084d030();
};
struct WRegion;
struct WList
{
    void* Modelloader_GetReferencedThis() const;
    void* DereferenceIfNotNull(void*) const;
    void*& AddEight(void*) const;
};
struct WRegion
{
    int unk00;
    WLevel level;
    int unk08, unk0c, unk10, unk14, unk18, unk1c, unk20;
    WList refs;
};
void BSBatchRenderer_RenderPassImmediately(WData*, unsigned short, int, int, int);
void BSShaderManager_SetRenderFlag(int, bool);
namespace std {
float abs(float);
}
struct WSystem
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
    WList regions;
    WGeometry* TESWaterSystem_GetWaterGeometry(WRef*);
    bool TESWaterSystem_IsWaterNodeVisible(WRef*, NiCamera*);
    void UpdateRegions();
};
// Computes the min/max region level, builds an orthographic frustum and camera, renders the scene, then updates geometry data for each region's refs.
// @fnv 0x004e9550
// pdb: TESWaterSystem::RenderWadingWaterStencil | TESWater.obj | debug, object-file run extension, low
// pdb locals: ffar, lookat, spcamera, updateData, next, frustum, fnear, iter, myCullingProcess, campos, pgroup, height, waternext, wateriter, pref, pobj, pshader, pgeom, ioldmask, pprop, pkWaterProp, ppass
void WSystem::UpdateRegions()
{
    NiCamera c;
    NiPoint3 eb = NiPoint3::ZERO;
    float b = 3.402823466e+38F;
    float j = 3.402823466e+38F;
    void* q = regions.Modelloader_GetReferencedThis();
    void* k = 0;
    while (q)
    {
        k = regions.DereferenceIfNotNull(q);
        if (q)
        {
            WRegion* f = (WRegion*)regions.AddEight(q);
            float s = f->level.FUN_0084d030();
            if (s > b || b == 3.4028234663852886e+38)
                b = s;
            if (s < j || j == 3.4028234663852886e+38)
                j = s;
        }
        q = k;
    }
    Frustum9550 ba(false);
    ba.ortho = true;
    ba.nearPlane = 0.1f;
    ba.left = -(*DAT_011c7b54.Setting_Float_00403e20() / 2.0);
    ba.right = *DAT_011c7b54.Setting_Float_00403e20() / 2.0;
    ba.top = *DAT_011c7b54.Setting_Float_00403e20() / 2.0;
    ba.bottom = -(*DAT_011c7b54.Setting_Float_00403e20() / 2.0);
    ba.farPlane = std::abs(j - b) + 100.0;
    c.NiAVObject_SetTranslate(NiPoint3(DAT_011dea3c->GetPosition().x, DAT_011dea3c->GetPosition().y, b + 50.0));
    c.FUN_00a6faf0(reinterpret_cast<const NiFrustum&>(ba));
    WUpdate l(0.0f, false, false);
    c.NiAVObject_Update(reinterpret_cast<NiUpdateData&>(l));
    NiPoint3 e(DAT_011dea3c->GetPosition().x, DAT_011dea3c->GetPosition().y, b);
    c.AimAt(reinterpret_cast<const ::NiPoint3&>(e), reinterpret_cast<const ::NiPoint3&>(DAT_011a9478));
    ((WRenderer*)NiXenonRenderer_GetRenderer())->NiRenderer_SetScreenSpaceCameraData(c.TESDataHandler_GetImpactDataSetList());
    DAT_011ff375 = true;
    Culler9550 cf(0);
    cf.FUN_0041fd00(&c);
    ((WRenderer*)NiXenonRenderer_GetRenderer())->SetFromCamera(&c);
    cf.NiCullingProcess_SetFrustum(reinterpret_cast<const Frustum9550&>(c.GetViewFrustum()));
    q = regions.Modelloader_GetReferencedThis();
    k = 0;
    while (q)
    {
        k = regions.DereferenceIfNotNull(q);
        if (q)
        {
            WRegion* f = (WRegion*)regions.AddEight(q);
            void* i = f->refs.Modelloader_GetReferencedThis();
            void* s = 0;
            while (i)
            {
                s = f->refs.DereferenceIfNotNull(i);
                if (i)
                {
                    WRef* ref = (WRef*)f->refs.AddEight(i);
                    if (ref && ref->FUN_008d6f30() && ref->FUN_008d6f30()->TESObjectCELL_GetAttached())
                    {
                        WGeometry* geometry = TESWaterSystem_GetWaterGeometry(ref);
                        if (geometry)
                        {
                            WGeometry* s = geometry;
                            WShader* f = s->CombatController_GetTarget();
                            if (f && f->FUN_008d8520() == 13)
                            {
                                WProperty* _base = geometry->FUN_00a59d30(3);
                                WProperty* i = _base;
                                int f = i->mode;
                                i->mode = 1;
                                if (TESWaterSystem_IsWaterNodeVisible(ref, &c) && i && i->WaterShaderProperty_GetWaterPass(s))
                                {
                                    WData* data = i->WaterShaderProperty_GetWaterPass(s);
                                    BSBatchRenderer_RenderPassImmediately(data, data->count, 0, 0, 0);
                                }
                                i->mode = f;
                            }
                        }
                    }
                }
                i = s;
            }
        }
        q = k;
    }
    cf.FUN_0041fd00(0);
    BSShaderManager_SetRenderFlag(0, false);
    DAT_011ff375 = false;
}
}  // namespace fnv_004e9550






// Retained: NiCamera lacks the vector-returning accessors at 0x0045bba0 and
// 0x004e9c50 used by CameraState4E9::SetFromCamera.
class Camera4E9
{
  public:
    const ::NiRect<float>& GetViewPort() const;
    ::NiPoint3 GetWorldForwardVector() const;
    ::NiPoint3 GetWorldTranslation() const;
    ::NiPoint3 GetWorldUpVector() const;
    const ::NiFrustum& GetViewFrustum() const;
    unsigned int GetLODAdjust() const;
};

class CameraState4E9
{
  public:
    void Set(const ::NiRect<float>& kWorldLoc, const ::NiPoint3& kWorldDir, const ::NiPoint3& kWorldUp, const ::NiPoint3& kWorldRight,
             const ::NiFrustum& kFrustum, unsigned int kPort);
    void SetFromCamera(const Camera4E9& pkCamera);
};

// @fnv 0x004e9bb0
// pdb: NiXenonRenderer::SetCameraData | TESWater.obj | retail, call graph, high
// pdb params: pkCamera
void CameraState4E9::SetFromCamera(const Camera4E9& pkCamera)
{
    Set(pkCamera.GetViewPort(), pkCamera.GetWorldForwardVector(), pkCamera.GetWorldTranslation(),
        pkCamera.GetWorldUpVector(), pkCamera.GetViewFrustum(), pkCamera.GetLODAdjust());
}

namespace fnv_004e9d40 {
struct RefActor;
struct N;
struct C;
struct Camera;

struct Process
{
    NiPoint3& BGSProjectile_GetData();
    N* SkyObject_GetNiNode();
};
struct NodeVector
{
    void FUN_006e5cc0(void*);
};
struct RenderBase
{
};
struct N : RenderBase
{
    N* FUN_00a59d30(int);
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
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
    NodeVector vector;
};
struct F
{
    bool FUN_004e32c0();
    bool FUN_004ea930();
    bool GetReflectsLand();
    bool GetReflectsLODLand();
    bool GetReflectsLODBuildings();
    bool GetReflectsLODTrees();
    bool BGSPlaceableWater_IsAutomaticWater();
};
struct RN
{
    bool TESObjectCELL_GetAttached();
};
struct ConstraintReference
{
    N* BGSTerrainManager_GetLODLandRoot();
    N* BGSTerrainManager_GetLODObjectRoot();
    N* BGSTerrainManager_GetTreeNode();
};
struct Cell
{
    N* TESObjectCELL_GetLandNode(int);
};
struct CellHandle
{
    Cell* cell;
};
struct ListEntry;
struct RefList
{
    bool FUN_008256d0();
    ListEntry*& FUN_006815c0();
    RefList* FUN_00726070();
};
struct RefList2
{
    bool FUN_008256d0();
    RefActor*& FUN_006815c0();
    RefList2* FUN_00726070();
};
struct Extra
{
    RefList* ExtraDataList_GetReflectedRefs();
};
struct CellOwner
{
    ConstraintReference* FUN_00586170();
};
struct RefActor
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vc();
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
    virtual N* v1d0();
    Process* FUN_008d8520();
    NiPoint3& FUN_00891170();
    F* BGSSaveFormBuffer_GetForm();
    RN* FUN_008d6f30();
    int FUN_005f36f0();
    CellHandle* GetGridCell_00457050(unsigned int, unsigned int);
    CellOwner* FUN_004fd3e0();
    Extra* BSFile_GetDevice();
    bool TESObjectREFR_GetVisibleDistant();
};
struct ListEntry
{
    RefActor* ref;
    int flags;
};
struct ColorObj
{
    RefActor* GetFloatAsUInt();
};
struct RefAcc
{
    BSShaderAccumulator* pointer;
    BSShaderAccumulator* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(BSShaderAccumulator*);
};
struct RefCam
{
    NiCamera* pointer;
    NiCamera* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(NiCamera*);
};
struct NList
{
    int a, b, c;
    void FUN_004ed900();
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(RenderBase* const&);
};
struct IterList
{
    int a, b, c;
    void* Modelloader_GetReferencedThis();
    RefActor*& NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(void**);
};
// Exe 0x004e9d40: unit-local Map view; declarations and layout are preserved.
struct TeswaterMapView
{
    bool FUN_00853130(RefActor*, RefActor**);
    void FUN_00844700(RefActor*, RefActor*);
};
struct State
{
    int unk0, unk4, unk8, unkc, unk10, unk14, unk18, unk1c, unk20;
    IterList refs;
    int unk30, unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50;
    NiPoint3 vector;
    bool colored;
    unsigned char unk61, unk62, unk63;
    NList nodes, more;
    int unk7c, unk80, unk84, unk88, unk8c, unk90;
    RefAcc acc;
    int unk98, index, unka0;
    RefCam camera;
};

extern Setting DAT_011c7cc0, DAT_011c7ae8;
struct GridSetting
{
    unsigned int* Setting_Int();
};
struct GlobalList
{
    void* Modelloader_GetReferencedThis();
    void* DereferenceIfNotNull(void*);
    RefActor*& AddEight(void*);
};
extern GlobalList DAT_011c7b8c;
extern RefActor* DAT_011dea10;
struct Manager
{
    void MTRenderingSystem_AddAccumTask(NiCamera*, int, int, NList*, NList*, BSShaderAccumulator*, int, int, int);
    void MTRenderingSystem_SetThreadStage(int, int);
};
Manager* __cdecl FUN_004ea970();
bool __cdecl TESWaterSystem_GetUseWaterShader();
ColorObj* __cdecl FUN_00450b80(int);
void __cdecl BSUtilities_ReflectCameraAboutArbitraryPlane(void*, void*, NiCamera*);
bool __cdecl NiObject_IsExactKindOf(const char*, N*);
char __cdecl BGSTerrainManager_GetCurrentWorldHasLOD();
void __cdecl BGSTerrainManager_ShowMinimumDetail();
void __cdecl BGSTerrainManager_ShowNormalDetail();
int* __cdecl TESObjectCELL_GetAutoWaterReflectList();
extern const char DAT_011fa018[];
struct Target
{
    int unk0;
    int unk4;
    int unk8;
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    TeswaterMapView map;
    N* TESWaterSystem_GetWaterGeometry(RefActor*);
    bool TESWaterSystem_IsWaterNodeVisible(RefActor*, void*);
    void TESWaterSystem_MTSetupSelectiveReflectionTexture(void*, State*, bool);
};
// @fnv 0x004e9d40
// src: XBOX_PDB 0x004e9d40
// pdb: TESWaterSystem::MTSetupSelectiveReflectionTexture | TESWater.obj | retail, upstream name already matches, high
// pdb params: apCamera, apWaterGroup, abLOD
// pdb locals: brenderLODBuildings, brenderLand, brenderLODTrees, tempMemContext, brenderLODLand, iter, brenderSky, kambientColor, kfogColor, ksilhouetteColor, pwater, pref, pobj, pkWaterProp, pprop, x, y, pcell, pgridcell, iquad, pnode, pterrainmanager, bLOD, plist ...
void Target::TESWaterSystem_MTSetupSelectiveReflectionTexture(void* apCamera, State* apWaterGroup, bool abLOD)
{
    bool a;
    {
        void* iter;
        {
            bool c;
            {
                AutoMemHelper context(29, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                                      0xefb);
                {
                    bool b, d, e;
                    if (!TESWaterSystem_GetUseWaterShader() || !apCamera)
                        return;
                    apWaterGroup->camera.FUN_0066b0d0(new NiCamera);
                    BSUtilities_ReflectCameraAboutArbitraryPlane(apCamera, &apWaterGroup->unk4, apWaterGroup->camera.Modelloader_GetReferencedThis());
                    if (!apWaterGroup->acc.Modelloader_GetReferencedThis())
                        apWaterGroup->acc.FUN_0066b0d0(new WaterAccumulatorAllocation(99, 1, 759));
                    apWaterGroup->acc.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetShadowSceneNode((N*)FUN_00450b80(0));
                    apWaterGroup->acc.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetWaterReflection(1);
                    apWaterGroup->acc.Modelloader_GetReferencedThis()->StartAccumulating(apWaterGroup->camera.Modelloader_GetReferencedThis());
                    apWaterGroup->acc.Modelloader_GetReferencedThis()->SetAccumulate(1);
                    if (apWaterGroup->colored)
                    {
                        apWaterGroup->acc.Modelloader_GetReferencedThis()->FUN_004a1040(15);
                        NiPoint3 light = DAT_011dea10->FUN_008d8520()->BGSProjectile_GetData();
                        NiPoint3 tint = FUN_00450b80(0)->GetFloatAsUInt()->FUN_00891170();
                        NiColorA color(light.x * tint.x, light.y * tint.y, light.z * tint.z, 1.0f);
                        apWaterGroup->acc.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetSilhouetteColor(reinterpret_cast<const NiColorA*>(&color));
                    }
                    a = false;
                    d = false;
                    c = false;
                    e = false;
                    b = false;
                    apWaterGroup->nodes.FUN_004ed900();
                    apWaterGroup->more.FUN_004ed900();
                    iter = apWaterGroup->refs.Modelloader_GetReferencedThis();
                    while (iter)
                    {
                        RefActor* ref = apWaterGroup->refs.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(&iter);
                        F* form = ref->BGSSaveFormBuffer_GetForm();
                        if (ref && ((ref->FUN_008d6f30() && ref->FUN_008d6f30()->TESObjectCELL_GetAttached()) ||
                                    (form && form->FUN_004e32c0() && !DAT_011dea10->FUN_005f36f0())))
                        {
                            N* root = 0;
                            N* object = TESWaterSystem_GetWaterGeometry(ref);
                            if (object)
                            {
                                N* child = object->FUN_00a59d30(3);
                                if (NiObject_IsExactKindOf(DAT_011fa018, child))
                                    root = child;
                            }
                            if (root)
                            {
                                root->vector.FUN_006e5cc0(&apWaterGroup->vector);
                                if (form && form->FUN_004ea930() && !a)
                                {
                                    a = true;
                                    apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(DAT_011dea10->FUN_008d8520()->SkyObject_GetNiNode());
                                }
                                if (!abLOD && (*DAT_011c7cc0.FUN_00408d60() ||
                                                 (form && form->GetReflectsLand() && !d && !DAT_011dea10->FUN_005f36f0())))
                                {
                                    d = true;
                                    for (unsigned int i = 0; i < (unsigned int)*DAT_011c63cc.Int(); ++i)
                                        for (unsigned int j = 0; j < (unsigned int)*DAT_011c63cc.Int(); ++j)
                                        {
                                            CellHandle* owner = DAT_011dea10->GetGridCell_00457050(i, j);
                                            Cell* cell = owner->cell;
                                            if (cell)
                                                for (int k = 0; k < 4; ++k)
                                                {
                                                    N* node = owner->cell->TESObjectCELL_GetLandNode(k);
                                                    apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(node);
                                                }
                                        }
                                }
                                if (DAT_011dea10->FUN_004fd3e0())
                                {
                                    ConstraintReference* data = DAT_011dea10->FUN_004fd3e0()->FUN_00586170();
                                    if (data)
                                    {
                                        unsigned char loaded = BGSTerrainManager_GetCurrentWorldHasLOD();
                                        if (!DAT_011dea10->FUN_005f36f0() && loaded)
                                        {
                                            BGSTerrainManager_ShowMinimumDetail();
                                            if (form && form->GetReflectsLODLand() && !c)
                                            {
                                                c = true;
                                                if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() &&
                                                    data->BGSTerrainManager_GetLODLandRoot())
                                                    apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(data->BGSTerrainManager_GetLODLandRoot());
                                            }
                                            BGSTerrainManager_ShowNormalDetail();
                                            if (form && form->GetReflectsLODBuildings() && !e)
                                            {
                                                e = true;
                                                if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() &&
                                                    data->BGSTerrainManager_GetLODObjectRoot())
                                                    apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(data->BGSTerrainManager_GetLODObjectRoot());
                                            }
                                            if (form && form->GetReflectsLODTrees() && !b)
                                            {
                                                b = true;
                                                if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() &&
                                                    data->BGSTerrainManager_GetTreeNode())
                                                    apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(data->BGSTerrainManager_GetTreeNode());
                                            }
                                        }
                                    }
                                }
                                if (!abLOD && TESWaterSystem_IsWaterNodeVisible(ref, apCamera))
                                {
                                    RefList* list = ref->BSFile_GetDevice()->ExtraDataList_GetReflectedRefs();
                                    while (list && !list->FUN_008256d0())
                                    {
                                        if (list->FUN_006815c0()->flags & 1)
                                        {
                                            RefActor* item = list->FUN_006815c0()->ref;
                                            if (item->v1d0() && !map.FUN_00853130(item, &item) &&
                                                (DAT_011dea10->FUN_005f36f0() ||
                                                 (!DAT_011dea10->FUN_005f36f0() && !item->TESObjectREFR_GetVisibleDistant())))
                                            {
                                                apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(item->v1d0());
                                                map.FUN_00844700(item, item);
                                            }
                                        }
                                        list = list->FUN_00726070();
                                    }
                                }
                                if (!DAT_011dea10->FUN_005f36f0() && !abLOD && form && form->BGSPlaceableWater_IsAutomaticWater())
                                {
                                    RefList2* list = (RefList2*)TESObjectCELL_GetAutoWaterReflectList();
                                    while (list && !list->FUN_008256d0())
                                    {
                                        RefActor* item = list->FUN_006815c0();
                                        if (item && item->v1d0() && !map.FUN_00853130(item, &item) &&
                                            !item->TESObjectREFR_GetVisibleDistant())
                                        {
                                            apWaterGroup->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(item->v1d0());
                                            map.FUN_00844700(item, item);
                                        }
                                        list = list->FUN_00726070();
                                    }
                                }
                            }
                        }
                    }
                    if (*DAT_011c7ae8.FUN_00408d60())
                    {
                        void* iter = DAT_011c7b8c.Modelloader_GetReferencedThis();
                        void* next = 0;
                        next = DAT_011c7b8c.DereferenceIfNotNull(iter);
                        if (iter)
                        {
                            RefActor* item = DAT_011c7b8c.AddEight(iter);
                            if (item->v1d0() && !map.FUN_00853130(item, &item))
                            {
                                apWaterGroup->more.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(item->v1d0());
                                map.FUN_00844700(item, item);
                            }
                        }
                        iter = next;
                    }
                    FUN_004ea970()->MTRenderingSystem_AddAccumTask(apWaterGroup->camera.Modelloader_GetReferencedThis(), 0, 0, &apWaterGroup->nodes, &apWaterGroup->more,
                                                 apWaterGroup->acc.Modelloader_GetReferencedThis(), 4, apWaterGroup->index + 1, 0);
                    FUN_004ea970()->MTRenderingSystem_SetThreadStage(0, apWaterGroup->index + 1);
                }
            }
        }
    }
}
}  // namespace fnv_004e9d40

namespace fnv_004eaa00 {
struct Scope60
{
    int token;
    Scope60(int, int, const char*, int);
    ~Scope60();
};
struct Vector60
{
    float x, y, z;
    Vector60(float, float, float);
};
struct Plane60
{
    float x, y, z, w;
    Plane60(const Vector60&, const Vector60&);
};
struct RGB60
{
    float r, g, b;
};
template <class T> struct Smart60
{
    T* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(T*);
};
struct Toggle60
{
    bool* FUN_00408d60();
};
struct Node60
{
};
struct List60
{
    void FUN_004ed900();
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(Node60* const&);
};
struct Weather60
{
    Node60* BGSTerrainManager_GetLODLandRoot();
    Node60* BGSTerrainManager_GetLODObjectRoot();
    Node60* BGSTerrainManager_GetTreeNode();
};
struct Sky60
{
    float FUN_0045cd80();
    Weather60* FUN_00586170();
};
struct Environment60
{
    RGB60* BGSProjectile_GetData();
    Node60* SkyObject_GetNiNode();
};
struct World60
{
    Sky60* FUN_004fd3e0();
    Environment60* FUN_008d8520();
    void* FUN_005f36f0();
};
struct RGBHolder60
{
    RGB60* FUN_00891170();
};
struct Renderer60
{
    RGBHolder60* GetFloatAsUInt();
};
struct Visible60
{
    void FUN_00450f90();
};
struct Player60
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
    virtual Visible60* Visibility(int);
    bool PlayerCharacter_Is3rdPerson();
};
struct RenderJob60
{
    void MTRenderingSystem_AddAccumTask(NiCamera*, int, int, List60*, List60*, BSShaderAccumulator*, int, int, int);
    void MTRenderingSystem_SetThreadStage(int, int);
};
extern Smart60<NiCamera> DAT_011c7b44;
extern Smart60<BSShaderAccumulator> DAT_011c7cb8;
extern Toggle60 DAT_011c7a90, DAT_011c7aa8, DAT_011c7c00;
extern World60* DAT_011dea10;
extern Player60* DAT_011dea3c;
extern List60 DAT_011c7ce4, DAT_011c7b80;
extern int DAT_011c7a6c;
extern char DAT_0102301c[];
bool TESWaterSystem_GetUseWaterShader();
Renderer60* FUN_00450b80(int);
void BSUtilities_ReflectCameraAboutArbitraryPlane(void*, const Plane60&, NiCamera*);
Node60* Main_GetWorldSceneGraph();
char BGSTerrainManager_GetCurrentWorldHasLOD();
void BGSTerrainManager_ShowMinimumDetail();
void BGSTerrainManager_ShowNormalDetail();
RenderJob60* FUN_004ea970();
struct Main60
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    bool changedVisibility;
    void TESWaterSystem_MTSetupWorldReflectionTexture(void*);
};
// Sets up a camera and accumulator, builds a render list from the world and weather, and submits a render job for the given target.
// @fnv 0x004eaa00
// src: COMMUNITY 0x004eaa00
// pdb: TESWaterSystem::MTSetupWorldReflectionTexture | TESWater.obj | retail, upstream name already matches, high
// pdb params: apCamera
// pdb locals: waterplane, tempMemContext, n, p, kambientColor, kfogColor, ksilhouetteColor, pterrainmanager, bLOD
void Main60::TESWaterSystem_MTSetupWorldReflectionTexture(void* apCamera)
{
    Scope60 scope6(0x1d, 1, DAT_0102301c, 0xfe3);
    if (!TESWaterSystem_GetUseWaterShader() || !apCamera)
        return;
    DAT_011c7b44.FUN_0066b0d0(new NiCamera);
    Vector60 normal3(0.0f, 0.0f, 1.0f);
    Vector60 point1(0.0f, 0.0f, DAT_011dea10->FUN_004fd3e0()->FUN_0045cd80());
    Plane60 plane2(normal3, point1);
    BSUtilities_ReflectCameraAboutArbitraryPlane(apCamera, plane2, DAT_011c7b44.Modelloader_GetReferencedThis());
    if (!DAT_011c7cb8.Modelloader_GetReferencedThis())
        DAT_011c7cb8.FUN_0066b0d0(new WaterAccumulatorAllocation(0x63, 1, 0x2f7));
    DAT_011c7cb8.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetShadowSceneNode(FUN_00450b80(0));
    DAT_011c7cb8.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetWaterReflection(1);
    DAT_011c7cb8.Modelloader_GetReferencedThis()->StartAccumulating(DAT_011c7b44.Modelloader_GetReferencedThis());
    DAT_011c7cb8.Modelloader_GetReferencedThis()->SetAccumulate(1);
    if (*DAT_011c7a90.FUN_00408d60() || *DAT_011c7aa8.FUN_00408d60())
    {
        DAT_011c7cb8.Modelloader_GetReferencedThis()->FUN_004a1040(0xf);
        RGB60 ambientColor = *DAT_011dea10->FUN_008d8520()->BGSProjectile_GetData();
        RGB60 tint = *FUN_00450b80(0)->GetFloatAsUInt()->FUN_00891170();
        NiColorA color(ambientColor.r * tint.r, ambientColor.g * tint.g, ambientColor.b * tint.b, 1.0f);
        DAT_011c7cb8.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetSilhouetteColor(reinterpret_cast<const NiColorA*>(&color));
    }
    DAT_011c7ce4.FUN_004ed900();
    DAT_011c7b80.FUN_004ed900();
    if (*DAT_011c7c00.FUN_00408d60())
    {
        if (!DAT_011dea3c->PlayerCharacter_Is3rdPerson())
        {
            changedVisibility = true;
            DAT_011dea3c->Visibility(1)->FUN_00450f90();
        }
        if (DAT_011dea10->FUN_004fd3e0())
            DAT_011c7ce4.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(Main_GetWorldSceneGraph());
    }
    else
    {
        DAT_011c7ce4.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(DAT_011dea10->FUN_008d8520()->SkyObject_GetNiNode());
        if (DAT_011dea10->FUN_004fd3e0())
        {
            Weather60* weather = DAT_011dea10->FUN_004fd3e0()->FUN_00586170();
            if (weather)
            {
                unsigned char renderSky = BGSTerrainManager_GetCurrentWorldHasLOD();
                if (!DAT_011dea10->FUN_005f36f0() && renderSky)
                {
                    BGSTerrainManager_ShowMinimumDetail();
                    if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() && weather->BGSTerrainManager_GetLODLandRoot())
                        DAT_011c7ce4.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(weather->BGSTerrainManager_GetLODLandRoot());
                    BGSTerrainManager_ShowNormalDetail();
                    if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() && weather->BGSTerrainManager_GetLODObjectRoot())
                        DAT_011c7ce4.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(weather->BGSTerrainManager_GetLODObjectRoot());
                    if (!DAT_011dea10->FUN_005f36f0() && DAT_011dea10->FUN_004fd3e0() && weather->BGSTerrainManager_GetTreeNode())
                        DAT_011c7ce4.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(weather->BGSTerrainManager_GetTreeNode());
                }
            }
        }
    }
    FUN_004ea970()->MTRenderingSystem_AddAccumTask(DAT_011c7b44.Modelloader_GetReferencedThis(), 0, 0, &DAT_011c7ce4, &DAT_011c7b80,
                                 DAT_011c7cb8.Modelloader_GetReferencedThis(), 4, DAT_011c7a6c + 1, 0);
    FUN_004ea970()->MTRenderingSystem_SetThreadStage(0, DAT_011c7a6c + 1);
}
}  // namespace fnv_004eaa00

struct WRNode;
struct WRScene;

struct WRPoint3
{
    float x;
    float y;
    float z;

    WRPoint3(float afX, float afY, float afZ);
};

struct WRPlane
{
    WRPoint3 kNormal;
    float fConstant;

    WRPlane(const WRPoint3& arNormal, const WRPoint3& arPoint);
};



struct WRNodePtr
{
    NiCamera* p;

    WRNodePtr& operator=(NiCamera* apNode);
    operator NiCamera*() const;
};

struct WRAccumPtr
{
    BSShaderAccumulator* p;

    WRAccumPtr& operator=(BSShaderAccumulator* apAccum);
    operator BSShaderAccumulator*() const;
    BSShaderAccumulator* operator->() const;
};

struct WRList
{
    void RemoveAll();
    void AddTail(const unsigned int& arItem);
};

struct WRWorldSpace
{
    float UpdateTESState() const;
};

struct WRProcess
{
    unsigned int GetRoot();
};

struct WRTES
{
    WRWorldSpace* GetParentWorldSpace();
    WRProcess* GetProcess();
};

struct WRRenderer
{
    void RenderReflections(NiCamera* apNode, int aiUnk1, int aiUnk2, WRList* apList1, WRList* apList2,
                           BSShaderAccumulator* apAccum, int aiUnk3, int aiFrame, int aiUnk4);
    void SetFrame(int aiThreadIndex, int aiStage);
};

bool __cdecl WRIsEnabled();
WRScene* __cdecl WRGetScene(int aiIndex);
WRRenderer* __cdecl WRGetRenderer();
void __cdecl WRCullScene(NiCamera* apCamera, WRPlane& apPlane, NiCamera* apReflectedCamera);

extern WRNodePtr g_spWaterReflectNode;
extern WRAccumPtr g_spWaterAccumulator;
extern WRList g_kWaterListA;
extern WRList g_kWaterListB;
extern int g_iWaterFrame;
extern WRTES* g_pWRTES;

struct WRWaterManager
{
    void UpdateWaterReflection(NiCamera* apCamera);
};

// Builds a water reflection node, culls the scene against the water plane, and renders reflections into the water accumulator for the next frame.
// @fnv 0x004eaf80
// pdb: TESWaterSystem::MTSetupSkyReflectionTexture | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apCamera
// pdb locals: waterplane, tempMemContext, n, p
void WRWaterManager::UpdateWaterReflection(NiCamera* apCamera)
{
    AutoMemContext kMemContext4(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                                0x1054);
    if (!WRIsEnabled() || !apCamera)
        return;

    g_spWaterReflectNode = new NiCamera;
    WRPoint3 kNormal(0.0f, 0.0f, 1.0f);
    WRPoint3 kPoint(0.0f, 0.0f, g_pWRTES->GetParentWorldSpace()->UpdateTESState());
    WRPlane kPlaneTmp(kNormal, kPoint);
    WRCullScene(apCamera, kPlaneTmp, g_spWaterReflectNode);

    if (!g_spWaterAccumulator)
        g_spWaterAccumulator = new WaterAccumulatorAllocation(0x63, 1, 0x2f7);
    g_spWaterAccumulator->BSShaderAccumulator_SetShadowSceneNode(WRGetScene(0));
    g_spWaterAccumulator->BSShaderAccumulator_SetWaterReflection(true);
    g_spWaterAccumulator->StartAccumulating((NiCamera*)g_spWaterReflectNode);
    g_spWaterAccumulator->SetAccumulate(true);

    g_kWaterListA.RemoveAll();
    g_kWaterListB.RemoveAll();
    g_kWaterListA.AddTail(g_pWRTES->GetProcess()->GetRoot());

    WRGetRenderer()->RenderReflections(g_spWaterReflectNode, 0, 0, &g_kWaterListA, &g_kWaterListB, g_spWaterAccumulator,
                                       4, g_iWaterFrame + 1, 0);
    WRGetRenderer()->SetFrame(0, g_iWaterFrame + 1);
}

namespace fnv_004eb220 {
struct WaterPassTexture : WaterRenderedTexture
{
    void* TESDataHandler_GetImpactDataSetList();
};
struct WaterTextureRef
{
    WaterPassTexture* object;
    operator WaterPassTexture*() const;
    WaterTextureRef& operator=(WaterPassTexture*);
};
struct PlaneEquation
{
    float x, y, z, constant;
    const NiPoint3& FUN_006815c0() const;
    float FUN_0084d030(int) const;
};
struct WaterPass
{
    unsigned int unk00;
    PlaneEquation plane;
    unsigned int unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30;
    unsigned int unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50;
    WaterTextureRef texture;
    unsigned int unk58, unk5c, unk60, unk64, unk68, unk6c, unk70, unk74;
    unsigned int unk78, unk7c, unk80, unk84, unk88, unk8c, unk90;
    WaterTextureRef scene;
    unsigned int unk98;
    unsigned int index;
    unsigned int unka0;
    WaterTextureRef target;
};
struct WaterPassRenderer : NiRenderer
{
    void NiRenderer_SetScreenSpaceCameraData(void*);
    void SetFromCamera(WaterPassTexture*);
};
struct WaterPassTES
{
    void* FUN_005f36f0();
};
struct WaterPassThread
{
    void MTRenderingSystem_WaitOnThreadStage(int, unsigned int);
};
WaterPassThread* FUN_004ea970();
void FUN_00b6c0d0(WaterPassTexture*, WaterPassTexture*, int);
struct WaterPassOwner
{
    void TESWaterSystem_SetClipPlane(NiColorA);
    void TESWaterSystem_MTRenderSelectiveReflectionTexture(WaterPass* apWaterGroup);
};
// @fnv 0x004eb220
// src: COMMUNITY 0x004eb220
// pdb: TESWaterSystem::MTRenderSelectiveReflectionTexture | TESWater.obj | retail, upstream name already matches, high
// pdb params: apWaterGroup
// pdb locals: newClearColor, bLOD, tempMemContext, oldClearColor
void WaterPassOwner::TESWaterSystem_MTRenderSelectiveReflectionTexture(WaterPass* apWaterGroup)
{
    AutoMemContext clear(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                         0x1082);
    if (!TESWaterSystem_GetUseWaterShader() || !apWaterGroup->target)
        return;
    NiColorA saved(0.0f, 0.0f, 0.0f, 0.0f);
    GetWaterRenderer()->GetBackgroundColor(saved);
    NiColorA context = saved;
    context.a = 0.0f;
    GetWaterRenderer()->SetBackgroundColor(context);
    if (!apWaterGroup->texture)
        apWaterGroup->texture =
            static_cast<WaterPassTexture*>(GetWaterTextureManager()->CreateTexture(GetWaterRenderer(), 9, 0, 0, 0));
    unsigned char enabled = BGSTerrainManager_GetCurrentWorldHasLOD();
    if (!reinterpret_cast<WaterPassTES*>(g_TES)->FUN_005f36f0() && enabled)
        BGSTerrainManager_DisableBlockVisibility();
    SetRenderTargetGroup(7, static_cast<WaterPassTexture*>(apWaterGroup->texture)->GetGroup());
    static_cast<WaterPassRenderer*>(NiXenonRenderer_GetRenderer())
        ->NiRenderer_SetScreenSpaceCameraData(static_cast<WaterPassTexture*>(apWaterGroup->target)->TESDataHandler_GetImpactDataSetList());
    FUN_004ea970()->MTRenderingSystem_WaitOnThreadStage(1, apWaterGroup->index + 1);
    static_cast<WaterPassRenderer*>(NiXenonRenderer_GetRenderer())->SetFromCamera(apWaterGroup->target);
    TESWaterSystem_SetClipPlane(NiColorA(apWaterGroup->plane.FUN_006815c0().x, apWaterGroup->plane.FUN_006815c0().y,
                                 apWaterGroup->plane.FUN_006815c0().z, -apWaterGroup->plane.FUN_0084d030(0)));
    UpdateSpawnedObjectFlags(1, 0, 0, 0, 0, 0, 0);
    FUN_00b6c0d0(apWaterGroup->target, apWaterGroup->scene, 0);
    BSRenderState_RestoreUserClipPlaneEnables(0);
    ClearRenderTarget();
    if (!reinterpret_cast<WaterPassTES*>(g_TES)->FUN_005f36f0() && enabled)
        BGSTerrainManager_EnableBlockVisibility();
    GetWaterRenderer()->SetBackgroundColor(saved);
    apWaterGroup->target = 0;
}
}  // namespace fnv_004eb220

NiRenderer* BSShaderManager_GetRenderer();
struct Texture197
{
    void* FUN_00b6b260();
    void* TESDataHandler_GetImpactDataSetList();
};
struct Handle197
{
    Texture197* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(Texture197*);
};
extern Handle197 g_011c7b44, g_011c7ad4, g_011c7cb8;
struct Bool197
{
    bool* FUN_00408d60();
};
extern Bool197 g_011c7c00, g_011c7c48;
struct Uint197
{
    unsigned int* Setting_Int();
};
extern Uint197 g_011c7c1c;
struct Manager197
{
    Texture197* BSTextureManager_BorrowRenderedTexture(NiRenderer*, int, int, int, int);
    void BSTextureManager_ReturnRenderedTexture(Texture197*);
};
Manager197* __stdcall BSShaderManager_GetTextureManager();
struct Node197
{
    void FUN_00450f90();
};
// Player global 0x011dea3c and 0x004eaf60 (+0x64A) identify PlayerCharacter; its shared header lacks this slot-0x74 overload.
struct WaterPlayerSceneAccess
{
    virtual void actor0();
    virtual void actor1();
    virtual void actor2();
    virtual void actor3();
    virtual void actor4();
    virtual void actor5();
    virtual void actor6();
    virtual void actor7();
    virtual void actor8();
    virtual void actor9();
    virtual void actor10();
    virtual void actor11();
    virtual void actor12();
    virtual void actor13();
    virtual void actor14();
    virtual void actor15();
    virtual void actor16();
    virtual void actor17();
    virtual void actor18();
    virtual void actor19();
    virtual void actor20();
    virtual void actor21();
    virtual void actor22();
    virtual void actor23();
    virtual void actor24();
    virtual void actor25();
    virtual void actor26();
    virtual void actor27();
    virtual void actor28();
    virtual void actor29();
    virtual void actor30();
    virtual void actor31();
    virtual void actor32();
    virtual void actor33();
    virtual void actor34();
    virtual void actor35();
    virtual void actor36();
    virtual void actor37();
    virtual void actor38();
    virtual void actor39();
    virtual void actor40();
    virtual void actor41();
    virtual void actor42();
    virtual void actor43();
    virtual void actor44();
    virtual void actor45();
    virtual void actor46();
    virtual void actor47();
    virtual void actor48();
    virtual void actor49();
    virtual void actor50();
    virtual void actor51();
    virtual void actor52();
    virtual void actor53();
    virtual void actor54();
    virtual void actor55();
    virtual void actor56();
    virtual void actor57();
    virtual void actor58();
    virtual void actor59();
    virtual void actor60();
    virtual void actor61();
    virtual void actor62();
    virtual void actor63();
    virtual void actor64();
    virtual void actor65();
    virtual void actor66();
    virtual void actor67();
    virtual void actor68();
    virtual void actor69();
    virtual void actor70();
    virtual void actor71();
    virtual void actor72();
    virtual void actor73();
    virtual void actor74();
    virtual void actor75();
    virtual void actor76();
    virtual void actor77();
    virtual void actor78();
    virtual void actor79();
    virtual void actor80();
    virtual void actor81();
    virtual void actor82();
    virtual void actor83();
    virtual void actor84();
    virtual void actor85();
    virtual void actor86();
    virtual void actor87();
    virtual void actor88();
    virtual void actor89();
    virtual void actor90();
    virtual void actor91();
    virtual void actor92();
    virtual void actor93();
    virtual void actor94();
    virtual void actor95();
    virtual void actor96();
    virtual void actor97();
    virtual void actor98();
    virtual void actor99();
    virtual void actor100();
    virtual void actor101();
    virtual void actor102();
    virtual void actor103();
    virtual void actor104();
    virtual void actor105();
    virtual void actor106();
    virtual void actor107();
    virtual void actor108();
    virtual void actor109();
    virtual void actor110();
    virtual void actor111();
    virtual void actor112();
    virtual void actor113();
    virtual void actor114();
    virtual void actor115();
    virtual Node197* GetNode(int);
    bool PlayerCharacter_Is3rdPerson();
};
extern WaterPlayerSceneAccess* g_011dea3c;
struct RendererOps197
{
    void NiRenderer_SetScreenSpaceCameraData(void*);
    void SetFromCamera(Texture197*);
};
struct Height197
{
    float FUN_0045cd80();
};
struct Player197
{
    int FUN_005f36f0();
    Height197* FUN_004fd3e0();
};
struct System197
{
    void MTRenderingSystem_WaitOnThreadStage(int, int);
};
System197* FUN_004ea970();
extern int g_011c7a6c;
void BSRenderedTexture_StartOffscreen(int, void*);
void FUN_00b6c0d0(Texture197*, Texture197*, int);
void FUN_00b6b790();
struct Plane197
{
    NiPoint3 clearColor;
    float constant;
    Plane197(const NiPoint3&, const NiPoint3&);
    float FUN_0084d030(int) const;
    const NiPoint3& FUN_006815c0() const;
};
struct Param197
{
    unsigned int a, b, c, d;
    Param197();
    ~Param197();
    void ImageSpaceTexture_SetTexture(Texture197*);
};
struct EffectParam197
{
    unsigned int a, b, c, d, e, f, g, h, i;
    EffectParam197();
    ~EffectParam197();
};
struct Effect197
{
    void SetAccumulatorAt(unsigned int, Param197*, int);
};
struct Effects197
{
    Effect197* GetEffect_004ebbc0(int);
    void ImageSpaceManager_RenderEffect(unsigned int, NiRenderer*, Texture197*, Texture197*, EffectParam197*, bool);
};
Effects197* BSShaderManager_GetImageSpaceManager();
extern float DAT_012003c4;
struct Water197
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    bool enabled;
    void TESWaterSystem_SetClipPlane(NiColorA);
    void UpdateWaterRendering();
};
// @fnv 0x004eb540
// pdb: TESWaterSystem::MTRenderWorldReflectionTexture | TESWater.obj | debug, object-file gap fill, medium
// pdb locals: newClearColor, bLOD, waterplane, tempMemContext, n, oldClearColor, p, iblur, eblur, kparam, pblur, kblurtexture
void Water197::UpdateWaterRendering()
{
    AutoMemContext normal(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                          0x10b8);
    if (!TESWaterSystem_GetUseWaterShader() || !g_011c7b44.Modelloader_GetReferencedThis())
        return;
    NiColorA oldColor(0.0f, 0.0f, 0.0f, 0.0f);
    BSShaderManager_GetRenderer()->GetBackgroundColor(reinterpret_cast<NiVector4*>(&oldColor));
    NiColorA plane = oldColor;
    plane.a = 0.0f;
    BSShaderManager_GetRenderer()->SetBackgroundColor(reinterpret_cast<NiVector4*>(&plane));
    if (!g_011c7ad4.Modelloader_GetReferencedThis())
        g_011c7ad4.FUN_0066b0d0(BSShaderManager_GetTextureManager()->BSTextureManager_BorrowRenderedTexture(BSShaderManager_GetRenderer(), 9, 0, 0, 0));
    bool memory = (unsigned char)BGSTerrainManager_GetCurrentWorldHasLOD() && !*g_011c7c00.FUN_00408d60();
    if (!((Player197*)DAT_011dea10)->FUN_005f36f0() && memory)
        BGSTerrainManager_DisableBlockVisibility();
    BSRenderedTexture_StartOffscreen(7, g_011c7ad4.Modelloader_GetReferencedThis()->FUN_00b6b260());
    ((RendererOps197*)NiXenonRenderer_GetRenderer())->NiRenderer_SetScreenSpaceCameraData(g_011c7b44.Modelloader_GetReferencedThis()->TESDataHandler_GetImpactDataSetList());
    FUN_004ea970()->MTRenderingSystem_WaitOnThreadStage(1, g_011c7a6c + 1);
    if (enabled && g_011dea3c->PlayerCharacter_Is3rdPerson())
        ((Node197*)g_011dea3c->GetNode(0))->FUN_00450f90();
    NiPoint3 clearColor(0.0f, 0.0f, 1.0f);
    NiPoint3 point(0.0f, 0.0f, ((Player197*)DAT_011dea10)->FUN_004fd3e0()->FUN_0045cd80());
    Plane197 toggle(clearColor, point);
    ((RendererOps197*)NiXenonRenderer_GetRenderer())->SetFromCamera(g_011c7b44.Modelloader_GetReferencedThis());
    TESWaterSystem_SetClipPlane(
        NiColorA(toggle.FUN_006815c0().x, toggle.FUN_006815c0().y, toggle.FUN_006815c0().z, -toggle.FUN_0084d030(0)));
    UpdateSpawnedObjectFlags(1, 0, 0, 0, 0, 0, 0);
    FUN_00b6c0d0(g_011c7b44.Modelloader_GetReferencedThis(), g_011c7cb8.Modelloader_GetReferencedThis(), 0);
    BSRenderState_RestoreUserClipPlaneEnables(0);
    FUN_00b6b790();
    if (!((Player197*)DAT_011dea10)->FUN_005f36f0() && memory)
        BGSTerrainManager_EnableBlockVisibility();
    BSShaderManager_GetRenderer()->SetBackgroundColor(reinterpret_cast<NiVector4*>(&oldColor));
    g_011c7b44.FUN_0066b0d0(0);
    if (*g_011c7c48.FUN_00408d60())
    {
        Texture197* index = BSShaderManager_GetTextureManager()->BSTextureManager_BorrowRenderedTexture(BSShaderManager_GetRenderer(), 22, 0, 0, 0);
        Param197 texture;
        texture.ImageSpaceTexture_SetTexture(index);
        EffectParam197 effectParam;
        DAT_012003c4 = *g_011c7c1c.Setting_Int() + 1.0;
        unsigned int param = *g_011c7c1c.Setting_Int();
        unsigned int uiEffectIndex = param + 16;
        BSShaderManager_GetImageSpaceManager()->GetEffect_004ebbc0(uiEffectIndex)->SetAccumulatorAt(2, &texture, 0);
        BSShaderManager_GetImageSpaceManager()->ImageSpaceManager_RenderEffect(uiEffectIndex, BSShaderManager_GetRenderer(), g_011c7ad4.Modelloader_GetReferencedThis(),
                                     g_011c7ad4.Modelloader_GetReferencedThis(), &effectParam, true);
        BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(index);
    }
}

struct TextureOps
{
    void* GetGroup();
    void* GetData();
};
struct PtrWater
{
    TextureOps* Resolve();
    PtrWater& Assign(TextureOps*);
};
extern PtrWater waterSource, waterTarget, waterOther;
struct TesOps
{
    void* Interior();
    struct WorldOps* World();
};
struct WorldOps
{
    float Height() const;
};
extern TesOps* waterTes;
extern int waterFrame;
struct RenderOps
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

    virtual void SetColor(const NiColorA&);
    virtual void slot44();
    virtual void GetColor(NiColorA&);
    void SetData(void*);
    void SetTexture(TextureOps*);
};
RenderOps* RendererWater();
struct ManagerWater
{
    TextureOps* Create(RenderOps*, int, int, int, int);
};
ManagerWater* __stdcall ManagerWaterGet();
struct ThreadWater
{
    void Setup(int, int);
};
ThreadWater* ThreadWaterGet();
bool TESWaterSystem_GetUseWaterShader();
char BGSTerrainManager_GetCurrentWorldHasLOD();
void BGSTerrainManager_DisableBlockVisibility();
void BGSTerrainManager_EnableBlockVisibility();
void TargetWater(unsigned, void*);
void DrawWater(int, int, int, int, int, int, int);
void CopyWater(TextureOps*, TextureOps*, int);
void BSRenderState_RestoreUserClipPlaneEnables(int);
void EndWater();
struct PlaneWater : NiPlane
{
    const NiPoint3& Normal() const;
};
struct WaterPass
{
    void SetWaterColorParameter(NiColorA, int);
    void TESWaterSystem_MTRenderSkyReflectionTexture();
};
// Saves the renderer color, creates the water target if missing, sets water data and texture, draws and copies the water, then restores the color.
// @fnv 0x004ebbe0
// src: COMMUNITY 0x004ebbe0
// pdb: TESWaterSystem::MTRenderSkyReflectionTexture | TESWater.obj | retail, upstream name already matches, high
// pdb locals: newClearColor, bLOD, waterplane, tempMemContext, n, oldClearColor, p
void WaterPass::TESWaterSystem_MTRenderSkyReflectionTexture()
{
    AutoMemContext context2(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                            0x1114);
    if (!TESWaterSystem_GetUseWaterShader() || !waterSource.Resolve())
        return;
    NiColorA oldColor(0, 0, 0, 0);
    RendererWater()->GetColor(oldColor);
    NiColorA newColor3 = oldColor;
    newColor3.a = 0;
    RendererWater()->SetColor(newColor3);
    if (!waterTarget.Resolve())
        waterTarget.Assign(ManagerWaterGet()->Create(RendererWater(), 9, 0, 0, 0));
    unsigned char enabled2 = BGSTerrainManager_GetCurrentWorldHasLOD();
    if (!waterTes->Interior() && enabled2)
        BGSTerrainManager_DisableBlockVisibility();
    TargetWater(7, waterTarget.Resolve()->GetGroup());
    ((RenderOps*)NiXenonRenderer_GetRenderer())->SetData(waterSource.Resolve()->GetData());
    ThreadWaterGet()->Setup(1, waterFrame + 1);
    NiPoint3 normal(0, 0, 1);
    NiPoint3 point(0, 0, waterTes->World()->Height());
    NiPlane plane(normal, point);
    ((RenderOps*)NiXenonRenderer_GetRenderer())->SetTexture(waterSource.Resolve());
    SetWaterColorParameter(NiColorA(((PlaneWater&)plane).Normal().x, ((PlaneWater&)plane).Normal().y,
                                           ((PlaneWater&)plane).Normal().z, -plane.FUN_0084d030()),
                           0);
    DrawWater(1, 0, 0, 0, 0, 0, 0);
    CopyWater(waterSource.Resolve(), waterOther.Resolve(), 0);
    BSRenderState_RestoreUserClipPlaneEnables(0);
    EndWater();
    if (!waterTes->Interior() && enabled2)
        BGSTerrainManager_EnableBlockVisibility();
    RendererWater()->SetColor(oldColor);
    waterSource.Assign(0);
}

namespace fnv_004ebef0 {
struct CellFlag074
{
    bool TESObjectCELL_GetAttached();
};
struct Update074
{
    float time;
    bool controllers;
    bool threading;
    int frame;
    void FUN_0043d410(float, bool, bool);
};

struct Ref074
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
    virtual NiAVObject* Get3D();
    void* FUN_008d6f30();
    void* BGSSaveFormBuffer_GetForm();
    struct Extra074* BSFile_GetDevice();
};
struct Cell074
{
    NiAVObject* TESObjectCELL_GetLandNode(unsigned int);
};
struct Extra074
{
    struct Link074* ExtraDataList_GetReflectedRefs();
};
struct LinkData074
{
    Ref074* ref;
    unsigned int flags;
};
struct Link074
{
    bool FUN_008256d0();
    LinkData074** FUN_006815c0();
    Link074* FUN_00726070();
};
struct List074
{
    void* Modelloader_GetReferencedThis();
    Ref074*& NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(void*&);
    void* DereferenceIfNotNull(void*);
    Ref074*& AddEight(void*);
    int unk00, unk04, unk08;
};
struct PtrWaterObject074
{
    NiAVObject* p;
    NiAVObject* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(NiAVObject*);
    void FUN_006e5cc0(PtrWaterObject074&);
};
struct PtrNiCamera074
{
    NiCamera* p;
    NiCamera* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(NiCamera*);
};
struct PtrBSShaderAccumulator
{
    BSShaderAccumulator* p;
    BSShaderAccumulator* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(BSShaderAccumulator*);
};
struct Array074
{
    int unk00, unk04, unk08;
    void NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(void* const&);
};
struct Map074
{
    int unk00, unk04, unk08, unk0c;
    bool FUN_00853130(Ref074*, Ref074*&);
    void FUN_00844700(Ref074*, Ref074*);
};
struct Property074
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
    int unke4;
    int unke8;
    int unkec;
    int unkf0;
    int unkf4;
    int unkf8;
    int unkfc;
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
    PtrWaterObject074 object;
};
struct State074
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    List074 refs;
    List074 otherRefs;
    List074 actors;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    Array074 nodes;
    Array074 actorNodes;
    int unk94;
    PtrBSShaderAccumulator accumulator;
    int unk9c;
    int count;
    int unka4;
    PtrNiCamera074 camera;
};
struct Render074
{
    void MTRenderingSystem_AddAccumTask(NiCamera*, int, int, Array074*, Array074*, BSShaderAccumulator*, int, int, int);
    void MTRenderingSystem_SetThreadStage(int, int);
};
struct Texture074
{
    NiAVObject* BSTextureManager_BorrowRenderedTexture(int, int, int, int);
};
struct Grid074
{
    Cell074** GetGridCell_00457050(unsigned int, unsigned int);
};
struct Object074
{
    bool FUN_004e32e0();
    bool FUN_004e32a0();
    bool FUN_004ec7e0();
    bool BGSPlaceableWater_IsAutomaticWater();
};
struct Player074
{
    bool PlayerCharacter_Is3rdPerson();
};
extern char DAT_0102301c[];
extern PtrWaterObject074 DAT_011c7b68;

extern Player074* DAT_011dea3c;

void* __cdecl FUN_00450b80(int);
void* __cdecl BSShaderManager_GetRenderer();
Texture074* __stdcall BSShaderManager_GetTextureManager(void*);
Render074* FUN_004ea970();
struct Owner074
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    Map074 seen;
    NiAVObject* TESWaterSystem_GetWaterGeometry(Ref074*);
    bool TESWaterSystem_IsWaterNodeVisible(Ref074*, NiCamera*);
    void RenderWaterRefs(NiCamera*, State074*);
};
// @fnv 0x004ebef0
// pdb: TESWaterSystem::MTSetupSelectiveDepthTexture | TESWater.obj | debug, object-file run extension, low
// pdb params: apCamera, apWaterGroup
// pdb locals: UpdateData, brenderActors, brenderLand, tempMemContext, iter, pref, pobj, pkWaterProp, pprop, pwater, plist, next, wateriter, x, y, pcell, pgridcell, iquad, pnode, pawlist
void Owner074::RenderWaterRefs(NiCamera* camera, State074* state)
{
    void* position;
    {
        AutoMemContext memory(MEM_CONTEXT_MEM_CONTEXT_WATER, true, DAT_0102301c, 0x114f);
        {
            bool didGrid;
            bool didActors;
            {
                Update074 update;
                if (!TESWaterSystem_GetUseWaterShader() || !camera)
                    return;
                state->camera.FUN_0066b0d0(new NiCamera);
                state->camera.Modelloader_GetReferencedThis()->NiAVObject_SetTranslate(camera->NiAVObject_GetWorldTranslate());
                state->camera.Modelloader_GetReferencedThis()->SetRotate_0043fa80(&camera->NiAVObject_GetWorldRotate());
                state->camera.Modelloader_GetReferencedThis()->NiAVObject_SetScale(camera->NiAVObject_GetWorldScale());
                state->camera.Modelloader_GetReferencedThis()->NiCamera_SetMaxFarNearRatio(camera->GetMaxFarNearRatio());
                state->camera.Modelloader_GetReferencedThis()->FUN_00a6faf0(camera->GetViewFrustum());
                update.FUN_0043d410(0.0f, false, false);
                state->camera.Modelloader_GetReferencedThis()->NiAVObject_Update(reinterpret_cast<NiUpdateData&>(update));
                if (!state->accumulator.Modelloader_GetReferencedThis())
                    state->accumulator.FUN_0066b0d0(new WaterAccumulatorAllocation(99, 1, 759));
                state->accumulator.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetShadowSceneNode(FUN_00450b80(0));
                state->accumulator.Modelloader_GetReferencedThis()->BSShaderAccumulator_SetRenderWaterDepth(true);
                state->accumulator.Modelloader_GetReferencedThis()->StartAccumulating(state->camera.Modelloader_GetReferencedThis());
                state->accumulator.Modelloader_GetReferencedThis()->SetAccumulate(true);
                if (!DAT_011c7b68.Modelloader_GetReferencedThis())
                    DAT_011c7b68.FUN_0066b0d0(BSShaderManager_GetTextureManager(BSShaderManager_GetRenderer())->BSTextureManager_BorrowRenderedTexture(17, 0, 0, 0));
                didActors = false;
                didGrid = false;
                position = state->refs.Modelloader_GetReferencedThis();
                while (position)
                {
                    Ref074* ref = state->refs.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(position);
                    if (ref && ref->FUN_008d6f30() && ((CellFlag074*)ref->FUN_008d6f30())->TESObjectCELL_GetAttached())
                    {
                        NiAVObject* node = TESWaterSystem_GetWaterGeometry(ref);
                        Property074* property = 0;
                        if (node)
                        {
                            void* found = node->GetProperty(3);
                            property = (Property074*)found;
                        }
                        if (property && TESWaterSystem_IsWaterNodeVisible(ref, camera))
                        {
                            property->object.FUN_006e5cc0(DAT_011c7b68);
                            Object074* object = (Object074*)ref->BGSSaveFormBuffer_GetForm();
                            if (object->FUN_004e32e0())
                            {
                                if (object && object->FUN_004e32a0() && !didActors)
                                {
                                    didActors = true;
                                    for (unsigned int x = 0; x < *reinterpret_cast<unsigned int*>(reinterpret_cast<::Setting*>(&DAT_011c63cc)->Int()); x++)
                                    {
                                        for (unsigned int y = 0; y < *reinterpret_cast<unsigned int*>(reinterpret_cast<::Setting*>(&DAT_011c63cc)->Int()); y++)
                                        {
                                            Cell074** value = ((Grid074*)DAT_011dea10)->GetGridCell_00457050(x, y);
                                            Cell074* cell = *value;
                                            if (cell)
                                            {
                                                for (int i = 0; i < 4; i++)
                                                {
                                                    NiAVObject* child = (*value)->TESObjectCELL_GetLandNode(i);
                                                    state->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(static_cast<void*>(child));
                                                }
                                            }
                                        }
                                    }
                                }
                                if (object && object->FUN_004ec7e0() && !didGrid)
                                {
                                    didGrid = true;
                                    void* nextActor = state->actors.Modelloader_GetReferencedThis();
                                    void* actorPos = 0;
                                    while (nextActor)
                                    {
                                        actorPos = state->actors.DereferenceIfNotNull(nextActor);
                                        Ref074* actor = state->actors.AddEight(nextActor);
                                        if ((actor != (Ref074*)DAT_011dea3c ||
                                             (actor == (Ref074*)DAT_011dea3c && DAT_011dea3c->PlayerCharacter_Is3rdPerson())) &&
                                            actor->Get3D() && !seen.FUN_00853130(actor, actor))
                                        {
                                            state->actorNodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(actor->Get3D());
                                            seen.FUN_00844700(actor, actor);
                                        }
                                        nextActor = actorPos;
                                    }
                                }
                                Link074* link = ref->BSFile_GetDevice()->ExtraDataList_GetReflectedRefs();
                                while (link && !link->FUN_008256d0())
                                {
                                    if ((*link->FUN_006815c0())->flags & 2)
                                    {
                                        Ref074* linked = (*link->FUN_006815c0())->ref;
                                        if (linked->Get3D() && !seen.FUN_00853130(linked, linked))
                                        {
                                            state->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(linked->Get3D());
                                            seen.FUN_00844700(linked, linked);
                                        }
                                    }
                                    link = link->FUN_00726070();
                                }
                                void* otherPos;
                                void* otherNext;
                                otherNext = state->otherRefs.Modelloader_GetReferencedThis();
                                otherPos = 0;
                                while (otherNext)
                                {
                                    otherPos = state->refs.DereferenceIfNotNull(otherNext);
                                    if (otherNext)
                                    {
                                        Ref074* other = state->otherRefs.AddEight(otherNext);
                                        if (other->Get3D() && !seen.FUN_00853130(other, other))
                                        {
                                            state->actorNodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(other->Get3D());
                                            seen.FUN_00844700(other, other);
                                        }
                                    }
                                    otherNext = otherPos;
                                }
                                if (object && object->BGSPlaceableWater_IsAutomaticWater())
                                {
                                    Link074* special = (Link074*)TESObjectCELL_GetAutoWaterRefractList();
                                    while (special && !special->FUN_008256d0())
                                    {
                                        Ref074* entry = (Ref074*)*special->FUN_006815c0();
                                        if (entry && entry->Get3D() && !seen.FUN_00853130(entry, entry))
                                        {
                                            state->nodes.NiTPointerListBase_NiTPointerAllocator_unsigned_int_unsigned_int_AddHead(entry->Get3D());
                                            seen.FUN_00844700(entry, entry);
                                        }
                                        special = special->FUN_00726070();
                                    }
                                }
                            }
                        }
                    }
                }
                FUN_004ea970()->MTRenderingSystem_AddAccumTask(state->camera.Modelloader_GetReferencedThis(), 0, 0, &state->nodes, &state->actorNodes,
                                             state->accumulator.Modelloader_GetReferencedThis(), 0, state->count + 1, 0);
                FUN_004ea970()->MTRenderingSystem_SetThreadStage(0, state->count + 1);
            }
        }
    }
}
}  // namespace fnv_004ebef0

namespace fnv_004ec800 {
struct Plane
{
    // A plane stores four scalar coefficients; Normal() views the first three.
    float coefficients[4];
    float Distance() const;
    const NiPoint3& Normal() const;
};
struct Camera
{
    float Width();
    float Height();
};
struct Texture
{
    void* Group();
};
struct SmartTexture
{
    Texture* object;
    operator Texture*() const;
    SmartTexture& operator=(Texture*);
};
struct SmartAccum
{
    BSShaderAccumulator* object;
    operator BSShaderAccumulator*() const;
};
struct WaterPass
{
    Camera* camera;
    Plane reflect;
    Plane refract;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    SmartAccum accumulator;
    int unk9c;
    int count;
    int unka4;
    SmartTexture target;
};
struct Renderer
{
    void UseGroup(void*);
    void UseTexture(Texture*);
};
struct RenderHelper
{
    void Setup(int, int);
};

extern Setting g_011c7c10;
extern NiPoint2 DAT_011f9614;
extern Plane DAT_011f9604;
bool TESWaterSystem_GetUseWaterShader();
Renderer* GetPassRenderer();
RenderHelper* FUN_004ea970();
void UpdateRendererStateCount(int, int);
void BSRenderState_SetStencilFunc(int, int, int, int);
void BSRenderState_SetStencilAction(int, int, int, int);
void BSRenderState_SetStencilWriteMask(int, int);
void UpdateSpawnedObjectFlags(int, int, int, int, int, int, int);
void CopyTexture(Texture*, BSShaderAccumulator*, int);
void BSRenderState_RestoreUserClipPlaneEnables(int);
struct Device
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
    virtual void State(int, int, int, int);
};
struct DeviceSource
{
    Device* DevicePtr();
};
struct DeviceManager
{
    DeviceSource* Source();
};
DeviceSource* BSShaderManager_GetRenderer();
void BSRenderState_RestoreStencilEnable(int);
void BSRenderState_UnlockRenderState(int);
struct WaterSetup
{
    void Apply(NiColorA, int);
    void TESWaterSystem_MTRenderSelectiveDepthTexture(WaterPass*, unsigned short);
};
// Sets up the renderer for a water pass, applies reflection/refraction planes and color, copies the target texture into the accumulator, and resets state.
// @fnv 0x004ec800
// src: COMMUNITY 0x004ec800
// pdb: TESWaterSystem::MTRenderSelectiveDepthTexture | TESWater.obj | retail, upstream name already matches, high
// pdb params: apWaterGroup, auReadMask
// pdb locals: tempMemContext
void WaterSetup::TESWaterSystem_MTRenderSelectiveDepthTexture(WaterPass* apWaterGroup, unsigned short auReadMask)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_WATER, true, "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\TESWater.cpp",
                           0x1209);
    if (!TESWaterSystem_GetUseWaterShader() || !(Texture*)apWaterGroup->target)
        return;
    GetPassRenderer()->UseGroup(((Texture*)apWaterGroup->target)->Group());
    FUN_004ea970()->Setup(1, apWaterGroup->count + 1);
    GetPassRenderer()->UseTexture(apWaterGroup->target);
    DAT_011f9614 = NiPoint2(apWaterGroup->camera->Width(), apWaterGroup->camera->Height());
    ((BSShaderAccumulator*)apWaterGroup->accumulator)->FUN_004a1040(14);
    UpdateRendererStateCount(1, 1);
    BSRenderState_SetStencilFunc(2, 255, auReadMask, 1);
    BSRenderState_SetStencilAction(0, 0, 0, 1);
    BSRenderState_SetStencilWriteMask(0, 1);
    GetPassRenderer()->UseTexture(apWaterGroup->target);
    DAT_011f9604 = apWaterGroup->reflect;
    Apply(NiColorA(apWaterGroup->refract.Normal().x, apWaterGroup->refract.Normal().y, apWaterGroup->refract.Normal().z,
                          -apWaterGroup->refract.Distance() + *g_011c7c10.Float()),
          0);
    UpdateSpawnedObjectFlags(1, 0, 0, 0, 0, 0, 0);
    CopyTexture(apWaterGroup->target, apWaterGroup->accumulator, 0);
    BSRenderState_RestoreUserClipPlaneEnables(0);
    BSShaderManager_GetRenderer()->DevicePtr()->State(0x98, 0, 0, 0);
    BSRenderState_RestoreStencilEnable(1);
    BSRenderState_UnlockRenderState(10);
    BSRenderState_UnlockRenderState(11);
    BSRenderState_UnlockRenderState(12);
    apWaterGroup->target = 0;
}
}  // namespace fnv_004ec800

namespace fnv_004ecb60 {
struct NiVisibleArray;
struct FUN_004a0eb0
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
    FUN_004a0eb0(NiVisibleArray*);
    void FUN_0041fd00(NiCamera*);
    void NiCullingProcess_SetFrustum(const NiFrustum&);
    void FUN_004a0f60();
    ~FUN_004a0eb0();
};
struct WaterPassRenderer
{
    void NiRenderer_SetScreenSpaceCameraData(void*);
    void SetFromCamera(NiCamera*);
};

extern bool DAT_011ff375;
void FUN_00b98380(int, int);
struct WaterRenderData
{
    unsigned int unk00;
    unsigned short count;
};
struct WaterGeometryData
{
    int FUN_008d8520();
};
struct WaterGeometry : SceneObject
{
    WaterGeometryData* CombatController_GetTarget();
};
struct WaterProperty : Property
{
    WaterRenderData* WaterShaderProperty_GetWaterPass(WaterGeometry*);
};
void BSBatchRenderer_RenderPassImmediately(void*, unsigned short, int, int, int);
struct WaterPass : Worker
{
    bool TESWaterSystem_IsWaterNodeVisible(Reference*, NiCamera*);
    void RenderWaterGroup(NiCamera*, WaterSurface*, int, unsigned short);
};
// Builds a temporary camera from camera, renders the water pass, then iterates group's references and renders water geometry with the given index.
// @fnv 0x004ecb60
// pdb: TESWaterSystem::RenderWaterGroupStencil | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apCamera, apWaterGroup, abClearAll, auWriteMask
// pdb locals: UpdateData, next, iter, refractionCamera, myCullingProcess, pref, pobj, pshader, pgeom, pprop, pkWaterProp, ppass
void WaterPass::RenderWaterGroup(NiCamera* camera, WaterSurface* group, int unused, unsigned short index)
{
    if (!TESWaterSystem_GetUseWaterShader() || !camera)
        return;
    DAT_011ff375 = true;
    FUN_00b98380(0, 1);
    NiCamera h;
    h.NiAVObject_SetTranslate(camera->NiAVObject_GetWorldTranslate());
    h.SetRotate_0043fa80(&camera->NiAVObject_GetWorldRotate());
    h.NiAVObject_SetScale(camera->NiAVObject_GetWorldScale());
    reinterpret_cast<WaterPassRenderer*>(NiXenonRenderer_GetRenderer())->NiRenderer_SetScreenSpaceCameraData(h.TESDataHandler_GetImpactDataSetList());
    h.NiCamera_SetMaxFarNearRatio(camera->GetMaxFarNearRatio());
    h.FUN_00a6faf0(camera->GetViewFrustum());
    NiUpdateData s(0.0f, false, false);
    h.Update(static_cast<const NiUpdateData&>(s));
    FUN_004a0eb0 p(0);
    p.FUN_0041fd00(&h);
    reinterpret_cast<WaterPassRenderer*>(NiXenonRenderer_GetRenderer())->SetFromCamera(&h);
    p.NiCullingProcess_SetFrustum(h.GetViewFrustum());
    void* a = group->m_kWaterReferences.GetHeadPos();
    void* i = 0;
    while (a)
    {
        i = group->m_kWaterReferences.GetNextPos(a);
        if (a)
        {
            Reference* reference = reinterpret_cast<Reference*>(group->m_kWaterReferences.Get(a));
            if (reference && reference->FUN_008d6f30() && reference->FUN_008d6f30()->TESObjectCELL_GetAttached())
            {
                SceneObject* object = TESWaterSystem_GetWaterGeometry(reference);
                if (object)
                {
                    WaterGeometry* geometry = static_cast<WaterGeometry*>(object);
                    WaterGeometryData* data = geometry->CombatController_GetTarget();
                    if (data && data->FUN_008d8520() == 13)
                    {
                        Property* property = object->FUN_00a59d30(3);
                        WaterProperty* waterProperty = static_cast<WaterProperty*>(property);
                        waterProperty->unk84 = index;
                        if (TESWaterSystem_IsWaterNodeVisible(reference, camera) && waterProperty && waterProperty->WaterShaderProperty_GetWaterPass(geometry))
                        {
                            WaterRenderData* renderData = waterProperty->WaterShaderProperty_GetWaterPass(geometry);
                            BSBatchRenderer_RenderPassImmediately(renderData, renderData->count, 0, 0, 0);
                        }
                    }
                }
            }
        }
        a = i;
    }
    p.FUN_0041fd00(0);
    BSRenderState_RestoreColorWriteEnable(1);
    DAT_011ff375 = false;
}
}  // namespace fnv_004ecb60

#include "../../include/NiTMap.h"
#include "../../include/WaterZone.h"

class XL
{
  public:
    void* RemovePos(void*&);
};

extern bool __fastcall TESObjectREFR_QUnderwater(TESObjectREFR*);

class Helper57b240
{
  public:
    void TESObjectREFR_SetUnderwater(int);
};

class TESWaterSystem_Impl : public TESWaterSystem
{
  public:
    void TESWaterSystem_RemoveTESObjectFromAllAutoWaterGroups(TESObjectREFR* apObjectRef);
};

// @fnv 0x004e5fe0
// src: COMMUNITY 0x004e5fe0
// pdb: TESWaterSystem::RemoveTESObjectFromAllAutoWaterGroups | TESWater.obj | retail, upstream name already matches, high
// pdb params: apObjectRef
// pdb locals: bFound, next, pwatergroup, iter, pwaterZoneMap, bcanremove, mapiter, icount, pzoneref, iterwat, nextwat, pzone, pref, bFoundObj, nextobj, iterobj, pobjref, pdata
void TESWaterSystem_Impl::TESWaterSystem_RemoveTESObjectFromAllAutoWaterGroups(TESObjectREFR* apObjectRef)
{
    auto* map = apObjectRef->GetExtraData()->GetWaterZoneMap();
    {
        void* a;
        a = m_kWaterZoneList.GetHeadPos();
        void* n;
        n = 0;
        bool b;
        b = false;
        WaterSurface* kIter;
        kIter = 0;
        {
            while (a != 0 && !b)
            {
                n = m_kWaterZoneList.GetNextPos(a);
                if (a)
                {
                    bool pObj;
                    pObj = true;
                    kIter = m_kWaterZoneList.Get(a);
                    if (map)
                    {
                        for (void* pos = map->GetFirstPos(); pos && pObj; )
                        {
                            WaterZone* zone;
                            int count;
                            map->GetNext(pos, zone, count);
                            // PC 004e609b uses the embedded node (+4) and reads its
                            // reference (+0xc), not a group pointer or an allocation.
                            auto* reference = zone->reference;
                            auto& refs = kIter->m_kWaterReferences;
                            for (void* item = refs.GetHeadPos(); item; )
                            {
                                void* next = refs.GetNextPos(item);
                                if (refs.Get(item) == reference)
                                {
                                    pObj = false;
                                    break;
                                }
                                item = next;
                            }
                        }
                        if (!pObj)
                            continue; // 004e611a returns to 004e601b without advancing.
                    }
                    if (pObj)
                    {
                        void* nextPos;
                        if (apObjectRef->IsActor())
                            nextPos = ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x3c))->GetHeadPos();
                        else
                            nextPos = ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x30))->GetHeadPos();
                        void* ptr;
                        ptr = 0;
                        void* nextPos38;
                        nextPos38 = 0;
                        bool val;
                        val = false;
                        while (nextPos && !val)
                        {
                            if (apObjectRef->IsActor())
                                ptr = ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x3c))
                                          ->GetNextPos(nextPos);
                            else
                                ptr = ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x30))
                                          ->GetNextPos(nextPos);
                            if (nextPos)
                            {
                                TESObjectREFR* item44;
                                item44 = 0;
                                if (apObjectRef->IsActor())
                                    item44 =
                                        ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x3c))->Get(nextPos);
                                else
                                    item44 =
                                        ((NiTPointerList<TESObjectREFR*>*)((char*)kIter + 0x30))->Get(nextPos);
                                if (item44 == apObjectRef)
                                {
                                    val = true;
                                    nextPos38 = nextPos;
                                }
                                nextPos = ptr;
                            }
                        }
                        if (val && nextPos38)
                        {
                            while (TESObjectREFR_QUnderwater(apObjectRef))
                            {
                                ((Helper57b240*)apObjectRef)->TESObjectREFR_SetUnderwater(0);
                            }
                            if (apObjectRef->IsActor())
                            {
                                ((XL*)((char*)kIter + 0x3c))->RemovePos(nextPos38);
                                unsigned int z;
                                z = 0;
                                if (((NiTPointerMap<unsigned int, unsigned int>*)((char*)this + 0x7c))
                                        ->GetAt((unsigned int)apObjectRef, z))
                                {
                                    ((NiTPointerMap<unsigned int, unsigned int>*)((char*)this + 0x7c))->RemoveAt((unsigned int)apObjectRef);
                                }
                            }
                            else
                            {
                                ((XL*)((char*)kIter + 0x30))->RemovePos(nextPos38);
                            }
                        }
                    }
                    a = n;
                }
            }
        }
    }
}

namespace s4e5e50 {

class Ref;

struct RefNode;

struct RefList
{
    int unk00;
    int unk04;
    int unk08;

    RefNode* Modelloader_GetReferencedThis();
    RefNode* DereferenceIfNotNull(RefNode* pkCurNode);
    Ref** AddEight(RefNode* pkCurNode);
    void FUN_0049f590(RefNode*& pkCurNode);
};

class Ref
{
  public:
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
    virtual bool IsActor();
};

struct Cell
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
    RefList m_kRefs;
    RefList m_kActors;
};

struct ReferenceIntegerMap
{
    bool FUN_00853130(Ref* pkRef, int* piValue);
    void RemoveKey(Ref* pkRef);
};

struct Owner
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
    ReferenceIntegerMap m_kActorMap;

    void TESWaterSystem_RemoveTESObjectFromWaterGroup(Ref* apObjectRef, Cell* apWaterGroup);
};

// Finds pkRef in pkCell's actor or reference list and removes it, also clearing its entry in m_kActorMap for actors.
// @fnv 0x004e5e50
// src: XBOX_RETAIL_PDB 0x004e5e50
// pdb: TESWaterSystem::RemoveTESObjectFromWaterGroup | TESWater.obj | retail, call graph, high
// pdb params: apWaterRef, apObjectRef, afWaterHeight
// pdb locals: pwatergroup
void Owner::TESWaterSystem_RemoveTESObjectFromWaterGroup(Ref* apObjectRef, Cell* apWaterGroup)
{
    RefNode* pkCurNode;
    if (apObjectRef->IsActor())
        pkCurNode = apWaterGroup->m_kActors.Modelloader_GetReferencedThis();
    else
        pkCurNode = apWaterGroup->m_kRefs.Modelloader_GetReferencedThis();
    RefNode* pkFollowing = 0;
    RefNode* pkMatch = 0;
    bool bFound = false;
    while (pkCurNode && !bFound)
    {
        if (apObjectRef->IsActor())
            pkFollowing = apWaterGroup->m_kActors.DereferenceIfNotNull(pkCurNode);
        else
            pkFollowing = apWaterGroup->m_kRefs.DereferenceIfNotNull(pkCurNode);
        if (pkCurNode)
        {
            Ref* pkItem = 0;
            if (apObjectRef->IsActor())
                pkItem = *apWaterGroup->m_kActors.AddEight(pkCurNode);
            else
                pkItem = *apWaterGroup->m_kRefs.AddEight(pkCurNode);
            if (pkItem == apObjectRef)
            {
                bFound = true;
                pkMatch = pkCurNode;
            }
            pkCurNode = pkFollowing;
        }
    }
    if (bFound && pkMatch)
    {
        if (apObjectRef->IsActor())
        {
            apWaterGroup->m_kActors.FUN_0049f590(pkMatch);
            int iValue = 0;
            if (m_kActorMap.FUN_00853130(apObjectRef, &iValue))
                m_kActorMap.RemoveKey(apObjectRef);
        }
        else
        {
            apWaterGroup->m_kRefs.FUN_0049f590(pkMatch);
        }
    }
}

}

struct Big
{
    int m_data[9];
};

struct Holder
{
    char pad[0x44];
    Big m_big;
    Big* CopyBig(Big* out);
};

// Copies the m_big member into the out parameter and returns out.
// @fnv 0x004e75d0
Big* Holder::CopyBig(Big* out)
{
    *out = m_big;
    return out;
}

struct WaterForm3590
{
    unsigned int FUN_004f9bf0();
    unsigned int DialoguePackage_GetActorStartedConversation();
    unsigned int FUN_008d80e0();
    float Explosion_GetRadius();
    float NiAVObject_GetWorldScale();
    float GetOpacity_00580100();
    float GetField11C();
    float GetFloatAtOffset9C();
    float GetFloatAt120();
    float GetField124Float();
    float GetFloatAtOffset128();
    float GetFloatAtOffset12C();
    float GetFieldE4Float();
    float GetFieldDC();
    float FUN_00507b20();
    float Animation_GetGlobalTimeMultiplier();
    float Projectile_GetDistanceMoved();
    float FUN_009b88a0();
    float GetUnka4();
    float TESWaterForm_GetFogScale();
    float GetMoveSpeed_009442a0();
    float Sky_GetFlash();
    float TESWaterForm_GetDepthY();
};
struct WaterMaterial125
{
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void vfn_c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual unsigned short GetPassCount(int);
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    unsigned char unk60, unk61, unk62;
    bool flag63;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    float distance74;
    float distance78;
    unsigned char unk7c, unk7d, unk7e;
    bool enabled;
    bool flag80, flag81, flag82, unk83;
    int unk84;
    NiColorA color88, color98, colora8;
    float valueb8;
    float valuebc;
    float valuec0;
    float valuec4;
    float valuec8;
    float valuecc;
    float valued0;
    float valued4;
    float valued8;
    float valuedc;
    float valuee0;
    float valuee4;
    float valuee8;
    float valueec;
    float valuef0;
    float valuef4;
    float valuef8;
    float valuefc;
    float value100;
    float value104;
    float value108;
    float value10c;
    float value110;
    float value114;
    float value118;
    float value11c;
    float value120;
    float value124;
    void BSShaderProperty_ClearRenderPasses();
};
struct Shader125
{
    int FUN_008d8520();
};
struct Scene125
{
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void vfn_c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void* AsGeometry();
    Shader125* CombatController_GetTarget();
    WaterMaterial125* FUN_00a59d30(int);
};
struct Ref125
{
    TESBoundObject* BGSSaveFormBuffer_GetForm();
};
struct Base125 : TESBoundObject
{
    bool BGSPlaceableWater_GetUnderwaterFog();
    bool GetReflectionEnabled();
    bool BGSPlaceableWater_GetRefractionEnabled();
    bool FUN_004e32e0();
    bool GetObjectTexCoordsEnabled();
};
struct Ptr125
{
    Scene125* Modelloader_GetReferencedThis();
};
struct Parent125
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    Ptr125 shader;
};
struct System125
{
    Scene125* TESWaterSystem_GetWaterGeometry(Ref125*);
    void TESWaterSystem_UpdateShader(Parent125*, Ref125*);
};
extern float DAT_011ff108;
bool TESWaterListener_GetUnderwater();
extern Setting g_011c7b6c, g_011c7c60, g_011c7bbc;
// For geometry with shader result 13, copies water form properties into its enabled water material and updates related flags.
// @fnv 0x004e3590
// src: COMMUNITY 0x004e3590
// pdb: TESWaterSystem::UpdateWaterShaderProperties | TESWater.obj | debug, object-file gap fill, medium
// pdb params: apWaterGroup, apRef
// pdb locals: pobj, pshader, pgeom, ptype, pwat, pprop, pkWaterProp, bdepth, brefract, breflect, color, pkWadingWaterProp
void System125::TESWaterSystem_UpdateShader(Parent125* parent, Ref125* reference)
{
    Scene125* geometry = TESWaterSystem_GetWaterGeometry(reference);
    if (geometry && geometry->AsGeometry())
    {
        Scene125* shader = geometry;
        Shader125* object = shader->CombatController_GetTarget();
        if (object && object->FUN_008d8520() == 13)
        {
            WaterMaterial125* property = geometry->FUN_00a59d30(3);
            WaterMaterial125* base = property;
            Base125* material = (Base125*)reference->BGSSaveFormBuffer_GetForm();
            WaterForm3590* water = reinterpret_cast<WaterForm3590*>(((const TESObject*)material)->GetAssociatedWaterForm());
            if (base && water && base->enabled)
            {
                unsigned int color = water->FUN_004f9bf0();
                base->color88 = NiColorA((unsigned char)(color & 255) / 255.0,
                                             (unsigned char)(((unsigned short)color >> 8) & 255) / 255.0,
                                             (unsigned char)((color >> 16) & 255) / 255.0, 1.0f);
                color = water->DialoguePackage_GetActorStartedConversation();
                base->color98 = NiColorA((unsigned char)(color & 255) / 255.0,
                                             (unsigned char)(((unsigned short)color >> 8) & 255) / 255.0,
                                             (unsigned char)((color >> 16) & 255) / 255.0, 1.0f);
                color = water->FUN_008d80e0();
                base->colora8 = NiColorA((unsigned char)(color & 255) / 255.0,
                                             (unsigned char)(((unsigned short)color >> 8) & 255) / 255.0,
                                             (unsigned char)((color >> 16) & 255) / 255.0, 1.0f);
                base->valueb8 = water->Explosion_GetRadius();
                base->valuebc = water->NiAVObject_GetWorldScale();
                base->valuec0 = water->GetOpacity_00580100();
                base->valuec4 = water->GetField11C();
                base->value118 = water->GetFloatAtOffset9C();
                base->value100 = water->GetFloatAt120();
                base->value104 = water->GetField124Float();
                base->valued0 = water->GetFloatAtOffset128();
                base->valued4 = water->GetFloatAtOffset12C();
                base->value11c = water->GetFieldE4Float();
                DAT_011ff108 = water->GetFieldDC();
                if (TESWaterSystem_GetPlayerUnderwater() || TESWaterListener_GetUnderwater())
                {
                    base->distance74 = water->FUN_00507b20();
                    base->distance78 = water->FUN_00507b20() - water->Animation_GetGlobalTimeMultiplier();
                    if (material->BGSPlaceableWater_GetUnderwaterFog())
                        base->value120 = water->Projectile_GetDistanceMoved();
                }
                else
                {
                    base->distance74 = water->FUN_009b88a0();
                    base->distance78 = water->FUN_009b88a0() - water->GetUnka4();
                    if (material->BGSPlaceableWater_GetUnderwaterFog())
                        base->value120 = water->TESWaterForm_GetFogScale();
                    else
                        base->value120 = 0.0f;
                }
                base->value124 = water->GetMoveSpeed_009442a0();
                {
                    bool flag81 = base->flag80;
                    bool flag63 = base->flag81;
                    bool flag80 = base->flag63;
                    base->flag80 = material->GetReflectionEnabled() && *g_011c7b6c.Bool();
                    base->flag81 = material->BGSPlaceableWater_GetRefractionEnabled() && *g_011c7c60.Bool();
                    base->flag63 = material->FUN_004e32e0() && *g_011c7bbc.Bool();
                    if (base->flag80 != flag81 || base->flag81 != flag63 || base->flag63 != flag80)
                    {
                        base->BSShaderProperty_ClearRenderPasses();
                        if (parent->shader.Modelloader_GetReferencedThis())
                        {
                            WaterMaterial125* nextMaterial = parent->shader.Modelloader_GetReferencedThis()->FUN_00a59d30(3);
                            WaterMaterial125* nextProperty = nextMaterial;
                            if (nextProperty->GetPassCount(0) > 0)
                                nextProperty->BSShaderProperty_ClearRenderPasses();
                        }
                    }
                }
                base->flag82 = material->GetObjectTexCoordsEnabled();
                if (water->Sky_GetFlash() == water->TESWaterForm_GetDepthY())
                {
                    base->valued8 = -1.0f;
                    base->valuedc = 0.0f;
                }
                else
                {
                    base->valued8 = water->Sky_GetFlash();
                    base->valuedc = water->TESWaterForm_GetDepthY();
                }
            }
        }
    }
}
