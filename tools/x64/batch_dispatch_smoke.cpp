// Isolated Win32 batch queues: exercise production methods, list nodes,
// map, allocator and state locks. Only the surrounding scene and GPU are fixtures.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Win32 with active checks required
#endif
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <new>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiTListItem.h"
#include "NiTPointerAllocator.h"
#include "bsbatchrenderer_render_state.h"
#include "fnv_native_allocator.h"
#include "fnv_dx9_render_state_bridge.h"

extern MemoryManager g_memoryManager;
#include "NiUIntMap.inl"
struct NiProperty {};
struct NiAlphaProperty : NiProperty { unsigned short m_uFlags = 0; };
struct NiStencilProperty : NiProperty { unsigned short mode = 0; };
struct BSShaderProperty : NiProperty
{
    class ShaderPassEntry;
    unsigned ulFlags[2]{};
    float fAlpha = 1, fFadeAlpha = 1;
};
struct Bound { struct { float z; } m_kCenter; };
static Bound emptyBound{};
struct NiGeometry {
    struct { NiProperty* m_aspProps[7]{}; } m_PropertyState;
    Bound* bound = nullptr;
    const Bound& GetBoundingVolume() const { return bound ? *bound : emptyBound; }
};
struct ShadowSceneLight;
struct BSShaderPropertyLightSlot { ShadowSceneLight* light; };
#include "batch_pass_bodies.inl"
static_assert(sizeof(Pass) == 16 && offsetof(Pass, m_bIsBest) == 7, "PC pass");

class BSBatchRenderer__GeometryGroup;
struct BSBatchRenderer
{
    int iGroupingAlphas = 0;
    bool bAlphaGroupZPrePass = false;
    BSBatchRenderer__GeometryGroup* pGeometryGroupsA[13]{};
    BSBatchRenderer__GeometryGroup* pAlphaGroupA[2]{};
    BSBatchRenderer__GeometryGroup* pCurrentAlphaGroup[2]{};
    BSBatchRenderer() = default;
    BSBatchRenderer(unsigned key, int size) { assert(key == 17 && size == 100); }
    void DispatchToSlot(Pass*, unsigned, bool);
    void SetupStage(Pass*, unsigned);
    void* pRenderPassA = nullptr;
    NiTMap<unsigned, unsigned> RenderPassMap{37};
    unsigned uiRenderPassCount = 32;
    BSSimpleList<unsigned short> kActivePassIndexList;
    virtual void AddPassToGroup(Pass*, unsigned);
    virtual void RenderBatches(unsigned, unsigned, bool);
    void ClearAllGroups(int);
};
struct BSShaderAccumulator
{
    bool bWaterReflection = false, bWaterRefraction = false;
    BSBatchRenderer* pBatchRenderer[2]{};
    int eRenderMode = 23;
};
thread_local unsigned BSBatchRendererIndex;
static unsigned DAT_011f91d8 = 0x6000002f;
static BSShaderAccumulator accumulator;
BSShaderAccumulator* DAT_011f95ec = &accumulator;
static bool DAT_011f9421 = true, DAT_011f94a6 = true;
static unsigned invalidations, finishes;
struct Lighting30Shader { static void InvalidateShaderConstants() { ++invalidations; } };
void BSBatchRenderer_EndPass() { ++finishes; }

namespace FnvStartup {
class DX9RenderState
{
public:
    unsigned cull = 0;
    bool alpha = false, coverage = false;
    unsigned coverageChanges = 0;
    void SetState(unsigned id, unsigned value, bool save, bool lock)
    {
        assert(!save && !lock);
        if (id == 15)
            alpha = value != 0;
        else
        {
            assert(id == 0xb5 && (value == 0x434f5441 || value == 0));
            coverage = value != 0;
            ++coverageChanges;
        }
    }
};
void SetCullMode(DX9RenderState* state, unsigned mode) noexcept { state->cull = mode; }
}
struct NiRenderer {};
static FnvStartup::DX9RenderState device;
struct NiDX9Renderer : NiRenderer
{
    unsigned char prefix[0x8b8]{};
    FnvStartup::DX9RenderState* pRenderState = &device;
};
static NiDX9Renderer renderer;
NiRenderer* DAT_011f9508 = &renderer;

struct Draw
{
    Pass* pass;
    unsigned id, cull;
    bool test, alphaPass, geometryStates, coverage;
};
static Draw draws[64];
static unsigned drawCount;
void BSBatchRenderer_RenderPassImmediately(Pass* pass, unsigned id, bool test, bool alphaPass, bool geometryStates)
{
    assert(drawCount < 64);
    draws[drawCount++] = {pass, id, device.cull, test, alphaPass, geometryStates, device.coverage};
    if (!geometryStates)
        assert(device.alpha == test);
}

