#define FNV64_NIPOINTER_INLINE_BODIES
#include <float.h>
#include "../../include/NiStream.h"
#include "fnv_d3d9_query.h"
#include "../../include/NiDX9Renderer.h"
#include "../../include/NiD3DShader.h"
#include "../../include/NiD3DShaderConstantMap.h"
#include <new>
#include "../../include/BSInstanceRendering.h"
#include "../../include/ShadowSceneLight.h"
#include "../../include/BSBatchRendererIndex.h"
#include "../../include/BSShaderStage.h"
#include "bsbatchrenderer_render_state.h"
#include "../../include/NiRTTI.h"
#include "../../include/BSShaderFactories.h"
#include "../../include/NiRect.h"
#include "../../include/NiFrustum.h"
#include "../../include/NiTListItem.h"
#include "../../include/NiTPointerListBase.h"
#include "accumulator_callbacks.h"
#include "../../include/NiGeometry.h"
#include "../../include/BSDismemberSkinInstance.h"

#include "../../include/NiObject.h"
#include "../../include/BSTextureManager.h"
#include "../../include/BSRenderedTexture.h"
#include "../../include/NiTPointerMap.h"
#include "../../include/NiColorA.h"
#include "bsshaderaccumulator_types.h"
#include "../../include/NiTexture.h"
#include "../../include/BSShaderLightingProperty.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/NiAVObject.h"
#include "../../include/NiAlphaProperty.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiGPUProgram.h"
#include "../../include/NiNode.h"
#include "../../include/NiRenderer.h"
#include "../../include/NiTMapBase.h"
#include "../../include/NiUpdateData.h"
#include "../../include/RecursiveSpinLock.h"
#include "../../include/BSShaderAccumulator.h"
#include "../../include/BSShaderManager.h"
#include "../../include/BSBatchRenderer.h"
#include "bsbatchrenderer_private.h"
#include "../../include/NiTListItem.h"


inline void NiRefObject::IncRefCount()
{
    InterlockedIncrement(reinterpret_cast<volatile long*>(&m_uiRefCount));
}
inline void NiRefObject::DecRefCount()
{
    if (InterlockedDecrement(reinterpret_cast<volatile long*>(&m_uiRefCount)) == 0)
        DeleteThis();
}
inline void NiGPUProgram::IncRefCount() throw() { NiRefObject::IncRefCount(); }
inline void NiGPUProgram::DecRefCount() throw() { NiRefObject::DecRefCount(); }

// offset-exact local views to dodge the task headers' mutually conflicting
// into the unit header and declare the methods on the real classes
// (BSShaderAccumulator, BSBatchRenderer__GeometryGroup).
struct GroupView
{
    unsigned char m_ucEntryType;
    void RenderGroup(bool bFlag);
};

// @fnv 0x00b639e0
// pdb: BSShaderAccumulator::RenderGeometryGroup | BSShaderAccumulator.obj | retail, call graph, medium
// pdb params: auiGeometryGroup, abAlphaPass
// pdb locals: i
void BSShaderAccumulator::SetShaderPassEnabled(unsigned int uiGroupIndex, bool bFlag)
{
    GroupView* pkGroup = reinterpret_cast<GroupView*>(pBatchRenderer[0]->pGeometryGroupsA[uiGroupIndex]);
    if (!pkGroup)
        return;
    if ((pkGroup->m_ucEntryType & 1u) > 0)
    {
        for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        {
            reinterpret_cast<GroupView*>(pBatchRenderer[i]->pGeometryGroupsA[uiGroupIndex])->RenderGroup(bFlag);
        }
    }
    else
    {
        RenderPassGroup(1, 0x2F1, bFlag, (int)uiGroupIndex);
    }
}

#include "MemoryManager.h"
#include "../../include/GO.h"
#include "../../include/NP.h"
#include "../../include/NiBound.h"

extern MemoryManager g_memoryManager;

typedef BSSimpleList<unsigned short> BSShaderAccumulatorPassIndexList;
FNV_STATIC_ASSERT(sizeof(BSShaderAccumulatorPassIndexList) == 8);
FNV_STATIC_ASSERT(offsetof(BSShaderAccumulatorPassIndexList, m_item) == 0);
FNV_STATIC_ASSERT(offsetof(BSShaderAccumulatorPassIndexList, m_pkNext) == 4);

// @fnv 0x00b64ec0
template <> void BSSimpleList<unsigned short>::RemoveAll()
{
    while (m_pkNext)
    {
        BSSimpleList<unsigned short>* next = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        BSSimpleList<unsigned short>* current = m_pkNext;
        if (current)
        {
            current->RemoveAll();
            g_memoryManager.Deallocate(current);
        }
        m_pkNext = next;
    }
    m_item = 0;
}

// Iterates over the active passes and calls RemoveAll on each pass's list.
// @fnv 0x00b65580
// pdb: BSShaderAccumulator::ClearActivePasses | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb locals: i
void BSShaderAccumulator::ClearActivePasses()
{
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        pBatchRenderer[i]->kActivePassIndexList.RemoveAll();
}

// @fnv 0x00b65550
// pdb: BSShaderAccumulator::SetupDepth | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apWorldCamera, ap1stPersonCamera, apCurRenderTarget
void BSShaderAccumulator::SetupDepth(NiCamera* apWorldCamera, NiCamera* ap1stPersonCamera, BSRenderedTexture*)
{
    SetupDepthCameras(apWorldCamera, ap1stPersonCamera);
}

thread_local unsigned BSBatchRendererIndex = 0;

#if !defined(_WIN64)
static_assert(offsetof(BSShaderAccumulator, m_pkCamera) == 0x08, "sorting camera");
static_assert(offsetof(BSShaderAccumulator, m_bSortByClosestPoint) == 0x31, "closest point flag");
static_assert(offsetof(BSShaderAccumulator, pBatchRenderer) == 0x174, "batch renderer slots");
static_assert(offsetof(BSShaderAccumulator, uiBatchRendererCount) == 0x18c, "batch renderer count");
#endif

// @fnv 0x00b63500
void BSShaderAccumulator::StartGroupingAlphas(const NiBound& bound, bool zPrepass)
{
    BSBatchRenderer* renderer = pBatchRenderer[BSBatchRendererIndex % uiBatchRendererCount];
    renderer->AddSortedGroup(bound, zPrepass, m_pkCamera, m_bSortByClosestPoint);
}


// @fnv 0x00b64e30
// src: COMMUNITY 0x00b64e30
void __fastcall BSShaderAccumulator_RenderBlendedDecals(BSShaderAccumulator* pAccumWIP)
{
    if (pAccumWIP->bRenderDecals && pAccumWIP->eRenderMode != 8)
    {
        float fVal = DAT_01200458;
        if (!DAT_011ad80f)
        {
            fVal = 0.0f;
        }
        BSRenderState_SetZWriteEnable(0, 1);
        BSRenderState_SetDepthBias(fVal, 1);
        pAccumWIP->SetShaderPassEnabled(2, true);
        pAccumWIP->SetShaderPassEnabled(3, true);
        --DAT_011ff9d8[1];
        BSRenderState_SetZWriteEnable(1, 0);
        --DAT_011ff9d8[3];
        BSRenderState_SetDepthBias(0.0f, 0);
    }
}



// Shared by insertion (0x00b65f60), visibility lookup (0x00b63680) and
// both release paths. The first 16 bytes are a copy, not a borrowed bound.
class ReferenceVolume
{
public:
    NiPoint3 center;
    float radius;
    unsigned int referenceID;
    RenderQuery* query;
    bool occluded;
    bool pending;
    bool runTest;
    unsigned int samples;

    static void* operator new(size_t bytes) noexcept
    {
        return g_memoryManager.Allocate(static_cast<unsigned int>(bytes));
    }
    static void operator delete(void* memory) noexcept { g_memoryManager.Deallocate(memory); }
    ~ReferenceVolume() { delete query; }
};

