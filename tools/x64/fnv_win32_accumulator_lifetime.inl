#include "NiGeometry.h"
#include "ShadowSceneLight.h"

static_assert(sizeof(BSShaderAccumulator) == 0x280 && sizeof(BSBatchRenderer) == 0x98);
static_assert(offsetof(BSShaderAccumulator, eAccumulationMode) == 0x34);
static_assert(offsetof(BSShaderAccumulator, pSunTests) == 0x48);
static_assert(sizeof(BSShaderAccumulator::RenderQueryState) == 0x14);
static_assert(offsetof(BSShaderAccumulator, ppOcclusionQuery) == 0x8c);
static_assert(offsetof(BSShaderAccumulator, pVolumetricFogGeometry) == 0x90);
static_assert(offsetof(BSShaderAccumulator, pRenderedGeometryCache) == 0x9c);
static_assert(offsetof(BSShaderAccumulator, pRendered1stPersonGeometryCache) == 0xec);
static_assert(offsetof(BSShaderAccumulator, spBoundTestGeometry) == 0x13c);
static_assert(offsetof(BSShaderAccumulator, ReferenceVolumeList) == 0x140);
static_assert(offsetof(ReferenceVolume, m_pRenderQuery) == 0x14 && sizeof(ReferenceVolume) == 0x20);
static_assert(offsetof(BSShaderAccumulator, pInstanceRenderer) == 0x170);
static_assert(offsetof(BSShaderAccumulator, pBatchRenderer) == 0x174);
static_assert(offsetof(BSShaderAccumulator, uiBatchRendererCount) == 0x18c);
static_assert(offsetof(BSShaderAccumulator, kAlphaRenderPass) == 0x1a4);

void __fastcall BSShaderProperty_ReleaseStorage_00ba8cd0(char*);

namespace FnvAccumulator {
// B63E90 returns the old cached chain, then severs the live tail.
void GeometryCache::CleanUnusedNodes()
{
    if (cached)
        NiTPointerAllocator<unsigned>().DeallocateChain(cached);
    cached = nullptr;
    if (tail)
        tail->m_pkNext = nullptr;
}

void GeometryCache::Reset()
{
    CleanUnusedNodes();
    cached = head;
    head = tail = nullptr;
    count = 0;
}

// B656B0: the second cleanup returns what was previously live.
GeometryCache::~GeometryCache()
{
    Reset();
    CleanUnusedNodes();
}

AlphaPass::AlphaPass() : ShaderPassEntry(nullptr, 0x2f5, true, 0, nullptr) {}
AlphaPass::~AlphaPass()
{
    BSShaderProperty_ReleaseStorage_00ba8cd0(reinterpret_cast<char*>(this));
}

RoomLock::RoomLock()
{
    InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(this));
}
RoomLock::~RoomLock()
{
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(this));
}
}

// @fnv 0x00b660d0
BSShaderAccumulator::BSShaderAccumulator(BSShaderManager::BATCHRENDERER_CREATION_MODE mode,
                                         unsigned count, unsigned passes)
    : kSilhouetteColor(0, 0, 0, 0), kRoomSharedMap(37)
{
    bAccumulate = true;
    b1stPerson = false;
    bRenderNoShader = true;
    constexpr unsigned short capacity = 50;
    ppOcclusionQuery = FnvInstance::AllocateArray<RenderQuery*>(capacity);
    usQueryCount = 0;
    usQuerySize = capacity;
    for (unsigned i = 0; i < capacity; ++i)
        ppOcclusionQuery[i] = nullptr;
    pVolumetricFogGeometry.ClearNodes();
    fPercentSunOccludedStored = 1;
    bWaitingForSunQueury = false;
    uiSunPixelCount = 0;
    for (auto& sun : pSunTests) {
        sun.m_pRenderQuery = nullptr;
        sun.m_bQueryPending = false;
        sun.m_fQueryValue = 0;
        sun.m_uiQueryFlags = sun.m_uiQueryResult = 0;
    }
    uiLastOcclusionRef = 0;
    bLastOcclusionResult = false;
    pInstanceRenderer = new BSInstanceRendering;
    uiBatchRendererCount = count;
    uiBatchRendererPassCount = passes;
    pBatchRenderer[0] = new BSBatchRenderer(passes, mode);
    pBatchRenderer[1] = count == 2 ? new BSBatchRenderer(passes, mode) : nullptr;
    puicurrentPassA = FnvInstance::AllocateArray<unsigned>(count);
    picurrentBucketA = FnvInstance::AllocateArray<int>(count);
    pbcurrentFirstPassA = FnvInstance::AllocateArray<bool>(count);
    pbcurrentActiveA = FnvInstance::AllocateArray<bool>(count);
    eRenderMode = 0;
    spShadowLight = nullptr;
    BSBatchRendererIndex = 0;
    bRenderDecals = true;
    spWaterFogRenderTarget = nullptr;
    bDoDepthPasses = false;
    kSilhouetteColor = NiColorA(0.3f, 0.3f, 0.3f, 1.0f);
}

// @fnv 0x00b656e0
BSShaderAccumulator::~BSShaderAccumulator()
{
    for (unsigned i = 0; i < 4; ++i) {
        pRenderedGeometryCache[i].Reset();
        pRendered1stPersonGeometryCache[i].Reset();
    }
    g_memoryManager.Deallocate(ppOcclusionQuery);
    auto& volumes = ReferenceVolumeList;
    while (volumes.m_kItemCount.m_uiCount) {
        auto* volume = volumes.m_pkHead->m_element;
        if (volume) {
            if (auto* query = volume->m_pRenderQuery) {
                query->~RenderQuery();
                g_memoryManager.Deallocate(query);
                volume->m_pRenderQuery = nullptr;
            }
            g_memoryManager.Deallocate(volume);
        }
        auto* node = volumes.m_pkHead;
        volumes.m_pkHead = node->m_pkNext;
        if (volumes.m_pkHead)
            volumes.m_pkHead->m_pkPrev = nullptr;
        else
            volumes.m_pkTail = nullptr;
        node->m_element = nullptr;
        volumes.m_kItemCount.Deallocate(node);
        --volumes.m_kItemCount.m_uiCount;
    }
    spBoundTestGeometry = nullptr;
    for (auto& sun : pSunTests) {
        if (auto* query = sun.m_pRenderQuery) {
            query->~RenderQuery();
            g_memoryManager.Deallocate(query);
            sun.m_pRenderQuery = nullptr;
        }
    }
    delete pInstanceRenderer;
    pInstanceRenderer = nullptr;
    delete pBatchRenderer[0];
    delete pBatchRenderer[1];
    g_memoryManager.Deallocate(puicurrentPassA);
    g_memoryManager.Deallocate(picurrentBucketA);
    g_memoryManager.Deallocate(pbcurrentFirstPassA);
    g_memoryManager.Deallocate(pbcurrentActiveA);
    spShadowLight = nullptr;
    kRoomSharedMap.RemoveAll();
    spWaterFogRenderTarget = nullptr;
}