#include "batch_dispatch_bodies.inl"

static void CheckMap()
{
    using Map = NiTMap<unsigned, unsigned>;
    static_assert(sizeof(Map) == 0x10 && offsetof(Map, m_kItemCount) == 0xc, "Win32 batch map");
    static_assert(sizeof(Map::EntryType) == 12, "PC unsigned map item");
    void* buckets;
    void* entries[4]{};
    {
        Map map(37);
        assert(map.m_uiHashSize == 37 && !map.m_kItemCount.m_uiCount);
        buckets = map.m_ppkHashTable;
        assert(FnvMemory::Size(buckets) >= 37 * sizeof(void*));
        for (unsigned i = 0; i < 37; ++i)
            assert(!map.m_ppkHashTable[i]);
        unsigned value = 0xbadbeef;
        assert(!map.GetAt(1, value) && value == 0xbadbeef);
        map.SetAt(1, 10);
        map.SetAt(38, 20);
        map.SetAt(75, 30);
        map.SetAt(0, 0);
        assert(map.m_kItemCount.m_uiCount == 4);
        auto* head = map.m_ppkHashTable[1];
        auto* cursor = head;
        unsigned n = 0;
        for (unsigned key : {75u, 38u, 1u})
        {
            assert(cursor && cursor->m_key == key);
            entries[n++] = cursor;
            cursor = cursor->m_pkNext;
        }
        assert(!cursor);
        entries[3] = map.m_ppkHashTable[0];
        for (auto* address : entries)
            assert(FnvMemory::Size(address) >= sizeof(Map::EntryType));
        map.SetAt(38, 42);
        assert(map.m_kItemCount.m_uiCount == 4 && map.m_ppkHashTable[1] == head);
        assert(map.GetAt(1, value) && value == 10);
        assert(map.GetAt(38, value) && value == 42);
        assert(map.GetAt(75, value) && value == 30);
        assert(!map.GetAt(112, value) && value == 30);
        assert(map.GetAt(0, value) && !value);
        void* iter = map.GetFirstPos();
        for (unsigned expected : {0u, 75u, 38u, 1u})
        {
            unsigned key, found;
            assert(iter);
            map.GetNext(iter, key, found);
            assert(key == expected && map.GetAt(key, value) && found == value);
        }
        assert(!iter);
        assert(!map.RemoveAt(112) && map.m_kItemCount.m_uiCount == 4);
        assert(map.RemoveAt(38) && !map.GetAt(38, value));
        assert(map.GetAt(75, value) && value == 30);
        assert(map.GetAt(1, value) && value == 10);
        assert(!FnvMemory::Size(entries[1]) && map.m_kItemCount.m_uiCount == 3);
        assert(map.RemoveAt(75) && map.m_ppkHashTable[1] == entries[2]);
        assert(map.RemoveAt(1) && !map.m_ppkHashTable[1]);
        map.RemoveAll();
        assert(!map.GetFirstPos() && !map.m_kItemCount.m_uiCount);
        map.SetAt(38, 7);
        assert(map.GetAt(38, value) && value == 7);
        entries[1] = map.m_ppkHashTable[1];
    }
    for (auto* address : entries)
        assert(!FnvMemory::Size(address));
    assert(!FnvMemory::Size(buckets));
}

static int geometryArg;

BB63F90PassArray* BB63F90Geometry::CreateRenderPasses(
    void* arg, unsigned flags, unsigned* count, int mode, BSShaderAccumulator* accum, bool first)
{
    assert(arg == &geometryArg && flags == 0x6000002f && *count == 0 && first);
    assert(mode == 23 && accum == &accumulator);
    return passes;
}