#ifndef _WIN64
constexpr bool queryVolumeLayout =
    sizeof(ReferenceVolume) == 0x20 && sizeof(RenderQuery) == 4 &&
    offsetof(ReferenceVolume, radius) == 0xc && offsetof(ReferenceVolume, referenceID) == 0x10 &&
    offsetof(ReferenceVolume, query) == 0x14 && offsetof(ReferenceVolume, occluded) == 0x18 &&
    offsetof(ReferenceVolume, pending) == 0x19 && offsetof(ReferenceVolume, runTest) == 0x1a &&
    offsetof(ReferenceVolume, samples) == 0x1c &&
    sizeof(NiTListItem<ReferenceVolume*>) == 12 &&
    offsetof(BSShaderAccumulator, ReferenceVolumeList) == 0x140 &&
    offsetof(BSShaderAccumulator, uiLastOcclusionRef) == 0x14c &&
    offsetof(BSShaderAccumulator, bLastOcclusionResult) == 0x150 &&
    offsetof(BSShaderAccumulator, bWaitingForSunQueury) == 0x40 &&
    offsetof(BSShaderAccumulator, pSunTests) == 0x48 &&
    offsetof(BSShaderAccumulator, usQueryCount) == 0x88 &&
    offsetof(BSShaderAccumulator, usQuerySize) == 0x8a &&
    offsetof(BSShaderAccumulator, ppOcclusionQuery) == 0x8c &&
    sizeof(BSShaderAccumulator::RenderQueryState) == 0x14;
static_assert(queryVolumeLayout, "PC bound and sun query fields");
#endif

static NiTListItem<ReferenceVolume*>* FindVolumeNode(const NiTPointerList<ReferenceVolume*>& volumes,
                                                     unsigned int referenceID)
{
    for (auto* node = volumes.m_pkHead; node; node = node->m_pkNext)
        if (node->m_element && node->m_element->referenceID == referenceID)
            return node;
    return nullptr;
}

static void ReleaseVolumeNode(NiTPointerList<ReferenceVolume*>& volumes, NiTListItem<ReferenceVolume*>* node)
{
    // Neither removal nor destruction polls a volume query. Return just the
    // three-word list node to the same shared pointer pool as 0x0043a010.
    delete node->m_element;
    node->m_element = nullptr;
    if (node->m_pkPrev)
        node->m_pkPrev->m_pkNext = node->m_pkNext;
    else
        volumes.m_pkHead = node->m_pkNext;
    if (node->m_pkNext)
        node->m_pkNext->m_pkPrev = node->m_pkPrev;
    else
        volumes.m_pkTail = node->m_pkPrev;
    volumes.m_kItemCount.Deallocate(node);
    --volumes.m_kItemCount.m_uiCount;
}

// @fnv 0x00b655b0
void BSShaderAccumulator::ClearAllBoundVolumes()
{
    while (ReferenceVolumeList.m_pkHead)
        ReleaseVolumeNode(ReferenceVolumeList, ReferenceVolumeList.m_pkHead);
}

// @fnv 0x00b63f10
bool BSShaderAccumulator::RegisterObject(NiGeometry* geometry)
{
    auto* skin = geometry->m_spSkinInstance.m_pObject;
    if (skin && skin->GetRTTI() == &BSDismemberSkinInstance::ms_kRTTI &&
        !static_cast<BSDismemberSkinInstance*>(skin)->bVisiblePartitions)
        return true;
    auto* shader = geometry->m_spShader;
    auto& state = geometry->m_PropertyState;
    auto* property = static_cast<BSShaderProperty*>(state.m_aspProps[3]);
    if (!shader || !property)
        return true;
    const unsigned mode = static_cast<unsigned>(eRenderMode);
    using namespace ShaderCallbacks;
    auto* callback = mode < ModeCount && registration[mode] ? registration[mode] : registration[0];
    return callback(this, geometry, &state, property, shader);
}

// PC links the new node after the previous tail (+10), not before the head.
// @fnv 0x00b65a90
// pdb: BSShaderAccumulator::RegisterObject_Interface | BSShaderAccumulator.obj | retail, object-file run extension, low
// pdb params: apAccumulator, apGeometry, apState, apShaderProp, apShader
// pdb locals: errormesg
bool __cdecl InsertNodeAtHead(BSShaderAccumulator* accumulator, NiGeometry* geometry,
                             NiPropertyState*, BSShaderProperty*, NiShader* shader)
{
    if (shader)
        accumulator->m_kItems.AddTail(geometry);
    return true;
}

// BSRenderStateManager_bsshaderaccumulator: local type (was include/BSRenderStateManager.h, which had no evidence of one real class); its methods are 0x00b97fa0 BSRenderState::SetAlphaBlendEnable, 0x00b98380 BSRenderState::SetColorWriteEnable
#include "../../include/BSRENDERSTATE_LOCK.h"

class BSRenderStateManager_bsshaderaccumulator
{
public:
    static void __cdecl SetDepthBufferEnabled(bool, BSRENDERSTATE_LOCK);
    static void __cdecl SetDepthBufferEnabled(bool, int);
    static void __cdecl SetColorWriteMask(unsigned int, BSRENDERSTATE_LOCK);
    static void __cdecl SetColorWriteMask(unsigned int, unsigned int);
};

// @fnv 0x00b65e80
// src: COMMUNITY 0x00b65e80
// pdb: BSShaderAccumulator::FinishAccumulating_Interface | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apAccumulator
void __cdecl BSShaderAccumulator_FinishAccumulating_Interface(BSShaderAccumulator* apAccumulator)
{
    if (apAccumulator->m_pkCamera)
    {
        apAccumulator->m_kItemsToSortAndRender = nullptr;
        apAccumulator->Sort();
        apAccumulator->RenderTiles();
        BSRenderStateManager_bsshaderaccumulator::SetDepthBufferEnabled(0, 0);
    }
}

// The PC inlines the debug cache lookup (011f9548 + 9 * 4) here.
// @fnv 0x00b55a10
// src: COMMUNITY 0x00b55a10
// pdb: BSShaderManager::RenderDebugTexture | BSShaderManager.obj | retail, upstream name already matches, high
// pdb locals: pNiShader, pDebugShader
void BSShaderManager_RenderDebugTexture()
{
    if (auto* shader = BSShaderManager::GetShader(9))
        BSShaderFactories::DrawDebugSlots(shader, nullptr);
}

// @fnv 0x00b63090
void BSShaderAccumulator::StopGroupingAlphas()
{
    pBatchRenderer[BSBatchRendererIndex % uiBatchRendererCount]->ReleaseGeometryGroups();
}

// @fnv 0x00b631d0
// pdb: BSShaderAccumulator::ClearAllQueries | BSShaderAccumulator.obj
void BSShaderAccumulator::ClearAllQueries()
{
    auto clear = [](RenderQuery*& query) {
        if (!query)
            return;
        unsigned unused = 0;
        query->GetResult(unused, true);
        delete query;
        query = nullptr;
    };

    // PC scans the full capacity (+0x8a), including holes, not the active count.
    for (unsigned i = 0; i < usQuerySize; ++i)
        clear(ppOcclusionQuery[i]);
    ClearSunQueries();

    // At 0x00b632df the PC rechecks the unchanged list count after advancing
    // the node. Stop at the tail as well: clearing a query never unlinks its volume.
    auto* node = ReferenceVolumeList.m_pkHead;
    for (unsigned remaining = ReferenceVolumeList.m_kItemCount.m_uiCount; node && remaining; --remaining)
    {
        auto* volume = node->m_element;
        node = node->m_pkNext;
        if (volume)
            clear(volume->query);
    }
    usQuerySize = usQueryCount = 0;
    delete[] ppOcclusionQuery;
    ppOcclusionQuery = nullptr;
}

// @fnv 0x00b63620
void BSShaderAccumulator::ClearSunQueries()
{
    for (auto& slot : pSunTests)
    {
        if (!slot.m_pRenderQuery)
            continue;
        unsigned int unused = 0;
        slot.m_pRenderQuery->GetResult(unused, true);
        delete slot.m_pRenderQuery;
        slot.m_pRenderQuery = nullptr;
        slot.m_bQueryPending = false;
    }
    bWaitingForSunQueury = false;
}

// 0x00872dd0 updates both flags in this order. PC storage starts zeroed.
bool DAT_011f9fc3 = false;
bool DAT_011f9fc4 = false;

// @fnv 0x00b63680
bool BSShaderAccumulator::CheckVolumeState(unsigned int referenceID, bool runQuery)
{
    if (referenceID == uiLastOcclusionRef)
        return bLastOcclusionResult;
    auto* node = FindVolumeNode(ReferenceVolumeList, referenceID);
    if (!node)
        return false;

    auto& volume = *node->m_element;
    if (volume.pending)
    {
        if (!runQuery)
            return volume.occluded;
        if (DAT_011f9fc3 && volume.query)
        {
            // PC 0xb636fb retries on 1, but its 0xc4edf0 wrapper returns 1
            // on S_OK. Use the actual HRESULT so a completed query cannot
            // spin forever and S_FALSE cannot publish unwritten sample data.
            unsigned int samples = 0;
            HRESULT status = S_FALSE;
            for (unsigned i = 0; i < 8 && status == S_FALSE; ++i)
                status = volume.query->GetData(samples, true);
            if (status == S_FALSE)
                return volume.occluded; // still pending: defer without caching
            if (status == S_OK)
            {
                volume.occluded = samples == 0;
                volume.samples = samples;
            }
            else
            {
                delete volume.query;
                volume.query = nullptr;
                volume.occluded = false;
                volume.samples = 999999;
            }
        }
        else if (DAT_011f9fc4)
        {
            volume.occluded = false;
            volume.samples = 999999;
        }
        volume.pending = false;
    }
    uiLastOcclusionRef = referenceID;
    bLastOcclusionResult = volume.occluded;
    return volume.occluded;
}

// @fnv 0x00b63a50
void BSShaderAccumulator::SortAlphaPasses()
{
    for (unsigned i = 0; i < uiBatchRendererCount; ++i)
        pBatchRenderer[i]->SortAlphaPasses(m_pkCamera, m_bSortByClosestPoint);
}

namespace fnv_00b65570 {
// @fnv 0x00b65570
// src: GUESS 0x00b65570 (confidence: medium)
void __fastcall BSShaderLightingProperty_ClearLights_Thunk(char* self, int unused)
{
    reinterpret_cast<BSShaderLightingProperty*>(self + 0xc)->ClearLights();
}
}  // namespace fnv_00b65570

// PC 0x00fb9930, descriptor at 0x011fa000.
const NiRTTI BSShaderAccumulator::ms_kRTTI("BSShaderAccumulator", &NiAlphaAccumulator::ms_kRTTI);

// @fnv 0x00b65a80
const NiRTTI* BSShaderAccumulator::GetRTTI() const
{
    return &ms_kRTTI;
}

// 0x0043b300 checks for null before walking the parent chain at 0x006532c0.
BSShaderAccumulator* BSShaderAccumulator::FromAccumulator(NiAccumulator* accumulator)
{
    for (const NiRTTI* type = accumulator ? accumulator->GetRTTI() : nullptr;
         type; type = type->m_pkBaseRTTI)
        if (type == &ms_kRTTI)
            return static_cast<BSShaderAccumulator*>(accumulator);
    return nullptr;
}

// @fnv 0x00b665a0
// src: COMMUNITY 0x00b665a0
// pdb: BSShaderAccumulator::FinishAccumulating_Standard | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apAccumulator
void __cdecl BSShaderAccumulator_FinishAccumulating_Standard(BSShaderAccumulator* apAccumulator)
{
    fnv_00b65ae0::BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(apAccumulator);
    fnv_00b65c60::BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(apAccumulator);
}

// @fnv 0x00b64f90
void BSShaderAccumulator::RenderTiles()
{
    BSBatchRenderer_EndPass();
    m_iCurrItem = m_iNumItems;
    while (m_iCurrItem)
    {
        auto* geometry = m_ppkItems[--m_iCurrItem];
        if (!geometry)
            break;
        kAlphaRenderPass.SetGeometry(geometry);
        BSBatchRenderer_RenderPassImmediately(&kAlphaRenderPass, kAlphaRenderPass.m_usShaderPassType, true, true, true);
    }
    (m_kItemsToSortAndRender ? m_kItemsToSortAndRender : &m_kItems)->RemoveAll();
    BSBatchRenderer_EndPass();
}


static_assert(sizeof(CRITICAL_SECTION) <= sizeof(BSShaderAccumulator::BSCPSharedCrit), "room lock storage");
static_assert(alignof(BSShaderAccumulator) >= alignof(CRITICAL_SECTION), "room lock alignment");
static_assert(offsetof(BSShaderAccumulator, BSCPSharedCrit) % alignof(CRITICAL_SECTION) == 0, "room lock offset");
static CRITICAL_SECTION* SharedRoomLock(BSShaderAccumulator& owner)
{
    return reinterpret_cast<CRITICAL_SECTION*>(owner.BSCPSharedCrit);
}

#include "accumulator_rooms.inl"

// @fnv 0x00b656e0
BSShaderAccumulator::~BSShaderAccumulator()
{
    for (unsigned i = 0; i < 4; ++i)
    {
        pRenderedGeometryCache[i].Reset();
        pRendered1stPersonGeometryCache[i].Reset();
    }
    // Unlike ClearAllQueries, this path only frees the slot array itself.
    // The volume and sun slots own their queries; destruction never polls.
    delete[] ppOcclusionQuery;
    ClearAllBoundVolumes();
    spBoundTestGeometry = static_cast<NiGeometry*>(nullptr);
    for (auto& test : pSunTests)
    {
        delete test.m_pRenderQuery;
        test.m_pRenderQuery = nullptr;
    }
    delete pInstanceRenderer;
    delete pBatchRenderer[0];
    delete pBatchRenderer[1];
    delete[] puicurrentPassA;
    delete[] picurrentBucketA;
    delete[] pbcurrentFirstPassA;
    delete[] pbcurrentActiveA;
    spShadowLight = static_cast<ShadowSceneLight*>(nullptr);
    kRoomSharedMap.RemoveAll();
    spWaterFogRenderTarget = static_cast<BSRenderedTexture*>(nullptr);
    ::DeleteCriticalSection(SharedRoomLock(*this));
    kAlphaRenderPass.ReleaseStorage();
    pVolumetricFogGeometry.m_kItemCount.DeallocateChain(pVolumetricFogGeometry.m_pkHead);
}

namespace fnv_00b65c60 {
using ::BSTextureManager;
void BSRenderedTexture_StartOffscreen(unsigned int, NiRenderTargetGroup*);
extern BSTextureManager* DAT_011f91a8;
extern ImageSpaceManager* DAT_011f91ac;
extern BSRenderedTexture* DAT_011f9438;
extern BSRenderedTexture* DAT_011f943c;
extern NiRenderer* DAT_011f9508;

// @fnv 0x00b65c60
// src: COMMUNITY 0x00b65c60
// pdb: BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apAccumulator
// pdb locals: prenderer, pktarget, irendersteps, pcam, pssnode, irender, pdebugnode, kcam, knrect, kfrustum, kupdatedata, fscale, kaspect, ichildcnt, i, pchild, pchildnode, igchildcnt, j, pgchild, prplist, uscount, pgeom, pprop
void __cdecl BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator* apAccumulator)
{
    if (apAccumulator->bWorldGeometry && apAccumulator->GetWaterRefractionPassWithinRange(0x288, 0x2ce))
    {
        if (DAT_011f9438)
        {
            BSRenderedTexture::EndAllAndResetRendererState();
            if (!DAT_011f943c)
                DAT_011f943c = DAT_011f91a8->CreateRenderTargetTexture(DAT_011f9508, 5, 0, 0, 0);
            DAT_011f91ac->RenderEffect(0x22, reinterpret_cast<GraphicsRenderer*>(DAT_011f9508),
                                       DAT_011f9438, DAT_011f943c, nullptr, true);
            BSRenderedTexture_StartOffscreen(0, DAT_011f9438->GetGroup());
        }
        DAT_011f9508->SetCurrentCamera(const_cast<NiCamera*>(apAccumulator->m_pkCamera));
    }
    apAccumulator->RenderPassGroup(0x288, 0x289, false, -1);
    apAccumulator->RenderPassGroup(0x28a, 0x2ab, false, -1);
    apAccumulator->RenderPassGroup(0x2ac, 0x2ce, false, -1);
    if (apAccumulator->bWorldGeometry)
    {
        DAT_011f91a8->AddRenderedTexture(DAT_011f943c);
        DAT_011f943c = 0;
    }
    apAccumulator->SetShaderPassEnabled(9, true);
    if (apAccumulator->bUnderWater)
        apAccumulator->RenderAlphaGeometry(true);
    else
        apAccumulator->RenderAlphaGeometry(false);
    BSRenderStateManager_bsshaderaccumulator::SetDepthBufferEnabled(false, 0);
    BSRenderStateManager_bsshaderaccumulator::SetDepthBufferEnabled(false, 0);
    apAccumulator->RenderPassGroup(0x2cf, 0x2d7, false, -1);
    apAccumulator->SetShaderPassEnabled(1, false);
}
}  // namespace fnv_00b65c60

NiNode* __cdecl BSShaderAccumulator_CreateRenderPassTree();
NiPointer<NiNode> g_renderPassTree; // 011fa008
bool g_captureRenderPassTree = false; // 011f9fc1