static void CheckSubmission()
{
    BSBatchRenderer left, right;
    PassGroup_Layout group;
    right.pRenderPassA = &group;
    right.uiRenderPassCount = 1;
    accumulator.pBatchRenderer[0] = &left;
    accumulator.pBatchRenderer[1] = &right;
    BSBatchRendererIndex = 1;
    NiGeometry geom{};
    BSShaderProperty shader;
    geom.m_PropertyState.m_aspProps[3] = &shader;
    Pass skip{&geom, 0, false, 0, nullptr}, pass{&geom, 0x231, false, 0, nullptr};
    Pass* items[]{&skip, &pass};
    BB63F90PassArray list{};
    list.m_uiCount = 2;
    list.m_ppkPasses = items;
    BB63F90Geometry source{};
    source.passes = nullptr;
    assert(AccumulateRenderPasses(&accumulator, &geometryArg, nullptr, &source, &shader));
    assert(!group.ItemUpdateArray);
    source.passes = &list;
    assert(AccumulateRenderPasses(&accumulator, &geometryArg, nullptr, &source, &shader));
    assert(!left.RenderPassMap.m_kItemCount.m_uiCount && right.RenderPassMap.m_kItemCount.m_uiCount == 1);
    assert(right.kActivePassIndexList.m_item == 0x231 && group.ItemUpdateArray == 1);
    assert(static_cast<BatchPassNode*>(group.kPassLists[0].pHead)->m_element == &pass);
    BSBatchRendererIndex = 0;
    accumulator = {};
}

static void CheckList(const BSBatchRenderer__PassList& list, std::initializer_list<Pass*> expected)
{
    assert(list.Allocator.ItemUpdateArray == expected.size());
    auto* node = static_cast<BatchPassNode*>(list.pHead);
    BatchPassNode* prev = nullptr;
    for (auto* p : expected)
    {
        assert(node && node->m_element == p && node->m_pkPrev == prev);
        prev = node;
        node = node->m_pkNext;
    }
    assert(!node && list.pTail == prev);
}

static void CheckDispatch()
{
    BSBatchRenderer batch;
    auto* groups = new PassGroup_Layout[batch.uiRenderPassCount];
    batch.pRenderPassA = groups;
    NiGeometry geom{};
    NiAlphaProperty alpha;
    NiStencilProperty stencil;
    BSShaderProperty shader;
    auto& props = geom.m_PropertyState.m_aspProps;
    props[0] = &alpha;
    props[3] = &shader;
    props[4] = &stencil;
    auto submit = [&](Pass& pass) { batch.AddPassToGroup(&pass, pass.m_usShaderPassType); };

    Pass nullGeometry{nullptr, 0, false, 0, nullptr};
    batch.AddPassToGroup(nullptr, 9);
    batch.AddPassToGroup(&nullGeometry, 9);
    assert(!batch.RenderPassMap.m_kItemCount.m_uiCount);

    Pass q[] = {
        {&geom, 50, false, 0, nullptr}, {&geom, 50, false, 0, nullptr},
        {&geom, 50, true, 0, nullptr}, {&geom, 50, true, 0, nullptr}, {&geom, 50, true, 0, nullptr}
    };
    for (int i = 0; i < 5; ++i)
    {
        alpha.m_uFlags = i >= 2 ? 0x200 : 0;
        stencil.mode = i == 1 || i == 2 ? 0xc00 : 0;
        shader.ulFlags[1] = i == 4 ? 0x400000 : 0;
        submit(q[i]);
        CheckList(groups[0].kPassLists[i], {&q[i]});
    }
    assert(groups[0].ItemUpdateArray == 5 && !batch.kActivePassIndexList.m_pkNext);
    shader.ulFlags[1] = 0;
    // 13, 50 and 87 collide in the 37-bucket map, but their draw groups must not.
    Pass tail{&geom, 87, false, 0, nullptr}, head{&geom, 13, false, 0, nullptr}, middle{&geom, 30, false, 0, nullptr};
    submit(tail);
    submit(head);
    submit(middle);
    auto* active = &batch.kActivePassIndexList;
    for (auto id : {13, 30, 50, 87})
    {
        assert(active && active->m_item == id);
        active = active->m_pkNext;
    }
    assert(!active);

    auto* firstNode = groups[0].kPassLists[3].pHead;
    batch.RenderBatches(50, 50, true);
    assert(drawCount == 5 && invalidations == 1 && finishes == 1);
    for (unsigned i = 0; i < 5; ++i)
    {
        const auto& d = draws[i];
        assert(d.pass == &q[i] && d.id == 50 && d.alphaPass && !d.geometryStates);
        assert(d.cull == (i == 1 || i == 2 ? 3u : 1u));
        assert(d.test == (i >= 2) && d.coverage == (i == 2 || i == 3));
        CheckList(groups[0].kPassLists[i], {});
    }
    assert(device.cull == 1 && !device.alpha && !device.coverage && device.coverageChanges == 15);
    assert(!groups[0].ItemUpdateArray);
    assert(!DAT_011ff9d8[4] && !DAT_011ff9d8[19] && !DAT_011ff9d8[20]);

    DAT_011f9421 = DAT_011f94a6 = false;
    batch.RenderBatches(0, 1, false); // First=0 selects the full PC range, including ID 87.
    assert(drawCount == 8 && invalidations == 1 && finishes == 2);
    assert(draws[5].pass == &head && draws[6].pass == &middle && draws[7].pass == &tail);
    assert(!draws[5].alphaPass && device.coverageChanges == 18);
    batch.ClearAllGroups(0);
    assert(!batch.kActivePassIndexList.m_item && !batch.kActivePassIndexList.m_pkNext);

    // Reuse a cached node, prepend ordinary flagged passes, append 0x238..0x23e.
    Pass newer = q[3];
    submit(q[3]);
    assert(groups[0].kPassLists[3].pHead == firstNode);
    submit(newer);
    CheckList(groups[0].kPassLists[3], {&newer, &q[3]});
    Pass a{&geom, 0x238, true, 0, nullptr}, b = a;
    submit(a);
    submit(b);
    CheckList(groups[4].kPassLists[3], {&a, &b});

    shader.fAlpha = 0.5f;
    Pass faded{&geom, 40, true, 0, nullptr};
    submit(faded);
    CheckList(groups[5].kPassLists[0], {&faded});
    batch.AddPassToGroup(&faded, 2);
    CheckList(groups[6].kPassLists[3], {&faded});
    alpha.m_uFlags |= 1;
    batch.AddPassToGroup(&faded, 41);
    CheckList(groups[7].kPassLists[3], {&faded});
    alpha.m_uFlags = 0;
    for (unsigned id : {4u, 5u, 14u, 15u, 0x23au})
    {
        batch.AddPassToGroup(&faded, id);
        unsigned index;
        assert(batch.RenderPassMap.GetAt(id, index));
        CheckList(groups[index].kPassLists[3], {&faded});
    }

    Pass shadow{&geom, 0x231, false, 0, nullptr};
    for (auto* flag : {&accumulator.bWaterReflection, &accumulator.bWaterRefraction})
    {
        *flag = true;
        submit(shadow);
        batch.RenderBatches(shadow.m_usShaderPassType, shadow.m_usShaderPassType, false);
        *flag = false;
        unsigned index;
        assert(batch.RenderPassMap.GetAt(0x231, index) && !groups[index].ItemUpdateArray);
        assert(drawCount == 8);
    }

    unsigned before = finishes;
    ClearPassList(&groups[4].kPassLists[3], 1);
    assert(drawCount == 10 && finishes == before + 2);
    assert(draws[8].pass == &a && draws[9].pass == &b);
    assert(draws[8].id == 0x238 && draws[8].geometryStates && draws[8].alphaPass && draws[8].test);
    ClearPassList(&groups[4].kPassLists[3], 0);
    assert(drawCount == 10 && finishes == before + 2);
    const auto mapped = batch.RenderPassMap.m_kItemCount.m_uiCount;
    batch.ClearAllGroups(0);
    assert(!batch.kActivePassIndexList.m_item && !batch.kActivePassIndexList.m_pkNext);
    assert(mapped == batch.RenderPassMap.m_kItemCount.m_uiCount);
    for (unsigned i = 0; i < mapped; ++i)
    {
        assert(!groups[i].ItemUpdateArray);
        for (auto& list : groups[i].kPassLists)
            CheckList(list, {});
    }
    submit(tail);
    assert(mapped == batch.RenderPassMap.m_kItemCount.m_uiCount);
    assert(batch.kActivePassIndexList.m_item == 87 && !batch.kActivePassIndexList.m_pkNext);
    delete[] groups;
}

int main()
{
    assert(FnvMemory::Initialize());
    InitializeShaderBufferTables();
    CheckMap();
    NiTPointerAllocator<unsigned> pool;
    void* before[32]{};
    for (auto& node : before)
        node = pool.Allocate();
    for (auto node : before)
        pool.Deallocate(node);
    CheckSubmission();
    CheckCommands();
    CheckDispatch();
    void* after[32]{};
    for (auto& node : after)
    {
        node = pool.Allocate();
        unsigned count = 0;
        for (auto& previous : before)
            if (previous == node)
            {
                ++count;
                previous = nullptr;
            }
        assert(count == 1);
    }
    for (auto node : after)
        pool.Deallocate(node);
    std::puts("Win32 batch dispatch: real UInt map collisions/replacement/miss/teardown, TLS submission, "
              "ID filter, 5 buckets, pass order, alpha exceptions, range, both water flags, "
              "state locks, cached nodes and 32/32 pool slots passed");
}