namespace fnv_00b65ae0 {
void __cdecl _FUN_00b98280(int, int, int, int, int, int, int);

// @fnv 0x00b65ae0
// src: XBOX_PDB 0x00b65ae0
// pdb: BSShaderAccumulator::FinishAccumulating_Standard_PreResolveDepth | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apAccumulator
// pdb locals: isaveaniso, prenderer
void __cdecl BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* apAccumulator)
{
    if (apAccumulator->m_pkCamera)
    {
        const int mode = apAccumulator->eRenderMode;
        if (mode == 8)
        {
            apAccumulator->RenderPassGroup(6, mode, false, -1);
            apAccumulator->RenderPassGroup(0x1d3, 0x1d6, false, -1);
            apAccumulator->ClearActivePasses();
            return;
        }
        if (mode == 7)
        {
            apAccumulator->RenderPassGroup(0x10, 0x13, false, -1);
            apAccumulator->RenderPassGroup(0x1c8, 0x1cb, false, -1);
            apAccumulator->ClearActivePasses();
            return;
        }
        apAccumulator->SetShaderPassEnabled(10, false);
        if (g_captureRenderPassTree && mode != 7)
        {
            g_renderPassTree = BSShaderAccumulator_CreateRenderPassTree();
            g_captureRenderPassTree = false;
        }
        if (apAccumulator->bWaterReflection)
        {
            apAccumulator->RenderPassGroup(1, 0x237, false, -1);
            _FUN_00b98280(0, 0, 0, 0, 0, 0, 0);
            apAccumulator->RenderPassGroup(0x238, 0x25b, false, -1);
            _FUN_00b98280(1, 0, 0, 0, 0, 0, 0);
        }
        else
        {
            apAccumulator->RenderPassGroup(1, 0x25b, false, -1);
        }
        unsigned int saved = BSStageState::maxAnisotropy;
        BSStageState::maxAnisotropy = 1;
        apAccumulator->SetShaderPassEnabled(0, false);
        BSStageState::maxAnisotropy = saved;
        BSShaderAccumulator_RenderBlendedDecals(apAccumulator);
        apAccumulator->RenderPassGroup(0x25c, 0x287, false, -1);
        apAccumulator->SortAlphaPasses();
        if (apAccumulator->bUnderWater)
            apAccumulator->RenderAlphaGeometry(false);
        else
            apAccumulator->RenderAlphaGeometry(true);
    }
}
}  // namespace fnv_00b65ae0






extern "C" __declspec(dllimport) void __stdcall _free(void*);


// These operations were inline in this unit in the original build.
inline NiUpdateData::NiUpdateData() {}

// Creates a NiNode named "RenderPasses", initializes a NiUpdateData with zeroed flags, updates the node, and returns it.
// @fnv 0x00b63420
// src: XBOX_RETAIL_PDB 0x00b63420
// pdb: BSShaderAccumulator::CreateRenderPassTree | BSShaderAccumulator.obj | retail, string-set bridge, high
// pdb locals: UpdateData, pbaseNode, i
NiNode* __cdecl BSShaderAccumulator_CreateRenderPassTree()
{
    NiUpdateData UpdateData;
    NiNode* pNode = new NiNode(0);
    int i = 0;

    {
        NiFixedString fixedString("RenderPasses");
        pNode->NiAVObject::SetName(fixedString);
    }

    UpdateData.fTime = 0.0f;
    UpdateData.pad1 = false;
    UpdateData.pad2 = false;
    UpdateData.pad3 = false;
    UpdateData.pad4 = false;
    UpdateData.pad5 = false;

    pNode->NiAVObject::Update(UpdateData);
    return pNode;
}

void __cdecl ShadowLightShader_EnableConstantsForPass(unsigned int);

// @fnv 0x00b64bf0
void BSShaderAccumulator::RenderGeometryPass(NiGeometry* geometry, unsigned int index, NiCamera* camera)
{
    if (bWaitingForSunQueury || index >= 3 || pSunTests[index].m_bQueryPending)
        return;

    auto& slot = pSunTests[index];
    auto* renderer = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
    if (!slot.m_pRenderQuery && renderer)
    {
        auto* query = new RenderQuery(renderer->pD3DDevice);
        if (query->Valid())
            slot.m_pRenderQuery = query;
        else
            delete query;
    }
    if (!slot.m_pRenderQuery)
    {
        slot.m_fQueryValue = 0.0f;
        slot.m_bQueryPending = false;
        slot.m_uiQueryResult = 0;
        return;
    }
    if (!renderer)
        return;

    auto* shader = static_cast<NiD3DShader*>(BSShaderManager::GetShader(1));
    ShadowLightShader_EnableConstantsForPass(9);
    shader->m_spVertexConstantMap.m_pObject->ResetShaderConstantMap();
    shader->m_spPixelConstantMap.m_pObject->ResetShaderConstantMap();
    if (FAILED(slot.m_pRenderQuery->Begin()))
        return;
    renderer->SetCurrentCamera(camera);
    BSShaderProperty::ShaderPassEntry pass(geometry, 9, true, 0, nullptr);
    BSBatchRenderer_RenderPassImmediately(&pass, 9, false, false, false);
    slot.m_bQueryPending = SUCCEEDED(slot.m_pRenderQuery->End());
    slot.m_uiQueryResult = 0;
}

struct FUN_00b65ec0_sub
{
    void Begin(unsigned int* id);
    void End();
};

struct FUN_00b65ec0_item
{
    char pad_00[0x2c];
    FUN_00b65ec0_sub sub;
};

class FUN_00b65ec0_cls
{
  public:
    char pad_000[0x174];
    FUN_00b65ec0_item* m_items[6];
    unsigned int m_uiItemCount;

    void Reset(unsigned int aePass, unsigned int aePassEnd, int abAlphaPass, int aeGroup);
    void BSShaderAccumulator_RenderScreenSplatter();
};

// Calls Begin on each item's sub with 0x2f0 and 0x2f1, then Reset, then End on each item's sub.
// @fnv 0x00b65ec0
// src: COMMUNITY 0x00b65ec0
// pdb: BSShaderAccumulator::RenderScreenSplatter | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb locals: i
void FUN_00b65ec0_cls::BSShaderAccumulator_RenderScreenSplatter()
{
    unsigned int a;
    unsigned int b;
    unsigned int i = 0;
    if (m_uiItemCount > 0)
    {
        a = 0x2f0;
        b = 0x2f1;
        do
        {
            m_items[i]->sub.Begin(&a);
            m_items[i]->sub.Begin(&b);
            ++i;
        } while (i < m_uiItemCount);
    }
    Reset(0x2f0, 0x2f1, 0, -1);
    for (i = 0; i < m_uiItemCount; ++i)
    {
        m_items[i]->sub.End();
    }
}

extern bool DAT_011f94a6;
void __cdecl FUN_00bbb840();
struct RenderBatch : BSBatchRenderer
{
    bool FUN_00b9a090(unsigned int*, int*, bool*);
    bool BSBatchRenderer_RenderNextRenderPass(unsigned int*, int*, bool*, bool);
    bool BSBatchRenderer_SkipNextRenderPass(unsigned int*, int*, bool*, bool);
};
struct RenderGroup
{
    unsigned int flags;
    unsigned int count;
    RenderBatch* renderer;
    void FUN_00b9a490();
};
// Runs each renderer's passes in priority order, choosing the next pass by pass id, sub-index and flag, then finalizes the groups.
// @fnv 0x00b63770
// src: COMMUNITY 0x00b63770
// pdb: BSShaderAccumulator::RenderBatches | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: aePass, aePassEnd, abAlphaPass, aeGroup
// pdb locals: uicurrentBatchRenderer, pgeometryGroupA, uistart, i, pbatchRendererA, uiend, bfoundActive
void BSShaderAccumulator::RenderPassGroup(unsigned int aePass, unsigned int aePassEnd, bool abAlphaPass, int aeGroup)
{
    RenderBatch* renderers[2];
    RenderGroup* groups[2];
    if (DAT_011f94a6)
        FUN_00bbb840();
    if (aeGroup > -1)
    {
        for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        {
            groups[i] = (RenderGroup*)pBatchRenderer[i]->pGeometryGroupsA[aeGroup];
            renderers[i] = groups[i]->renderer;
        }
    }
    else
    {
        for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        {
            renderers[i] = (RenderBatch*)pBatchRenderer[i];
            groups[i] = 0;
        }
    }
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
    {
        puicurrentPassA[i] = 0;
        if (renderers[i])
        {
            renderers[i]->uiCurrentFirstPass = aePass;
            renderers[i]->uiCurrentLastPass = aePassEnd;
            pbcurrentActiveA[i] =
                renderers[i]->FUN_00b9a090(&puicurrentPassA[i], &picurrentBucketA[i], &pbcurrentFirstPassA[i]);
        }
        else
        {
            pbcurrentActiveA[i] = false;
        }
    }
    for (;;)
    {
        bool active = pbcurrentActiveA[0];
        unsigned int selected = 0;
        for (unsigned int i = 1; i < uiBatchRendererCount; ++i)
        {
            if (!active && pbcurrentActiveA[i])
            {
                active = true;
                selected = i;
            }
            else if (pbcurrentActiveA[i] &&
                     (puicurrentPassA[i] < puicurrentPassA[selected] ||
                      (puicurrentPassA[i] == puicurrentPassA[selected] &&
                       (picurrentBucketA[i] < picurrentBucketA[selected] ||
                        (picurrentBucketA[i] == picurrentBucketA[selected] && pbcurrentFirstPassA[i])))))
            {
                selected = i;
            }
        }
        if (!active)
            break;
        unsigned int pass = puicurrentPassA[selected];
        if (((pass >= 0x1c4 && pass <= 0x1c7) || (pass >= 0x231 && pass <= 0x234) ||
             (pass >= 0x284 && pass <= 0x287)) &&
            (bWaterReflection || bWaterRefraction))
        {
            pbcurrentActiveA[selected] = renderers[selected]->BSBatchRenderer_SkipNextRenderPass(
                &puicurrentPassA[selected], &picurrentBucketA[selected], &pbcurrentFirstPassA[selected], false);
        }
        else
        {
            pbcurrentActiveA[selected] = renderers[selected]->BSBatchRenderer_RenderNextRenderPass(
                &puicurrentPassA[selected], &picurrentBucketA[selected], &pbcurrentFirstPassA[selected], abAlphaPass);
        }
    }
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
    {
        if (groups[i])
            groups[i]->FUN_00b9a490();
    }
    BSBatchRenderer_EndPass();
}

class BSShaderAccumulatorPassIndexList_W : public BSSimpleList<unsigned short>
{
  public:
    void RemoveAll_Thunk();
};
// @fnv 0x00b64f10
// src: GUESS 0x00b64f10 (confidence: medium)
void BSShaderAccumulatorPassIndexList_W::RemoveAll_Thunk()
{
    RemoveAll();
}

// @fnv 0x00b650c0
void BSShaderAccumulator::RenderAlphaGeometry(bool secondSide)
{
    BSBatchRenderer_EndPass();
    const unsigned side = secondSide ? 1u : 0u;
    float depth[2] = {
        pBatchRenderer[0]->ComputeAlphaDepth(side, m_pkCamera, m_bSortByClosestPoint),
        -FLT_MAX
    };
    if (uiBatchRendererCount == 2)
        depth[1] = pBatchRenderer[1]->ComputeAlphaDepth(side, m_pkCamera, m_bSortByClosestPoint);
    while (depth[0] > -FLT_MAX || depth[1] > -FLT_MAX)
    {
        const unsigned index = depth[0] > depth[1] ? 0u : 1u;
        auto* renderer = pBatchRenderer[index];
        renderer->UpdateVisibility(side, m_pkCamera, m_bSortByClosestPoint, depth[1 - index]);
        depth[index] = renderer->ComputeAlphaDepth(side, m_pkCamera, m_bSortByClosestPoint);
    }
    pBatchRenderer[0]->ClearAlphaLists(side);
    if (uiBatchRendererCount == 2)
        pBatchRenderer[1]->ClearAlphaLists(side);
    BSBatchRenderer_EndPass();
}

// @fnv 0x00b65f60
void BSShaderAccumulator::AddAndUpdateBoundVolume(unsigned int referenceID, const NiBound& bound, bool runTest)
{
    auto& volumes = ReferenceVolumeList;
    if (auto* found = FindVolumeNode(volumes, referenceID))
    {
        auto* volume = found->m_element;
        volume->center = bound.m_kCenter;
        volume->radius = bound.m_fRadius;
        volume->runTest = runTest;
        return;
    }

    // The first test is always enabled (+0x1a). Only updates use runTest.
    auto* memory = volumes.m_kItemCount.Allocate();
    auto* volume = new ReferenceVolume{bound.m_kCenter, bound.m_fRadius, referenceID,
                                       nullptr, false, false, true, 0};
    using Node = NiTListItem<ReferenceVolume*>;
    auto* node = ::new (memory) Node{volumes.m_pkHead, nullptr, volume};
    if (volumes.m_pkHead)
        volumes.m_pkHead->m_pkPrev = node;
    else
        volumes.m_pkTail = node;
    volumes.m_pkHead = node;
    ++volumes.m_kItemCount.m_uiCount;
}

struct ShPoint3
{
    float x;
    float y;
    float z;
};
struct ShMatrix3
{
    float m_afEntries[3][3];
    void GetCol(unsigned int uiCol, ShPoint3& kCol) const
    {
        kCol.x = m_afEntries[0][uiCol];
        kCol.y = m_afEntries[1][uiCol];
        kCol.z = m_afEntries[2][uiCol];
    }
};


struct ShCamera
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
    ShMatrix3 m_kWorldRotate;
    ShPoint3 m_kWorldTranslate;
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
    ::NiFrustum m_kViewFrustum;
    int unkF8;
    int unkFC;
    ::NiRect<float> m_kPort;
};
struct ShRenderer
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
    virtual void SetBackgroundColor(const NiColorA& kColor);
    virtual void v0B0();
    virtual void GetBackgroundColor(NiColorA& kColor);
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
    virtual void Do_SetCameraData(const ShPoint3& kWorldLoc, const ShPoint3& kWorldDir, const ShPoint3& kWorldUp,
                                  const ShPoint3& kWorldRight, const ::NiFrustum& kFrustum, const ::NiRect<float>& kPort);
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
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    int unk18C;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    int unk1AC;
    int unk1B0;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    int unk1DC;
    int unk1E0;
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    int unk1F4;
    int unk1F8;
    int unk1FC;
    int m_iRendererState;
    int unk204;
    bool m_bInsideRenderTarget;

    __forceinline void SetCurrentCamera(const ShPoint3& kWorldLoc, const ShMatrix3& kWorldRot,
                                        const ::NiFrustum& kFrustum, const ::NiRect<float>& kPort)
    {
        ShPoint3 kWorldPosition, kUp, kRight;
        kWorldRot.GetCol(2, kRight);
        kWorldRot.GetCol(1, kUp);
        kWorldRot.GetCol(0, kWorldPosition);
        if ((m_iRendererState == 1 || m_iRendererState == 2) && m_bInsideRenderTarget == true)
            Do_SetCameraData(kWorldLoc, kWorldPosition, kUp, kRight, kFrustum, kPort);
    }
};
BSRenderedTexture* __cdecl FUN_00b4f530();
void __cdecl FUN_00b6b790();
void __cdecl BSRenderedTexture_StartOffscreen(int aiClearMode, NiRenderTargetGroup* apTarget);
extern ShRenderer* g_pShRenderer;

struct FUN_00b64a00_Pass
{
    int unk00;
    int unk04;
    ShCamera* m_pkAccumulationCamera;
    void FUN_00b639e0(int aiPass, int aiFlags);
    void BSShaderAccumulator_RenderDepth(ShCamera* apWorldCamera, ShCamera* ap1stPersonCamera);
};

// Sets a white background, configures the accumulation camera, and issues pass commands, optionally using pkOther's frustum.
// @fnv 0x00b64a00
// src: XBOX_PDB 0x00b64a00
// pdb: BSShaderAccumulator::RenderDepth | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apWorldCamera, ap1stPersonCamera
// pdb locals: pdepthBuffer, pRenderer, oldColor
void FUN_00b64a00_Pass::BSShaderAccumulator_RenderDepth(ShCamera* apWorldCamera, ShCamera* ap1stPersonCamera)
{
    ShRenderer* pkRenderer = g_pShRenderer;
    NiColorA kSaved;
    pkRenderer->GetBackgroundColor(kSaved);
    pkRenderer->SetBackgroundColor(NiColorA(1.0f, 1.0f, 1.0f, 1.0f));

    BSRenderedTexture* pkManager = FUN_00b4f530();
    if (g_pShRenderer->m_iRendererState)
        FUN_00b6b790();
    BSRenderedTexture_StartOffscreen(7, pkManager->GetGroup());

    m_pkAccumulationCamera = apWorldCamera;
    pkRenderer->SetCurrentCamera(m_pkAccumulationCamera->m_kWorldTranslate, m_pkAccumulationCamera->m_kWorldRotate,
                                 m_pkAccumulationCamera->m_kViewFrustum, m_pkAccumulationCamera->m_kPort);
    FUN_00b639e0(0xb, 0);

    if (ap1stPersonCamera)
    {
        pkRenderer->SetCurrentCamera(m_pkAccumulationCamera->m_kWorldTranslate, m_pkAccumulationCamera->m_kWorldRotate,
                                     ap1stPersonCamera->m_kViewFrustum, m_pkAccumulationCamera->m_kPort);
        FUN_00b639e0(0xc, 0);
    }

    FUN_00b6b790();
    pkRenderer->SetBackgroundColor(kSaved);
}

namespace fnv_00b651e0 {
struct ShPoint3
{
    float x;
    float y;
    float z;
};
struct ShMatrix3
{
    float m_afEntries[3][3];
    void GetCol(unsigned int uiCol, ShPoint3& kCol) const
    {
        kCol.x = m_afEntries[0][uiCol];
        kCol.y = m_afEntries[1][uiCol];
        kCol.z = m_afEntries[2][uiCol];
    }
};


struct ShCamera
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
    ShMatrix3 m_kWorldRotate;
    ShPoint3 m_kWorldTranslate;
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
    ::NiFrustum m_kViewFrustum;
    int unkF8;
    int unkFC;
    ::NiRect<float> m_kPort;
};
struct ShRenderer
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
    virtual void SetBackgroundColor(const NiColorA& kColor);
    virtual void v0B0();
    virtual void GetBackgroundColor(NiColorA& kColor);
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
    virtual void Do_SetCameraData(const ShPoint3& kWorldLoc, const ShPoint3& kWorldDir, const ShPoint3& kWorldUp,
                                  const ShPoint3& kWorldRight, const ::NiFrustum& kFrustum, const ::NiRect<float>& kPort);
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
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    int unk188;
    int unk18C;
    int unk190;
    int unk194;
    int unk198;
    int unk19C;
    int unk1A0;
    int unk1A4;
    int unk1A8;
    int unk1AC;
    int unk1B0;
    int unk1B4;
    int unk1B8;
    int unk1BC;
    int unk1C0;
    int unk1C4;
    int unk1C8;
    int unk1CC;
    int unk1D0;
    int unk1D4;
    int unk1D8;
    int unk1DC;
    int unk1E0;
    int unk1E4;
    int unk1E8;
    int unk1EC;
    int unk1F0;
    int unk1F4;
    int unk1F8;
    int unk1FC;
    int m_iRendererState;
    int unk204;
    bool m_bInsideRenderTarget;

    __forceinline void SetCurrentCamera(const ShPoint3& kWorldLoc, const ShMatrix3& kWorldRot,
                                        const ::NiFrustum& kFrustum, const ::NiRect<float>& kPort)
    {
        ShPoint3 kWorldPosition, kUp, kRight;
        kWorldRot.GetCol(2, kRight);
        kWorldRot.GetCol(1, kUp);
        kWorldRot.GetCol(0, kWorldPosition);
        if ((m_iRendererState == 1 || m_iRendererState == 2) && m_bInsideRenderTarget == true)
            Do_SetCameraData(kWorldLoc, kWorldPosition, kUp, kRight, kFrustum, kPort);
    }
};
void __cdecl FUN_00b6b790();
void __cdecl BSRenderedTexture_StartOffscreen(int aiClearMode, NiRenderTargetGroup* apTarget);
extern ShRenderer* g_pShRenderer;

struct Sh651_BaseA
{
    virtual void v00();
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
};
struct Sh651_BaseB
{
    int unk00;
};
struct Sh651_Accum : Sh651_BaseA, Sh651_BaseB
{
    BSRenderedTexture* ImageSpaceShaderVolumetricFog_GetVolumetricFogTexture();
    void ImageSpaceShaderVolumetricFog_ReturnVolumetricFogTexture();
};
struct Sh651_Cam
{
    int unk00;
    char unk04;
    bool m_bValueAt0C;
    short unk06;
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
    NiColorA m_kFogTint;
};
struct Sh651_Scene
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
    Sh651_Cam* m_pkCam;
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
    Sh651_BaseB* m_pkAccum;
};
struct Sh651_Holder
{
    int unk00;
    int unk04;
    Sh651_Scene* m_pkScene;
    void ImageSpaceManager_RenderEffect(int aiPass, ShRenderer* pkRenderer, BSRenderedTexture* pkA, BSRenderedTexture* pkB, int aiC, int aiD);
};
extern Sh651_Holder* g_pSh651Holder;
extern bool g_bSh651Flag;

struct Sh651_Pass;
void __cdecl FUN_00ba8ec0(Sh651_Pass* pkPass, int a, int b, int c, int d, int e);
struct Sh651_Pass
{
    int unk00;
    unsigned short m_usPass;
    short unk06;
    int unk08;
    int unk0C;
    Sh651_Pass()
    {
        FUN_00ba8ec0(this, 0, 0, 1, 0, 0);
    }
    void Apply();
    void Apply(unsigned short usPass);
    ~Sh651_Pass();
};
extern Sh651_Pass* g_pkSh651Pass;
extern int g_iSh651Pass;
inline void Sh651_Pass::Apply()
{
    g_pkSh651Pass = this;
    g_iSh651Pass = m_usPass;
}
inline void Sh651_Pass::Apply(unsigned short usPass)
{
    g_pkSh651Pass = this;
    m_usPass = usPass;
    g_iSh651Pass = m_usPass;
}
inline void SetPass651(Sh651_Pass* p)
{
    g_iSh651Pass = p->m_usPass;
    g_pkSh651Pass = p;
}
struct Sh651_Geom
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int m_eRequestType;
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
    NiColorA m_kFogTint;
    int GetType() const
    {
        return m_eRequestType;
    }
    int IsType() const
    {
        int b = GetType() == 0x16;
        return b;
    }
};
static Sh651_Geom* Sh651_Cast(Sh651_Geom* pkG)
{
    return (pkG && pkG->IsType()) ? pkG : 0;
}
struct Sh651_Item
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
    virtual void Render(ShRenderer* pkRenderer);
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
    Sh651_Geom* m_pkGeom;
};
struct Sh651_Node
{
    Sh651_Node* m_pkNext;
    int unk04;
    Sh651_Item* m_pkItem;
};
struct Sh651_List
{
    Sh651_Node* m_pkHead;
    int unk04;
    unsigned int m_uiCount;
    void FUN_00b71300();
    Sh651_Item* GetNext(Sh651_Node*& pkPos) const
    {
        Sh651_Item* const& pkElement = pkPos->m_pkItem;
        pkPos = pkPos->m_pkNext;
        return pkElement;
    }
};
struct Sh651_Batch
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
    virtual void Prepare();
    int unk04;
    ShCamera* m_pkAccumulationCamera;
    int unk0C;
    int unk10;
    int unk14;
    Sh651_List* m_pkList;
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
    Sh651_List m_kList;
    bool BSShaderAccumulator_RenderVolumetricFog(ShCamera* apCamera, BSRenderedTexture* apCurRenderTarget);
};

// Renders items whose geometry passes the type check, issuing selected passes and updating fog state.
// @fnv 0x00b651e0
// src: COMMUNITY 0x00b651e0
// pdb: BSShaderAccumulator::RenderVolumetricFog | BSShaderAccumulator.obj | debug, upstream name already matches, high
// pdb params: apCamera, apCurRenderTarget
// pdb locals: uNumItems, pvolumetricFogBuffer, pRenderer, busesinglepass, oldColor, renderpass, itrenderPass, pOldCamera, pkItem, pprop
bool Sh651_Batch::BSShaderAccumulator_RenderVolumetricFog(ShCamera* apCamera, BSRenderedTexture* apCurRenderTarget)
{
    unsigned int ItemUpdateArray = m_kList.m_uiCount;
    if (ItemUpdateArray > 0)
    {
        if (g_pShRenderer->m_iRendererState)
            FUN_00b6b790();
        ShRenderer* pkRenderer = g_pShRenderer;
        NiColorA kSaved;
        BSRenderedTexture* pkAccumMgr = static_cast<Sh651_Accum*>(g_pSh651Holder->m_pkScene->m_pkAccum)->ImageSpaceShaderVolumetricFog_GetVolumetricFogTexture();
        Sh651_Pass kPass;
        bool bFlag = g_bSh651Flag;
        ShCamera* pkSavedCamera = m_pkAccumulationCamera;
        m_pkAccumulationCamera = apCamera;
        pkRenderer->GetBackgroundColor(kSaved);
        pkRenderer->SetBackgroundColor(NiColorA(0.0f, 0.0f, 0.0f, 1.0f));
        m_pkList = &m_kList;
        Prepare();
        kPass.m_usPass = 0x25b;
        Sh651_Node* pkNode = m_kList.m_pkHead;
        while (pkNode)
        {
            Sh651_Item* pkItem = m_kList.GetNext(pkNode);
            Sh651_Geom* pkGeom = pkItem->m_pkGeom;
            if (pkGeom && pkGeom->IsType())
            {
                pkGeom = pkItem->m_pkGeom;
                if (pkGeom)
                {
                    fnv_00b651e0::BSRenderedTexture_StartOffscreen(3, pkAccumMgr->GetGroup());
                    pkRenderer->SetCurrentCamera(
                        m_pkAccumulationCamera->m_kWorldTranslate, m_pkAccumulationCamera->m_kWorldRotate,
                        m_pkAccumulationCamera->m_kViewFrustum, m_pkAccumulationCamera->m_kPort);
                    if (bFlag)
                    {
                        SetPass651(&kPass);
                        pkItem->Render(g_pShRenderer);
                    }
                    else
                    {
                        kPass.m_usPass = 0x25a;
                        SetPass651(&kPass);
                        pkItem->Render(g_pShRenderer);
                        kPass.m_usPass = 0x259;
                        SetPass651(&kPass);
                        pkItem->Render(g_pShRenderer);
                    }
                    FUN_00b6b790();
                    fnv_00b651e0::BSRenderedTexture_StartOffscreen(0, apCurRenderTarget->GetGroup());
                    NiColorA kColor = pkGeom->m_kFogTint;
                    Sh651_Cam* pkCam = g_pSh651Holder->m_pkScene->m_pkCam;
                    pkCam->m_bValueAt0C = true;
                    pkCam->m_kFogTint = kColor;
                    g_pSh651Holder->ImageSpaceManager_RenderEffect(0xd, pkRenderer, apCurRenderTarget, apCurRenderTarget, 0, 1);
                }
            }
        }
        m_kList.FUN_00b71300();
        pkRenderer->SetBackgroundColor(kSaved);
        m_pkAccumulationCamera = pkSavedCamera;
        static_cast<Sh651_Accum*>(g_pSh651Holder->m_pkScene->m_pkAccum)->ImageSpaceShaderVolumetricFog_ReturnVolumetricFogTexture();
    }
    return ItemUpdateArray > 0;
}
}  // namespace fnv_00b651e0

// @fnv 0x00b64d60
void BSShaderAccumulator::UpdateQueries()
{
    float maximum = 0.0f;
    unsigned int minimum = 0x7fffffff;
    bool waiting = false;
    for (unsigned i = 0; i < 3; ++i)
    {
        auto& slot = pSunTests[i];
        if (slot.m_bQueryPending)
        {
            PollQuery(i);
            if (slot.m_bQueryPending)
            {
                ++slot.m_uiQueryResult; // pending frame count (+0x10)
                bWaitingForSunQueury = waiting = true;
            }
        }
        if (slot.m_fQueryValue > 0.0f || slot.m_uiQueryFlags)
        {
            if (slot.m_uiQueryFlags < minimum)
                minimum = slot.m_uiQueryFlags;
            if (slot.m_fQueryValue > maximum)
                maximum = slot.m_fQueryValue;
        }
    }
    if (waiting)
        return;
    bWaitingForSunQueury = false;
    fPercentSunOccludedStored = minimum < 10 ? 1.0f : maximum;
    uiSunPixelCount = minimum;
    for (auto& slot : pSunTests)
    {
        slot.m_fQueryValue = 0.0f;
        slot.m_uiQueryFlags = 0;
    }
}


// Draw both alpha lists, reversing their order underwater.
// @fnv 0x00b65dc0
void __cdecl RenderAccumulationPasses(BSShaderAccumulator* accumulator)
{
    if (!accumulator->m_pkCamera)
        return;

    if (g_captureRenderPassTree)
    {
        g_renderPassTree = BSShaderAccumulator_CreateRenderPassTree();
        g_captureRenderPassTree = false;
    }

    accumulator->m_kItemsToSortAndRender = nullptr;
    accumulator->Sort();

    accumulator->RenderPassGroup(1, 0x287, false, -1);
    BSShaderAccumulator_RenderBlendedDecals(accumulator);
    accumulator->SortAlphaPasses();

    if (accumulator->bUnderWater)
        accumulator->RenderAlphaGeometry(false);
    else
        accumulator->RenderAlphaGeometry(true);

    if (accumulator->bUnderWater)
        accumulator->RenderAlphaGeometry(true);
    else
        accumulator->RenderAlphaGeometry(false);

    BSRenderStateManager_bsshaderaccumulator::SetDepthBufferEnabled(false, (BSRENDERSTATE_LOCK)0);
    accumulator->RenderPassGroup(0x2cf, 0x2d7, false, -1);
    accumulator->ClearActivePasses();
}

// @fnv 0x00b66050
void BSShaderAccumulator::RemoveBoundVolume(unsigned int referenceID)
{
    if (auto* node = FindVolumeNode(ReferenceVolumeList, referenceID))
        ReleaseVolumeNode(ReferenceVolumeList, node);
}

// @fnv 0x00b63540
void BSShaderAccumulator::PollQuery(unsigned int index)
{
    if (index >= 3)
        return;
    auto& slot = pSunTests[index];
    if (!slot.m_bQueryPending || !slot.m_pRenderQuery)
        return;

    unsigned int samples = 0;
    HRESULT status = slot.m_pRenderQuery->GetData(samples, true);
    if (status == S_FALSE)
        return;
    if (status == S_OK)
    {
        const unsigned int limited = samples > 1500u ? 1500u : samples;
        slot.m_fQueryValue = static_cast<float>(1.0 - limited / 1500.0); // PC double 0x010737c8
        slot.m_uiQueryFlags = samples;
    }
    else
    {
        delete slot.m_pRenderQuery;
        slot.m_pRenderQuery = nullptr;
    }
    slot.m_bQueryPending = false;
}

extern bool DAT_011f9fc2;
namespace fnv_00b64570 {
struct RenderFrustum
{
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
struct RenderVector
{
    float x, y, z;
};
struct RenderRect
{
    float left, right, top, bottom;
    RenderRect(float a, float b, float c, float d) : left(a), right(b), top(c), bottom(d)
    {}
};
struct RenderSurface
{
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4c();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5c();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6c();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7c();
    virtual void slot80();
    virtual void slot84();
    virtual void slot88();
    virtual void slot8c();
    virtual void slot90();
    virtual void slot94();
    virtual void slot98();
    virtual void slot9c();
    virtual void slota0();
    virtual void slota4();
    virtual void slota8();
    virtual void SetData(void*);
    virtual void slotb0();
    virtual void* GetData();
};
struct TextureProvider
{
    BSRenderedTexture* FUN_00bd9380(bool);
};
struct ProviderNode
{
    unsigned int unk00, unk04;
    TextureProvider* provider;
};
struct ProviderRoot
{
    unsigned int unk00, unk04;
    ProviderNode* node;
};
extern ProviderRoot* DAT_011f91ac;
struct RenderManagerView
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
    virtual void SetRect(RenderRect const&);
    virtual void slot0b0();
    virtual void GetRect(RenderRect&);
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
    virtual void SetCamera(RenderVector const&, RenderVector const&, RenderVector const&, RenderVector const&,
                           RenderFrustum const&, RenderRect const&);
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
    __forceinline void SetupCamera(RenderVector const& p, RenderVector const& a, RenderVector const& b,
                                   RenderVector const& c, RenderFrustum const& f, RenderRect const& v)
    {
        if ((mode == 1 || mode == 2) && cameraEnabled == 1)
            SetCamera(p, a, b, c, f, v);
    }
    unsigned int mode;
    unsigned int unk204;
    bool cameraEnabled;
};
struct CameraView
{
    float field000;
    float field004;
    float field008;
    float field00c;
    float field010;
    float field014;
    float field018;
    float field01c;
    float field020;
    float field024;
    float field028;
    float field02c;
    float field030;
    float field034;
    float field038;
    float field03c;
    float field040;
    float field044;
    float field048;
    float field04c;
    float field050;
    float field054;
    float field058;
    float field05c;
    float field060;
    float field064;
    float field068;
    float field06c;
    float field070;
    float field074;
    float field078;
    float field07c;
    float field080;
    float field084;
    float field088;
    RenderVector position;
    float field098;
    float field09c;
    float field0a0;
    float field0a4;
    float field0a8;
    float field0ac;
    float field0b0;
    float field0b4;
    float field0b8;
    float field0bc;
    float field0c0;
    float field0c4;
    float field0c8;
    float field0cc;
    float field0d0;
    float field0d4;
    float field0d8;
    RenderFrustum frustum;
    float field0f8;
    float field0fc;
    RenderRect viewport;
    RenderVector const& GetPosition() const
    {
        return position;
    }
    RenderFrustum const& GetFrustum() const
    {
        return frustum;
    }
    RenderRect const& GetViewport() const
    {
        return viewport;
    }
    RenderVector GetUp() const
    {
        RenderVector v;
        v.x = field070;
        v.y = field07c;
        v.z = field088;
        return v;
    }
    RenderVector GetRight() const
    {
        RenderVector v;
        v.x = field06c;
        v.y = field078;
        v.z = field084;
        return v;
    }
    RenderVector GetDirection() const
    {
        RenderVector v;
        v.x = field068;
        v.y = field074;
        v.z = field080;
        return v;
    }
};
struct CountView
{
    unsigned short unk00, count;
    void FUN_00b9a490();
};
void __cdecl FUN_00b98380(int, int);
void __cdecl FUN_00b6b790();
void __cdecl BSRenderedTexture_StartOffscreen(int, NiRenderTargetGroup*);
using ::DAT_011f9fc2;
struct LightingShaderView
{
    void DebugShader_SetTextureToRender(NiRefObject*);
};
extern RenderManagerView* DAT_011f4748;
struct DepthAccumulator : BSShaderAccumulator
{
    void FUN_00b639e0(int, bool);
    bool BSShaderAccumulator_RenderNormals(NiCamera* apCamera, BSRenderedTexture* apCurRenderTarget);
};
// Processes geometry groups using a depth surface and may update a lighting shader texture; restores the saved rectangle and camera.
// @fnv 0x00b64570
// src: XBOX_PDB 0x00b64570
// pdb: BSShaderAccumulator::RenderNormals | BSShaderAccumulator.obj | retail, upstream name already matches, high
// pdb params: apCamera, apCurRenderTarget
// pdb locals: i1stPersonNonRefractiveGeometryGroupCount, pRenderer, pRefractionNormalBuffer, uNumItems, bhad1stPerson, bResetColor, oldColor, i, pOldCamera, pktarget, bclear
bool DepthAccumulator::BSShaderAccumulator_RenderNormals(NiCamera* apCamera, BSRenderedTexture* apCurRenderTarget)
{
    if (!apCurRenderTarget)
        return false;
    bool changedRect = false;
    bool rendered = false;
    RenderRect oldRect(0, 0, 0, 0);
    const NiCamera* savedCamera = m_pkCamera;
    m_pkCamera = apCamera;
    RenderManagerView* renderer = (RenderManagerView*)DAT_011f4748;
    BSRenderedTexture* depth = DAT_011f91ac->node->provider->FUN_00bd9380(false);
    FUN_00b98380(15, 0);
    int preCount = 0;
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        preCount += ((CountView*)pBatchRenderer[i]->pGeometryGroupsA[8])->count;
    if (depth && preCount > 0)
    {
        RenderSurface* source = reinterpret_cast<RenderSurface*>(apCurRenderTarget->GetGroup());
        RenderSurface* destination = reinterpret_cast<RenderSurface*>(depth->GetGroup());
        destination->SetData(source->GetData());
        renderer->GetRect(oldRect);
        renderer->SetRect(RenderRect(0.5f, 0.5f, 0, 0));
        changedRect = true;
        if (((RenderManagerView*)DAT_011f4748)->mode)
            FUN_00b6b790();
        fnv_00b64570::BSRenderedTexture_StartOffscreen(0, depth->GetGroup());
        renderer->SetupCamera(
            ((CameraView*)m_pkCamera)->position, ((CameraView*)m_pkCamera)->GetDirection(),
            ((CameraView*)m_pkCamera)->GetRight(), ((CameraView*)m_pkCamera)->GetUp(),
            ((CameraView*)m_pkCamera)->frustum, ((CameraView*)m_pkCamera)->viewport);
        FUN_00b639e0(8, false);
        rendered = true;
    }
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        ((CountView*)pBatchRenderer[i]->pGeometryGroupsA[8])->FUN_00b9a490();
    unsigned int count = 0;
    for (unsigned int i = 0; i < uiBatchRendererCount; ++i)
        count += ((CountView*)pBatchRenderer[i]->pGeometryGroupsA[6])->count;
    if (count > 0)
    {
        if (!rendered)
        {
            bool fallback = false;
            if (!depth)
            {
                depth = DAT_011f91ac->node->provider->FUN_00bd9380(true);
                fallback = true;
            }
            RenderSurface* source = reinterpret_cast<RenderSurface*>(apCurRenderTarget->GetGroup());
            RenderSurface* destination = reinterpret_cast<RenderSurface*>(depth->GetGroup());
            destination->SetData(source->GetData());
            renderer->GetRect(oldRect);
            renderer->SetRect(RenderRect(0.5f, 0.5f, 0, 0));
            changedRect = true;
            FUN_00b6b790();
            fnv_00b64570::BSRenderedTexture_StartOffscreen(fallback ? 1 : 0, depth->GetGroup());
            const NiCamera*& activeCamera = m_pkCamera;
            renderer->SetupCamera(((CameraView*)m_pkCamera)->position,
                                  ((CameraView*)activeCamera)->GetDirection(), ((CameraView*)activeCamera)->GetRight(),
                                  ((CameraView*)activeCamera)->GetUp(), ((CameraView*)activeCamera)->frustum,
                                  ((CameraView*)activeCamera)->viewport);
        }
        FUN_00b639e0(6, false);
        if (DAT_011f9fc2)
        {
            NiRefObject* texture =
                (depth ? reinterpret_cast<const AccumulatorPointer<NiRefObject>&>(depth->spTexture[0]) : (const AccumulatorPointer<NiRefObject>&)AccumulatorPointer<NiRefObject>()).m_pObject;
            auto* shader = reinterpret_cast<LightingShaderView*>(BSShaderManager::GetShader(9));
            shader->DebugShader_SetTextureToRender(texture);
        }
    }
    if (rendered || count > 0)
        FUN_00b6b790();
    if (depth)
    {
        RenderSurface* source = reinterpret_cast<RenderSurface*>(apCurRenderTarget->GetGroup());
        RenderSurface* destination = reinterpret_cast<RenderSurface*>(depth->GetGroup());
        destination->SetData(source->GetData());
    }
    if (changedRect)
        renderer->SetRect(oldRect);
    m_pkCamera = savedCamera;
    return false;
}
}  // namespace fnv_00b64570

// @fnv 0x00b660d0
BSShaderAccumulator::BSShaderAccumulator(BSShaderManager::BATCHRENDERER_CREATION_MODE mode,
                                         unsigned count, unsigned passCount)
    : bDoDepthPasses(false), uiSunPixelCount(0), bWaitingForSunQueury(false),
      fPercentSunOccludedStored(1.f), pSunTests{}, bAccumulate(true), b1stPerson(false),
      bRenderNoShader(true), usQueryCount(0), usQuerySize(50), ppOcclusionQuery(nullptr),
      pVolumetricFogGeometry{}, ReferenceVolumeList{}, uiLastOcclusionRef(0), bLastOcclusionResult(false),
      kSilhouetteColor(0.3f, 0.3f, 0.3f, 1.f), bRenderDecals(true),
      pInstanceRenderer(nullptr), pBatchRenderer{}, puicurrentPassA(nullptr), picurrentBucketA(nullptr),
      pbcurrentFirstPassA(nullptr), pbcurrentActiveA(nullptr), uiBatchRendererCount(count),
      uiBatchRendererPassCount(passCount), eRenderMode(0),
      kAlphaRenderPass(nullptr, 0x2f5, true, 0, nullptr), kRoomSharedMap(37)
{
    ::InitializeCriticalSection(SharedRoomLock(*this));
    try
    {
        ppOcclusionQuery = new RenderQuery*[usQuerySize]{};
        pInstanceRenderer = new BSInstanceRendering;
        pBatchRenderer[0] = new BSBatchRenderer(passCount, mode);
        if (count == 2)
            pBatchRenderer[1] = new BSBatchRenderer(passCount, mode);
        puicurrentPassA = new unsigned[count];
        picurrentBucketA = new int[count];
        pbcurrentFirstPassA = new bool[count];
        pbcurrentActiveA = new bool[count];
    }
    catch (...)
    {
        delete[] pbcurrentFirstPassA;
        delete[] picurrentBucketA;
        delete[] puicurrentPassA;
        delete pBatchRenderer[1];
        delete pBatchRenderer[0];
        delete pInstanceRenderer;
        delete[] ppOcclusionQuery;
        ::DeleteCriticalSection(SharedRoomLock(*this));
        throw;
    }
    BSBatchRendererIndex = 0;
}
