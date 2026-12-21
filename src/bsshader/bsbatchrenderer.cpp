#include <d3d9.h>
#include <float.h>
#include <limits.h>
#ifdef __clang__   // the placement new this file declares inside namespaces, for clang
#include <new>
#endif
#include "../../include/BSShaderProperty.h"
#include "../../include/NiTListItem.h"
// bsshader/bsbatchrenderer.cpp: BSBatchRenderer and rendering helpers (43 functions)

// Keep generated support templates separate from the shared scene hierarchy.
#include "NiObject.h"
#include "../../include/NiTPointerAllocator_unsigned_int_.h"
#include "bsbatchrenderer_types_BSBatchRenderer.h"
#include "../../include/BSBatchRenderer.h"
#include "../../include/BSInstanceRendering.h"
#include "../../include/MemoryManagerGlobals.h"
#include "bsbatchrenderer_private.h"
#include "bsbatchrenderer_pass_list.inl"
#include "../../include/BSFadeNode.h"
#include "../../include/NiDefaultBound.h"
#include "../../include/NiCamera.h"
#include <memory>
#include "../../include/NiTPointerListBase.h"
#include "../../include/NiRenderer.h"
#include "../../include/NiDX9Renderer.h"
#include "../../include/BSShader.h"
#include "bsbatchrenderer_pass_state.h"
#include "../../include/NiGeometrySubmission.h"
#include "../../include/NiGeometryData.h"
#include "../../include/BSDismemberSkinInstance.h"
#include "../../include/BSShaderStage.h"
#include "bsbatchrenderer_render_state.h"
#include "../../include/NiGeometry.h"
#include "../../include/NiGeometryBound.inl"
#include "../../include/NiAlphaProperty.h"
#include "../../include/NiStencilProperty.h"
#include "../../include/BSShaderAccumulator.h"
#include "lighting30shader_lighting30_factory_types.h"

using BatchPassNode = NiTListItem<BSBatchPass::RenderPass*>;
#if !defined(_WIN64)
static_assert(sizeof(BSBatchPass::RenderPass) == 0x10, "PC pass");
static_assert(offsetof(BSBatchPass::RenderPass, m_usShaderPassType) == 4, "PC pass ID");
static_assert(offsetof(BSBatchPass::RenderPass, m_bIsBest) == 7, "PC pass sort flag");
static_assert(offsetof(BSBatchRenderer, RenderPassMap) == 0x0c, "PC pass map");
static_assert(offsetof(BSBatchRenderer, kActivePassIndexList) == 0x2c, "PC active IDs");
static_assert(offsetof(BSShaderAccumulator, bWaterReflection) == 0x164, "PC reflection");
static_assert(offsetof(BSShaderAccumulator, bWaterRefraction) == 0x165, "PC refraction");
static_assert(offsetof(BSShaderProperty, ulFlags) == 0x20, "PC shader flags");
static_assert(offsetof(BSShaderProperty, fAlpha) == 0x28, "PC shader alpha");
static_assert(offsetof(BSShaderProperty, fFadeAlpha) == 0x2c, "PC shader fade");
static_assert(offsetof(NiAlphaProperty, m_uFlags) == 0x18, "PC alpha flags");
static_assert(offsetof(NiStencilProperty, mode) == 0x18, "PC stencil flags");
#endif

template <> inline BSSimpleList<unsigned short>::BSSimpleList()
{
    m_item = 0;
    m_pkNext = 0;
}

template <> inline BSSimpleList<unsigned short>::~BSSimpleList()
{
    RemoveAll();
}

// @fnv 0x00b9a490
// pdb: BSBatchRenderer::GeometryGroup::ClearPasses | BSBatchRenderer.obj | retail, call graph, high
void BSBatchRenderer__GeometryGroup::ClearPassTextureSlots()
{
    BSBatchRenderer__PassList* list = &PassTextureSlotCollection;
    list->ResetPassList();
    list->m_pCachedListItems = list->pHead;
    list->pHead = 0;
    list->pTail = 0;
    list->Allocator.ItemUpdateArray = 0;
    if (m_pGroupRenderer)
        m_pGroupRenderer->ClearAllGroups(0);
    m_usPassCountLocal = 0;
}

// Frees the owned object pointer if set and clears it to null.
// @fnv 0x00b9a410
// pdb: BSBatchRenderer::GeometryGroup::~GeometryGroup | BSBatchRenderer.obj | retail, call graph, high
BSBatchRenderer__GeometryGroup::~BSBatchRenderer__GeometryGroup()
{
    if (m_pGroupRenderer)
    {
        delete m_pGroupRenderer;
        m_pGroupRenderer = 0;
    }
}

// @fnv 0x00b9a090
// pdb: BSBatchRenderer::PrepareNextRenderPass | BSBatchRenderer.obj | retail, call graph, medium
// pdb params: auiPass, aiBucket, abFirstPass
// pdb locals: bret, uiindex, bisNextBucketInCurrentPass
bool BSBatchRenderer::FindPassBucket(unsigned int& uiGroupKey, int& bucketIndex, bool& alpha)
{
    bool result = true;
    unsigned int groupIndex = 0;
    if (!uiGroupKey)
        result = FindOrCreateGroupBucket(uiGroupKey, bucketIndex);
    else
    {
        RenderPassMap.GetAt(uiGroupKey, groupIndex);
        if (!FindBucketIndex(groupIndex, bucketIndex))
            result = FindOrCreateGroupBucket(uiGroupKey, bucketIndex);
    }
    if (result)
    {
        RenderPassMap.GetAt(uiGroupKey, groupIndex);
        BSBatchRenderer__PassGroup* groups = reinterpret_cast<BSBatchRenderer__PassGroup*>(pRenderPassA);
        BSBatchRenderer__RenderPass* pass =
            reinterpret_cast<BSBatchRenderer__RenderPass*>(groups[groupIndex].buckets[bucketIndex].m_pRenderPass);
        alpha = pass->pInfo->bAlpha;
    }
    return result;
}

// Scans the five 20-byte bucket slots of a group for a non-null pointer and stores the matching slot index in bucketIndex.
// @fnv 0x00b98ae0
// pdb: BSBatchRenderer::PrepareNextRenderPass_SetNextBucket | BSBatchRenderer.obj | debug, call graph, medium
// pdb params: auiIndex, aiBucket
// pdb locals: i
bool BSBatchRenderer::FindBucketIndex(unsigned int groupIndex, int& bucketIndex)
{
    int i = 0;
    do
    {
        unsigned int offset = groupIndex * 104 + i * 20;
        if (*reinterpret_cast<void**>(reinterpret_cast<char*>(pRenderPassA) + offset + 4))
        {
            bucketIndex = i;
            i = 5;
        }
        ++i;
    } while (i < 5);
    return i == 6;
}
class NiTListItem_BSBatchRenderer__GeometryGroup___
{
  public:
    NiTListItem_BSBatchRenderer__GeometryGroup___* m_pkNext;
    NiTListItem_BSBatchRenderer__GeometryGroup___* m_pkPrev;
    BSBatchRenderer__GeometryGroup* m_element;
};
#include "bsbatchrenderer_alpha_pool.inl"

#if !defined(_WIN64)
static_assert(offsetof(BSBatchRenderer, iGroupingAlphas) == 0x34, "group nesting");
static_assert(offsetof(BSBatchRenderer, AlphaGroupList) == 0x78, "sorted alpha groups");
static_assert(offsetof(BSBatchRenderer, pCurrentAlphaGroup) == 0x90, "active alpha groups");
static_assert(sizeof(BSBatchRenderer__GeometryGroup) == 0x24, "alpha group");
static_assert(offsetof(BSBatchRenderer__GeometryGroup, m_fProjectionDepth) == 0x20, "alpha depth");
#endif

// @fnv 0x00b9aec0
void BSBatchRenderer::ReleaseGeometryGroups()
{
    if (iGroupingAlphas > 0 && --iGroupingAlphas > 0)
        return;
    for (unsigned i = 0; i < 2; ++i)
    {
        auto*& group = pCurrentAlphaGroup[i];
        if (group && !group->m_usPassCountLocal)
        {
            BSAlphaPool::Remove(AlphaGroupList[i], group);
            delete group;
        }
        group = nullptr;
    }
    bAlphaGroupZPrePass = false;
}

// @fnv 0x00b64f20
void BSBatchRenderer::ClearAlphaLists(unsigned side)
{
    pAlphaGroupA[side]->ClearPassTextureSlots();
    auto& list = AlphaGroupList[side];
    for (auto* item = list.m_pkHead; item;)
    {
        auto* group = item->m_element;
        item = item->m_pkNext;
        delete group;
    }
    list.FUN_00b71300();
    pCurrentAlphaGroup[side] = nullptr;
}

// @fnv 0x00b99730
// pdb: BSSimpleList<unsigned short>::RemoveHead | BSBatchRenderer.obj | debug, call graph, medium
// pdb locals: pkNext
template <> void BSSimpleList<unsigned short>::RemoveHead()
{
    BSSimpleList<unsigned short>* next = m_pkNext;
    if (next)
    {
        m_pkNext = next->m_pkNext;
        m_item = next->m_item;
        next->m_pkNext = 0;
        next->RemoveAll();
        g_memoryManager.Deallocate(next);
    }
    else
    {
        m_item = 0;
    }
}

// The first list item is embedded. Only overflow nodes go to the game heap.
static BSSimpleList<unsigned short>* AllocatePassIndex(unsigned short item, BSSimpleList<unsigned short>* next)
{
    using Index = BSSimpleList<unsigned short>;
    Index* node = ::new (g_memoryManager.Allocate(sizeof(Index))) Index();
    node->m_item = item;
    node->m_pkNext = next;
    return node;
}

// @fnv 0x00b98e20
template <> void BSSimpleList<unsigned short>::AddHead(const unsigned short& item)
{
    if (!item)
        return;
    if (m_item)
        m_pkNext = AllocatePassIndex(m_item, m_pkNext);
    m_item = item;
}

// Appends a new node holding *elem to the list, reusing a free node from self[3] or allocating one, and updates head, tail and count.
// @fnv 0x00b99840
// src: COMMUNITY 0x00b99840
// pdb: NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSBatchRenderer::GeometryGroup *>::~NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSBatchRenderer::GeometryGroup *> | BSBatchRenderer.obj | debug, object-file run extension, low
void __fastcall PersistentPassList_AddBack(int* self, int, const int* pElement)
{
    int* node = (int*)self[3];
    if (!node)
    {
        // src: GAMEBRYO_SRC
        node = static_cast<int*>(reinterpret_cast<NiTPointerAllocator<unsigned int>*>(self + 4)->Allocate());
    }
    else
    {
        self[3] = *node;
    }

    node[2] = *pElement;
    node[0] = 0;
    node[1] = self[2];

    int* tail = (int*)self[2];
    if (tail)
    {
        *tail = (int)node;
        self[4]++;
        self[2] = (int)node;
    }
    else
    {
        self[4]++;
        self[1] = (int)node;
        self[2] = (int)node;
    }
}

// @fnv 0x00b99990
void __cdecl ClearPassList(BSBatchRenderer__PassList* list, int alphaPass)
{
    if (!list->Allocator.ItemUpdateArray)
        return;
    BSBatchRenderer_EndPass();
    auto* node = static_cast<BatchPassNode*>(list->pHead);
    while (node && node->m_element)
    {
        auto* pass = node->m_element;
        node = node->m_pkNext;
        if (pass->m_pShaderGeometry)
            BSBatchRenderer_RenderPassImmediately(pass, pass->m_usShaderPassType, true, alphaPass != 0, true);
    }
    list->Reset();
    BSBatchRenderer_EndPass();
}

namespace
{
// PC 0x011ffe35/38: the comparator receives only the addresses of the
// pass pointers. The two ordinary queues share one camera and depth mode.
bool sortByClosestPoint;
const NiCamera* alphaSortCamera;

float AlphaPassDepth(const BSBatchPass::RenderPass* pass, const NiCamera* camera, bool closest)
{
    const NiGeometry* geometry = pass->m_pShaderGeometry;
    const NiBound& bound = geometry->GetBoundingVolume();
    const auto& r = camera->m_kWorld.m_Rotate.m_pEntry;
    const NiPoint3& center = bound.m_kCenter;
    float depth = r[0][0] * center.x + r[1][0] * center.y + r[2][0] * center.z;
    if (closest)
        depth -= bound.m_fRadius;
    return depth;
}
}

int __cdecl CompareSortPassesByDepth(const void*, const void*);

// @fnv 0x00b99a10
// src: COMMUNITY 0x00b99a10
// pdb: BSBatchRenderer::SortAlphaPasses | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: apCamera, abGetSortByClosestPoint
void BSBatchRenderer::SortAlphaPasses(const NiCamera* camera, bool closest)
{
    sortByClosestPoint = closest;
    alphaSortCamera = camera;
    for (auto* group : pAlphaGroupA)
        group->PassTextureSlotCollection.SortList(CompareSortPassesByDepth);
}

namespace fnv_00b9a5b0
{
struct RenderPassListCollection
{
    BSBatchRenderer__PassList kPassLists[5];
    unsigned int ItemUpdateArray;
    RenderPassListCollection();
    ~RenderPassListCollection();
    static void* operator new[](size_t n)
    {
        return g_memoryManager.Allocate(n);
    }
    static void operator delete[](void* p)
    {
        g_memoryManager.Deallocate(p);
    }
    void AddNode(int bucket, BSBatchPass::RenderPass* pass);
    void AppendNode(int bucket, BSBatchPass::RenderPass* pass);
};
}
using PassGroup_Layout = fnv_00b9a5b0::RenderPassListCollection;
#if !defined(_WIN64)
static_assert(sizeof(PassGroup_Layout) == 0x68, "PC five-bucket pass group");
static_assert(offsetof(PassGroup_Layout, ItemUpdateArray) == 0x64, "PC pass group count");
#endif

// @fnv 0x00b99a50
// pdb: BSBatchRenderer::PassGroup::Clear | BSBatchRenderer.obj | retail, call graph, medium
// pdb params: abReportNotEmpty
// pdb locals: j, cerr
void __fastcall ClearPassGroups(PassGroup_Layout* pThis, int, bool)
{
    for (int j = 0; j < 5; ++j)
    {
        BSBatchRenderer__PassList& kList = pThis->kPassLists[j];
        if (kList.Allocator.ItemUpdateArray > 0)
        {
            kList.ResetPassList();
            kList.m_pCachedListItems = kList.pHead;
            kList.pHead = 0;
            kList.pTail = 0;
            kList.Allocator.ItemUpdateArray = 0;
        }
    }
    pThis->ItemUpdateArray = 0;
}

struct BSBatchRenderer_GroupEntry_00b99bc0
{
    BSBatchRenderer__PassList passLists[5];
    unsigned int ItemUpdateArray;
};

#include "NiTMapIteration.inl"

// Clears each mapped group and removes all active pass indices.
// @fnv 0x00b99bc0
// pdb: BSBatchRenderer::ClearRenderPasses | BSBatchRenderer.obj | retail, call graph (shared callers), medium
// pdb params: abReportUnrendered
// pdb locals: uiindex, uipass, itr
void BSBatchRenderer::ClearAllGroups(int unusedArg)
{
    void* pItem = RenderPassMap.GetFirstPos();
    while (pItem)
    {
        unsigned int key;
        unsigned int iGroupIndex;
        RenderPassMap.GetNext(pItem, key, iGroupIndex);

        BSBatchRenderer_GroupEntry_00b99bc0* group =
            &reinterpret_cast<BSBatchRenderer_GroupEntry_00b99bc0*>(pRenderPassA)[iGroupIndex];
        for (int i = 0; i < 5; ++i)
        {
            BSBatchRenderer__PassList* list = &group->passLists[i];
            if (list->Allocator.ItemUpdateArray > 0)
            {
                list->ResetPassList();
                list->m_pCachedListItems = list->pHead;
                list->pHead = 0;
                list->pTail = 0;
                list->Allocator.ItemUpdateArray = 0;
            }
        }
        group->ItemUpdateArray = 0;
    }

    kActivePassIndexList.RemoveAll();
}

// Returns true when v falls in the ranges 0x1c4-0x1c7, 0x231-0x234, or 0x284-0x287.
// @fnv 0x00b630f0
// src: COMMUNITY 0x00b630f0
bool __cdecl BSShaderAccumulator_IsShadowPass(unsigned int v)
{
    if ((v >= 0x1c4 && v <= 0x1c7) || (v >= 0x231 && v <= 0x234) || (v - 0x284) <= 3)
        return true;
    return false;
}

struct FUN_00e879b0_holder
{
    void CallSlot68WithField(int, int);
};
extern NiRenderer* DAT_011f9508;
// @fnv 0x00b984d0
// src: COMMUNITY 0x00b984d0
// pdb: BSRenderState::SetCullMode | BSRenderState_Xenon.obj | retail, upstream name already matches, high
// pdb params: aeDrawMode, aeLock
void __cdecl BSRenderState_SetCullMode(int aiValue)
{
    reinterpret_cast<FUN_00e879b0_holder*>(static_cast<NiDX9Renderer*>(DAT_011f9508)->pRenderState)
        ->CallSlot68WithField(aiValue, 0);
}

namespace fnv_00b98540 {
struct FUN_00b98540_Dev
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
    virtual void SetState(unsigned int id, unsigned int value, int a, int b);
};
extern NiDX9Renderer* DAT_011f9508;
extern int DAT_011f94b8;

// If no pending count, sets a device state (0xb5 or 0x9a) based on flag and renderer mode, then adds count to DAT_011ff9d8[20].
// @fnv 0x00b98540
// src: COMMUNITY 0x00b98540
// pdb: BSRenderState::SetAlphaToCoverageEnable | BSRenderState_Xenon.obj | retail, upstream name already matches, high
// pdb params: abEnabled, aeLock
void __cdecl BSRenderState_SetAlphaToCoverageEnable(bool abEnabled, int aeLock)
{
    if (DAT_011ff9d8[20] == 0)
    {
        if (DAT_011f94b8 == 1)
        {
            unsigned int value;
            if (abEnabled)
                value = 0x434f5441;
            else
            {
                float zero = 0.0f;
                value = *(unsigned int*)&zero;
            }
            reinterpret_cast<FUN_00b98540_Dev*>(DAT_011f9508->pRenderState)->SetState(0xb5, value, 0, 0);
            DAT_011ff9d8[20] += aeLock;
            return;
        }
        if (DAT_011f94b8 == 2)
        {
            reinterpret_cast<FUN_00b98540_Dev*>(DAT_011f9508->pRenderState)->SetState(0x9a, (abEnabled ? 0x01000000 : 0) + 0x304d3241, 0, 0);
            DAT_011ff9d8[20] += aeLock;
            return;
        }
    }
    DAT_011ff9d8[20] = DAT_011ff9d8[20] + aeLock;
}
}  // namespace fnv_00b98540

// Bottom-up merge sort of the linked list using cmp on each node's m_element, rebuilding m_pkNext/m_pkPrev links and updating pHead and pTail.
// @fnv 0x00b99630
void BSBatchRenderer__PassList::SortList(int (__cdecl* cmp)(const void*, const void*))
{
    using Node = BatchPassNode;
    ResetPassList();

    if (!pHead)
        return;

    unsigned int uiRunSize = 1;
    unsigned int uiMergeCount;
    Node* tail;

    do
    {
        Node* p = static_cast<Node*>(pHead);
        pHead = 0;
        tail = 0;
        uiMergeCount = 0;

        while (p)
        {
            uiMergeCount++;
            Node* pRight = p;
            int iLeftCount = 0;
            for (unsigned int i = 0; i < uiRunSize; i++)
            {
                iLeftCount++;
                pRight = pRight->m_pkNext;
                if (!pRight)
                    break;
            }

            int iRightCount = uiRunSize;

            while (iLeftCount > 0 || (iRightCount > 0 && pRight))
            {
                Node* pNode;
                if (iLeftCount == 0)
                {
                    pNode = pRight;
                    pRight = pRight->m_pkNext;
                    iRightCount--;
                }
                else if (iRightCount == 0 || !pRight)
                {
                    pNode = p;
                    p = p->m_pkNext;
                    iLeftCount--;
                }
                else if (cmp(&p->m_element, &pRight->m_element) <= 0)
                {
                    pNode = p;
                    p = p->m_pkNext;
                    iLeftCount--;
                }
                else
                {
                    pNode = pRight;
                    pRight = pRight->m_pkNext;
                    iRightCount--;
                }

                if (tail)
                {
                    tail->m_pkNext = pNode;
                }
                else
                {
                    pHead = pNode;
                }
                pNode->m_pkPrev = tail;
                tail = pNode;
            }

            p = pRight;
        }

        tail->m_pkNext = 0;
        uiRunSize *= 2;
    } while (uiMergeCount != 1);

    pTail = tail;
}

struct NodePoolView
{
    unsigned int count;
    void* AddHead();
};
struct FUN_00b99890_Node
{
    FUN_00b99890_Node* next;
    FUN_00b99890_Node* prev;
    unsigned int item;
};
struct FUN_00b99890_List
{
    int pad;
    FUN_00b99890_Node* head;
    FUN_00b99890_Node* tail;
    FUN_00b99890_Node* freeList;
    NodePoolView pool;
};
// Takes a node from the free list or pool, stores the value, and links it at the head of the list, updating tail when empty.
// @fnv 0x00b99890
// pdb: NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSBatchRenderer::GeometryGroup *>::AddTail | BSBatchRenderer.obj | debug, object-file run extension, low
// pdb params: element
// pdb locals: pkNode
void __fastcall PushFront(FUN_00b99890_List* list, int, unsigned int* value)
{
    FUN_00b99890_Node* node = list->freeList;
    if (!node)
        node = (FUN_00b99890_Node*)list->pool.AddHead();
    else
        list->freeList = node->next;
    node->item = *value;
    node->next = list->head;
    node->prev = 0;
    if (list->head)
    {
        list->head->prev = node;
        list->pool.count++;
        list->head = node;
    }
    else
    {
        list->pool.count++;
        list->tail = node;
        list->head = node;
    }
}

struct FUN_00b998e0
{
    int a;
    int b;
    int c;
    FUN_00b998e0();
};
// @fnv 0x00b998e0
FUN_00b998e0::FUN_00b998e0()
{
    c = 0;
    a = 0;
    b = 0;
}

// @fnv 0x00b99b70
// pdb: BSBatchRenderer::PassGroup::RemoveHead | BSBatchRenderer.obj | debug, object-file run extension, low
// pdb params: aiBucket
BSBatchRenderer__PassList* __fastcall DestroyPassList(BSBatchRenderer__PassList* p, int, unsigned int flags)
{
    p->BSBatchRenderer__PassList::~BSBatchRenderer__PassList();
    if (flags & 1)
        g_memoryManager.Deallocate(p);
    return p;
}

// @fnv 0x00b99bb0
fnv_00b9a5b0::RenderPassListCollection::~RenderPassListCollection() = default;

namespace fnv_00b9a3c0 {
struct PassGroup_Layout
{
    int x[26];
    void ClearPassGroups(bool);
};


// @fnv 0x00b9a3c0
// src: COMMUNITY 0x00b9a3c0
// pdb: BSBatchRenderer::SkipNextRenderPass | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: auiPass, aiBucket, abFirstPass, abAlphaPass
// pdb locals: bret, uiindex
bool __fastcall BSBatchRenderer_SkipNextRenderPass(BSBatchRenderer* pThis, int, unsigned int& auiPass, int& aiBucket, bool& abFlag, bool)
{
    unsigned int idx = 0;
    pThis->RenderPassMap.GetAt(auiPass, idx);
    PassGroup_Layout* pGroups = static_cast<PassGroup_Layout*>(pThis->pRenderPassA);
    ((PassGroup_Layout*)((char*)pGroups + idx * 0x68))->ClearPassGroups(false);
    return pThis->FindPassBucket(auiPass, aiBucket, abFlag);
}
}  // namespace fnv_00b9a3c0

struct FUN_00b9a4d0_Owner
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
    virtual void Notify(int a, int b, int c);
    unsigned char pad[0x28];
    BSSimpleList<unsigned short> list;
};
struct FUN_00b9a4d0_Obj
{
    unsigned char flags;
    unsigned char pad1;
    unsigned short count;
    unsigned int pad4;
    FUN_00b9a4d0_Owner* owner;
    BSBatchRenderer__PassList passList;
};
void __cdecl ClearPassList(BSBatchRenderer__PassList*, int);

// If flags bit 0 is set, forwards arg to ClearPassList on passList; otherwise notifies owner with (1, 0x2f1, arg); then clears owner's list and resets count to 0.
// @fnv 0x00b9a4d0
// src: COMMUNITY 0x00b9a4d0
// pdb: BSBatchRenderer::GeometryGroup::Render | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: abAlphaPass
void __fastcall BSBatchRenderer_GeometryGroup_Render(FUN_00b9a4d0_Obj* self, int unused, int arg)
{
    if ((self->flags & 1) > 0)
        ClearPassList(&self->passList, arg);
    else if (self->owner)
        self->owner->Notify(1, 0x2f1, arg);
    if (self->owner)
        self->owner->list.RemoveAll();
    self->count = 0;
}

// @fnv 0x00b9a530
fnv_00b9a5b0::RenderPassListCollection::RenderPassListCollection() : ItemUpdateArray(0)
{
}

struct MyPassList : public BSBatchRenderer__PassList
{
    MyPassList()
    {
        pHead = 0;
        pTail = 0;
        m_pCachedListItems = 0;
    }
    void Clear()
    {
        ResetPassList();
        m_pCachedListItems = pHead;
        pHead = 0;
        pTail = 0;
        Allocator.ItemUpdateArray = 0;
    }
};

struct FUN_00b9a560
{
    char b0;
    short s2;
    void* p4;
    void* p8;
    MyPassList passList;

    FUN_00b9a560(void* p);
    ~FUN_00b9a560();
};

// Initializes the object: clears b0, p8 and s2, stores p in p4, and clears passList.
// @fnv 0x00b9a560
// pdb: BSBatchRenderer::GeometryGroup::GeometryGroup | BSBatchRenderer.obj | retail, object-file run extension, low
// pdb params: auiPassCount
FUN_00b9a560::FUN_00b9a560(void* p)
{
    b0 = 0;
    p8 = 0;
    p4 = p;
    s2 = 0;
    passList.Clear();
}

struct GlobalObjectO2_00a7b610
{
    int x;
};
extern GlobalObjectO2_00a7b610 g_011ffe3c;
// @fnv 0x00b9aa70
// src: XBOX_PDB 0x00b9aa70
GlobalObjectO2_00a7b610* __cdecl BSBatchRenderer_GetRTTI()
{
    return &g_011ffe3c;
}


struct PassListStandin
{
    void PersistentPassList_AddBack(void*);
    void PushFront(void*);
};

// @fnv 0x00b9abc0
void __fastcall DispatchPass(void* pThis, int dummy, void* pPass, bool bFlag)
{
    unsigned char* pBytes = (unsigned char*)pThis;
    if ((pBytes[0] & 1u) > 0)
    {
        if (bFlag)
        {
            ((PassListStandin*)(pBytes + 0xc))->PushFront(&pPass);
        }
        else
        {
            ((PassListStandin*)(pBytes + 0xc))->PersistentPassList_AddBack(&pPass);
        }
    }
    else
    {
        if (*(void**)(pBytes + 8) == 0)
        {
            *(void**)(pBytes + 8) = new BSBatchRenderer(*(unsigned int*)(pBytes + 4), 0x64);
        }
        BSBatchRenderer* pObj = *(BSBatchRenderer**)(pBytes + 8);
        typedef void(__thiscall* AddPass)(BSBatchRenderer*, void*, unsigned int);
        reinterpret_cast<AddPass>((*reinterpret_cast<void***>(pObj))[35])(
            pObj, pPass, *(unsigned short*)((char*)pPass + 4));
    }
    (*(unsigned short*)(pBytes + 2))++;
}

// @fnv 0x00b98b20
int __cdecl CompareSortPassesByDepth(const void* apA, const void* apB)
{
    auto* pA = *static_cast<BSBatchPass::RenderPass* const*>(apA);
    auto* pB = *static_cast<BSBatchPass::RenderPass* const*>(apB);
    const float fDepthA = AlphaPassDepth(pA, alphaSortCamera, sortByClosestPoint);
    const float fDepthB = AlphaPassDepth(pB, alphaSortCamera, sortByClosestPoint);
    if (fDepthA == fDepthB)
        return 0;
    if (fDepthA < fDepthB)
        return 1;
    return -1;
}

namespace BSBatchPass
{
    BSShader* currentShader = nullptr;
    unsigned int currentPass = 0;
    bool firstPass = true;
}

#if !defined(_WIN64)
static_assert(offsetof(NiDX9Renderer, pD3DDevice) == 0x288, "PC renderer device");
static_assert(offsetof(BSShader, iShaderType) == 0x68, "PC shader type");
#endif

// @fnv 0x00b988e0
void __cdecl BSBatchRenderer_EndPass()
{
    using namespace BSBatchPass;
    if (currentShader)
    {
        currentShader->RestoreTechnique(currentPass);
        if (!firstPass)
            currentShader->StopMultiPass();

        // These techniques override the mip bias for one texture sampler.
        const unsigned int pass = currentPass;
        if (pass == 0xfe || pass == 0x10b || pass == 0x230)
        {
            auto* renderer = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
            renderer->pD3DDevice->SetSamplerState(pass == 0x230 ? 2 : 7, D3DSAMP_MIPMAPLODBIAS, 0);
        }
    }
    currentPass = 0;
    currentShader = nullptr;
}

void __stdcall Lighting30Shader_DisableNonVolatileConstantsForPass(unsigned int);
short DAT_011ae63c = -1;
void* BSStageState::textures[16] = {};
unsigned int BSStageState::maxAnisotropy = 1;
// @fnv 0x00b99390
void __cdecl SetShaderPass(unsigned int pass, BSShader* shader)
{
    BSBatchRenderer_EndPass();
    DAT_011ae63c = -1;
    shader->SetRenderPass(pass);
    for (int i = 0; i < 16; i++)
        BSStageState::textures[i] = nullptr;
    switch (pass)
    {
    case 0xfc:
    case 0xfd:
        BSBatchPass::SetupADT(*shader);
        BSRenderState_SetZEnable(true, 0);
        break;
    case 0x102:
        BSBatchPass::SetupADT(*shader);
        break;
    case 0xca:
    case 0xd1:
        BSBatchPass::SetupADT4(*shader);
        break;
    default:
        shader->Func_63(pass);
        shader->Func_62(pass);
        shader->RestoreSavedStates(pass);
        break;
    }
    shader->SetShaders(static_cast<BSShaderManager::RenderPassType>(pass));
    BSBatchPass::currentPass = pass;
    BSBatchPass::currentShader = shader;
    BSBatchPass::firstPass = true;
}

namespace fnv_00b994f0 {
struct Geom_b994f0;
struct Handler_b994f0
{
    bool NiDX9Renderer_IsHardwareSkinned(Geom_b994f0*, int);
};
}
namespace fnv_00b99110 {
void __cdecl BSBatchRenderer_RenderPassImmediately_Skinned(BSBatchPass::RenderPass*, bool, bool, bool);
}
void __cdecl DrawGeometryPass(BSBatchPass::RenderPass*, bool, bool, bool);
extern bool DAT_011f9421;
// PC zero-initialized borrowed draw pass, distinct from the cached shader pass.
BSBatchPass::RenderPass* DAT_011f91e0 = nullptr;
unsigned int DAT_011f91e4 = 0;

// @fnv 0x00b994f0
// src: XBOX_PDB 0x00b994f0
// pdb: BSBatchRenderer::RenderPassImmediately | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: prenderpass, uicurrentPass, balphaTest, abAlphaPass, abGeometryRenderStates
// pdb locals: bfirstpass, pshader
void __cdecl BSBatchRenderer_RenderPassImmediately(BSBatchPass::RenderPass* prenderpass, unsigned int uicurrentPass, bool balphaTest, bool abAlphaPass,
                  bool abGeometryRenderStates)
{
    if (prenderpass->m_usShaderPassType != uicurrentPass)
        return;
    DAT_011f91e4 = uicurrentPass;
    DAT_011f91e0 = prenderpass;
    auto* geometry = prenderpass->m_pShaderGeometry;
    auto* pshader = static_cast<BSShader*>(geometry->m_spShader);
    bool bfirstpass = false;
    if (BSBatchPass::currentPass != uicurrentPass || uicurrentPass == 0x2f6 || pshader != BSBatchPass::currentShader)
    {
        bfirstpass = true;
        SetShaderPass(uicurrentPass, pshader);
    }
    if (DAT_011f9421)
    {
        const auto* alpha = static_cast<NiAlphaProperty*>(geometry->m_PropertyState.m_aspProps[0]);
        fnv_00b98540::BSRenderState_SetAlphaToCoverageEnable(alpha && (alpha->m_uFlags & 0x200), 0);
    }
    auto* renderer = reinterpret_cast<fnv_00b994f0::Handler_b994f0*>(DAT_011f9508);
    if (renderer->NiDX9Renderer_IsHardwareSkinned(reinterpret_cast<fnv_00b994f0::Geom_b994f0*>(geometry), 0))
    {
        fnv_00b99110::BSBatchRenderer_RenderPassImmediately_Skinned(prenderpass, balphaTest, abAlphaPass, abGeometryRenderStates);
    }
    else if (geometry->IsParticlesGeom() || geometry->IsLineGeometry())
    {
        geometry->RenderImmediate(NiRenderer::ms_pRenderer);
    }
    else
    {
        DrawGeometryPass(prenderpass, balphaTest, abAlphaPass, abGeometryRenderStates);
    }
    if (bfirstpass && BSBatchPass::currentShader)
    {
        BSShader* shader = BSBatchPass::currentShader;
        if (shader->iShaderType >= 1 && shader->iShaderType <= 5)
            BSBatchPass::DisableNonVolatileConstants(*shader, static_cast<int>(uicurrentPass));
        else if (shader->iShaderType == 0x11)
            Lighting30Shader_DisableNonVolatileConstantsForPass(uicurrentPass);
    }
}

void* BSInstanceRendering::operator new(size_t bytes) noexcept
{
    return bytes <= UINT_MAX ? g_memoryManager.Allocate(static_cast<unsigned>(bytes)) : nullptr;
}

void BSInstanceRendering::operator delete(void* memory) noexcept
{
    g_memoryManager.Deallocate(memory);
}

// @fnv 0x00bd9120
BSInstanceRendering::BSInstanceRendering()
{
    // The PC allocates uninitialized, four-byte slots and saturates the
    // unsigned byte count on overflow. No count/cookie precedes the buffer.
    const unsigned count = BSStageState::maxBlendStages;
    stageStorage = g_memoryManager.Allocate(count <= UINT_MAX / 4u ? count * 4u : UINT_MAX);
}

// @fnv 0x00bd9150
BSInstanceRendering::~BSInstanceRendering()
{
    g_memoryManager.Deallocate(stageStorage);
}

// @fnv 0x00b9aa80
// pdb: BSBatchRenderer::~BSBatchRenderer | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb locals: i
BSBatchRenderer::~BSBatchRenderer()
{
    ClearAllGroups(0);
    delete[] static_cast<PassGroup_Layout*>(pRenderPassA);
    uiRenderPassCount = 0;
    delete pInstanceRenderer;
    pInstanceRenderer = nullptr;
    for (unsigned int i = 0; i < 13; i++)
    {
        BSBatchRenderer__GeometryGroup* group = pGeometryGroupsA[i];
        if (group)
        {
            group->~BSBatchRenderer__GeometryGroup();
            g_memoryManager.Deallocate(group);
        }
    }
    BSBatchRenderer__GeometryGroup* a = pAlphaGroupA[0];
    if (a)
    {
        a->~BSBatchRenderer__GeometryGroup();
        g_memoryManager.Deallocate(a);
    }
    a = pAlphaGroupA[1];
    if (a)
    {
        a->~BSBatchRenderer__GeometryGroup();
        g_memoryManager.Deallocate(a);
    }
}


// @fnv 0x00b98c80
float BSBatchRenderer::ComputeAlphaDepth(unsigned side, const NiCamera* camera, bool closest) const
{
    const auto& list = AlphaGroupList[side];
    const auto* group = pAlphaGroupA[side];
    if (!group->m_usPassCountLocal)
        return list.m_kItemCount.m_uiCount ? list.m_pkHead->m_element->m_fProjectionDepth : -FLT_MAX;

    const auto* node = static_cast<const BatchPassNode*>(group->PassTextureSlotCollection.pHead);
    const float depth = AlphaPassDepth(node->m_element, camera, closest);
    if (!list.m_kItemCount.m_uiCount)
        return depth;
    // 0x00404010 returns the second input on equality or an unordered comparison.
    const float sortedDepth = list.m_pkHead->m_element->m_fProjectionDepth;
    return sortedDepth > depth ? sortedDepth : depth;
}

// Four specialized standard-pass shader setup calls still have only these
// legacy declarations. Keep those names until their real owners are known.
struct RenderTransform;
struct RenderShader
{
    void ShadowLightShader_Setup_ADT_Opt(RenderTransform*);
    void SetupTextureStages(RenderTransform*);
    void SetupShaderPasses(RenderTransform*);
    void ShadowLightShader_Setup_ADT_PxOpt(RenderTransform*);
};

// @fnv 0x00b98e80
// pdb: BSBatchRenderer::RenderPassImmediately_Standard | BSBatchRenderer.obj | retail, call graph, medium
void __cdecl DrawGeometryPass(BSShaderProperty::ShaderPassEntry* pass, bool updateB, bool updateA, bool updateAlpha)
{
    const unsigned id = pass->m_usShaderPassType;
    auto* manager = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
    NiGeometry* geometry = pass->m_pShaderGeometry;
    auto* shader = static_cast<BSShader*>(geometry->m_spShader);
    NiGeometryData* data = geometry->m_spModelData.m_pObject;
    NiPropertyState* properties = &geometry->m_PropertyState;
    manager->m_pkCurrProp = properties;
    manager->m_pkCurrEffects = nullptr;
    ProcessCollector(manager->pUnsharedGeometryGroup, data, nullptr, false, 0, 0);
    auto* drawData = static_cast<NiGeometryBufferData*>(data->m_pkBuffData);
    auto* legacy = reinterpret_cast<RenderShader*>(shader);
    auto* legacyState = reinterpret_cast<RenderTransform*>(properties);
    switch (id)
    {
    case 252:
    case 253:
        legacy->ShadowLightShader_Setup_ADT_Opt(legacyState);
        if (updateB)
            shader->SetTestAlpha(properties);
        if (updateA)
            shader->SetBlendAlpha(properties);
        break;
    case 258:
        legacy->ShadowLightShader_Setup_ADT_PxOpt(legacyState);
        if (updateB)
            shader->SetTestAlpha(properties);
        if (updateA)
            shader->SetBlendAlpha(properties);
        break;
    case 202:
        legacy->SetupTextureStages(legacyState);
        if (updateB)
            shader->SetTestAlpha(properties);
        if (updateA)
            shader->SetBlendAlpha(properties);
        if (updateAlpha)
            shader->PreRenderSetup(properties, pass->m_bIsBest);
        break;
    case 209:
        legacy->SetupShaderPasses(legacyState);
        if (updateB)
            shader->SetTestAlpha(properties);
        if (updateA)
            shader->SetBlendAlpha(properties);
        if (updateAlpha)
            shader->PreRenderSetup(properties, pass->m_bIsBest);
        break;
    default:
        shader->SetupTextures(properties);
        shader->UpdateConstants(properties);
        if (pass->m_bIsBest)
        {
            if (updateA && !BSShaderAccumulator_IsShadowPass(id))
                shader->SetBlendAlpha(properties);
            if (updateB && !(id >= 4 && id <= 5) && !(id >= 14 && id <= 15) && id != 570)
                shader->SetTestAlpha(properties);
        }
        else if (BSBatchPass::firstPass && !BSShaderAccumulator_IsShadowPass(id))
        {
            shader->StartMultiPass(properties);
            BSBatchPass::firstPass = false;
        }
        if (updateAlpha)
            shader->PreRenderSetup(properties, pass->m_bIsBest);
        break;
    }
    shader->vPrepareGeometryForRendering(geometry, nullptr, drawData, properties);
    geometry->RenderWithRenderer(manager);
    shader->PostRenderSetup(properties);
}

void FUN_00b71300();
// @fnv 0x00b998f0
// src: GUESS 0x00b998f0 (confidence: low)
void BSBatchRenderer_ForwardCall_00b998f0()
{
    FUN_00b71300();
}

// @fnv 0x00b9ac80
void BSBatchRenderer::AddSortedGroup(const NiBound& bound, bool zPrepass,
                                     const NiCamera* camera, bool closest)
{
    if (!iGroupingAlphas && camera)
    {
        // PC 0x00b9ad40: project onto column zero of the world rotation,
        // not the camera's position. Both queues use this same sort depth.
        const auto& rotation = camera->m_kWorld.m_Rotate.m_pEntry;
        const auto& center = bound.m_kCenter;
        float depth = center.x * rotation[0][0] + center.y * rotation[1][0] + center.z * rotation[2][0];
        if (closest)
            depth -= bound.m_fRadius;

        // Allocate from the game's global new/delete pair; only list entries
        // belong to the shared pointer pool. Publish both groups together.
        std::unique_ptr<BSBatchRenderer__GeometryGroup> groups[2];
        for (auto& group : groups)
        {
            group.reset(new BSBatchRenderer__GeometryGroup{});
            group->auiGroupKey = 0x2f7;
            group->ClearPassTextureSlots();
            group->m_fProjectionDepth = depth;
            group->m_ucEntryType = zPrepass ? 0 : 1;
        }
        BSAlphaPool::InsertSorted(AlphaGroupList[0], groups[0].get());
        try
        {
            BSAlphaPool::InsertSorted(AlphaGroupList[1], groups[1].get());
        }
        catch (...)
        {
            BSAlphaPool::Remove(AlphaGroupList[0], groups[0].get());
            throw;
        }
        for (unsigned i = 0; i < 2; ++i)
            pCurrentAlphaGroup[i] = groups[i].release();
        bAlphaGroupZPrePass = zPrepass;
    }
    ++iGroupingAlphas;
}


// When a list value is in range, removes the head, looks up that value, and calls FUN_00b98ae0.
// @fnv 0x00b99900
// src: COMMUNITY 0x00b99900
// pdb: BSBatchRenderer::PrepareNextRenderPass_SetNextPass | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: auiPass, aiBucket
// pdb locals: pklist, uiindex
bool __fastcall BSBatchRenderer_PrepareNextRenderPass_SetNextPass(BSBatchRenderer* pThis, int, unsigned int& ruiPass, int iSubBucketIndex)
{
    BSSimpleList<unsigned short>* pkList = &pThis->kActivePassIndexList;
    if (!pkList->m_pkNext && !pkList->m_item)
        return false;

    ruiPass = pkList->m_item;
    while (ruiPass < pThis->uiCurrentFirstPass)
    {
        pkList = pkList->m_pkNext;
        if (!pkList)
            return false;
        ruiPass = pkList->m_item;
    }
    if (ruiPass > pThis->uiCurrentLastPass)
        return false;

    {
        pThis->kActivePassIndexList.RemoveHead();
        unsigned int uiValue = 0;
        pThis->RenderPassMap.GetAt(ruiPass, uiValue);
        return pThis->FindBucketIndex(uiValue, *reinterpret_cast<int*>(iSubBucketIndex));
    }
}

namespace fnv_00b99110 {
#ifndef _WIN64
constexpr bool skinnedDrawLayout =
    offsetof(NiRenderer, m_pkCurrProp) == 0x0c &&
    offsetof(NiRenderer, m_pkCurrEffects) == 0x10 &&
    offsetof(NiDX9Renderer, pGeometryGroupManager) == 0x8ac &&
    offsetof(NiDX9Renderer, pUnsharedGeometryGroup) == 0x8b0 &&
    offsetof(NiDX9Renderer, pDynamicGeometryGroup) == 0x8b4 &&
    offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 0x0c &&
    offsetof(BSDismemberSkinInstance, pPartitionDataArray) == 0x38 &&
    sizeof(BSDismemberSkinInstance::Partition) == 4 &&
    offsetof(BSDismemberSkinInstance::Partition, enabled) == 0 &&
    offsetof(BSDismemberSkinInstance::Partition, b1) == 1 &&
    offsetof(NiSkinPartition::Partition, m_pkBuffData) == 0x28 &&
    offsetof(NiGeometryData, m_usDirtyFlags) == 0x0e &&
    offsetof(NiGeometryData, m_pkBuffData) == 0x34;
static_assert(skinnedDrawLayout, "Win32 skin draw inputs");
#endif

// @fnv 0x00b99110
// pdb: BSBatchRenderer::RenderPassImmediately_Skinned | BSBatchRenderer.obj | retail, upstream name already matches, high
void __cdecl BSBatchRenderer_RenderPassImmediately_Skinned(BSBatchPass::RenderPass* apRenderPass, bool abAlphaTest,
                                                           bool abAlphaPass, bool abGeometryRenderStates)
{
    const unsigned passId = apRenderPass->m_usShaderPassType;
    auto* renderer = static_cast<NiDX9Renderer*>(NiRenderer::ms_pRenderer);
    NiGeometry* geometry = apRenderPass->m_pShaderGeometry;
    NiSkinInstance* skin = geometry->m_spSkinInstance.m_pObject;
    NiGeometryData* data = geometry->m_spModelData.m_pObject;
    BSShader* shader = static_cast<BSShader*>(geometry->m_spShader);
    auto* mesh = static_cast<NiSkinPartition*>(skin->m_pkSkinMeshPartition.m_pObject);
    NiPropertyState* properties = &geometry->m_PropertyState;
    auto* partitions = mesh->m_pkPartitions;
    renderer->m_pkCurrProp = properties;
    renderer->m_pkCurrEffects = nullptr;
    ProcessCollector(renderer->pUnsharedGeometryGroup, data, skin, true, 0, 0);

    const unsigned count = mesh->m_uiPartitions;
    const BSDismemberSkinInstance::Partition* flags = nullptr;
    if (skin->GetRTTI() == &BSDismemberSkinInstance::ms_kRTTI)
        flags = static_cast<BSDismemberSkinInstance*>(skin)->pPartitionDataArray;
    bool first = true;
    for (unsigned i = 0; i < count; ++i)
    {
        if (flags && !flags[i].enabled)
            continue;

        auto* partition = partitions + i;
        auto* buffer = static_cast<NiGeometryBufferData*>(partition->m_pkBuffData);
        shader->SetupTransformationsAlt(geometry, skin, partition, buffer, properties, nullptr,
                                        geometry->m_kWorld, static_cast<const NiGeometry*>(geometry)->GetBoundingVolume());
        if (first)
        {
            shader->SetupTextures(properties);
            shader->UpdateConstants(properties);
            if (apRenderPass->m_bIsBest && !::BSShaderAccumulator_IsShadowPass(passId))
            {
                if (abAlphaPass)
                    shader->SetBlendAlpha(properties);
                if (abAlphaTest && !(passId >= 4 && passId <= 5) && !(passId >= 14 && passId <= 15))
                    shader->SetTestAlpha(properties);
            }
            else if (BSBatchPass::firstPass)
            {
                shader->StartMultiPass(properties);
                BSBatchPass::firstPass = false;
            }
            if (abGeometryRenderStates)
                shader->PreRenderSetup(properties, apRenderPass->m_bIsBest);
            first = false;
        }
        auto* draw = shader->vPrepareGeometryForRendering(geometry, partition, buffer, properties);
        renderer->DrawPartition(draw, partition, data);

        // A nonzero second flag starts a new transform group. The PC checks
        // for a null prepared buffer only on the continuation path.
        while (flags && i + 1 < count && !flags[i + 1].b1)
        {
            ++i;
            if (!flags[i].enabled)
                continue;
            partition = partitions + i;
            buffer = static_cast<NiGeometryBufferData*>(partition->m_pkBuffData);
            draw = shader->vPrepareGeometryForRendering(geometry, partition, buffer, properties);
            if (!draw)
                return;
            renderer->DrawPartition(draw, partition, data);
        }
    }
    geometry->m_spModelData.m_pObject->m_usDirtyFlags &= 0xf000;
    shader->PostRenderSetup(properties);
}
}  // namespace fnv_00b99110

// @fnv 0x00b99770
// pdb: BSSimpleList<unsigned short>::Insert
template <> void BSSimpleList<unsigned short>::Insert(unsigned short item, int (__cdecl* compare)(unsigned short, unsigned short))
{
    if (!item)
        return;
    if (!m_item || compare(item, m_item) <= 0)
    {
        AddHead(static_cast<const unsigned short&>(item));
        return;
    }
    auto* prev = this;
    while (prev->m_pkNext)
    {
        auto* next = prev->m_pkNext;
        if (!next->m_item)
        {
            next->m_item = item;
            return;
        }
        if (compare(item, next->m_item) <= 0)
            break;
        prev = next;
    }
    prev->m_pkNext = AllocatePassIndex(item, prev->m_pkNext);
}

static BatchPassNode* AcquireBatchNode(BSBatchRenderer__PassList& list)
{
    if (auto* node = static_cast<BatchPassNode*>(list.m_pCachedListItems))
    {
        list.m_pCachedListItems = node->m_pkNext;
        return node;
    }
    NiTPointerAllocator<unsigned> allocator;
    return ::new (allocator.Allocate()) BatchPassNode;
}

// @fnv 0x00b99a90
// pdb: BSBatchRenderer::PassGroup::AddHead
void PassGroup_Layout::AddNode(int bucket, BSBatchPass::RenderPass* pass)
{
    auto& list = kPassLists[bucket];
    auto* node = AcquireBatchNode(list);
    auto* head = static_cast<BatchPassNode*>(list.pHead);
    *node = {head, nullptr, pass};
    if (head)
        head->m_pkPrev = node;
    else
        list.pTail = node;
    list.pHead = node;
    ++list.Allocator.ItemUpdateArray;
    ++ItemUpdateArray;
}

// @fnv 0x00b99b00
// pdb: BSBatchRenderer::PassGroup::AddTail
void PassGroup_Layout::AppendNode(int bucket, BSBatchPass::RenderPass* pass)
{
    auto& list = kPassLists[bucket];
    auto* node = AcquireBatchNode(list);
    auto* tail = static_cast<BatchPassNode*>(list.pTail);
    *node = {nullptr, tail, pass};
    if (tail)
        tail->m_pkNext = node;
    else
        list.pHead = node;
    list.pTail = node;
    ++list.Allocator.ItemUpdateArray;
    ++ItemUpdateArray;
}

int __cdecl CompareShorts(unsigned short a, unsigned short b);

// @fnv 0x00b99c90
void BSBatchRenderer::AddPassToGroup(BSBatchPass::RenderPass* pass, unsigned int passOverride)
{
    if (!pass || !pass->m_pShaderGeometry)
        return;
    const auto& props = pass->m_pShaderGeometry->m_PropertyState.m_aspProps;
    const auto* shader = static_cast<BSShaderProperty*>(props[3]);
    if (!shader)
        return;
    const auto* stencil = static_cast<NiStencilProperty*>(props[4]);
    const bool twoSided = stencil && (stencil->mode & 0xc00) == 0xc00;
    const auto* alpha = static_cast<NiAlphaProperty*>(props[0]);
    bool test = alpha && (alpha->m_uFlags & 0x200) && pass->m_bIsBest;
    if (test && (shader->fAlpha < 1.0f || shader->fFadeAlpha < 1.0f) &&
        !(alpha->m_uFlags & 1) && passOverride != 2)
        test = false;
    // These exceptions use the incoming override, before the fallback to the pass ID.
    if (passOverride == 0xe || passOverride == 0xf || passOverride == 4 || passOverride == 5 || passOverride == 0x23a)
        test = true;
    int bucket = test ? (twoSided ? 2 : 3) : (twoSided ? 1 : 0);
    if (shader->ulFlags[1] & 0x400000)
        bucket = 4;

    const unsigned int key = passOverride ? passOverride : pass->m_usShaderPassType;
    auto& map = RenderPassMap;
    auto* groups = static_cast<PassGroup_Layout*>(pRenderPassA);
    unsigned int index;
    if (!map.GetAt(key, index))
    {
        index = map.m_kItemCount.m_uiCount;
        if (index >= uiRenderPassCount)
            return;
        map.SetAt(key, index);
        ClearPassGroups(&groups[index], 0, false);
    }
    auto& group = groups[index];
    if (!group.ItemUpdateArray)
        kActivePassIndexList.Insert(static_cast<unsigned short>(key), CompareShorts);

    if (pass->m_bIsBest && (key < 0x238 || key > 0x23e))
        group.AddNode(bucket, pass);
    else
        group.AppendNode(bucket, pass);
}

namespace fnv_00b9a5b0 {
struct FUN_00b9a560 : BSBatchRenderer__GeometryGroup
{
    FUN_00b9a560(void*) throw();
    static void* operator new(size_t n)
    {
        return g_memoryManager.Allocate(n);
    }
};

struct AudioTlsState
{
    unsigned int unk000;
    unsigned int unk004;
    unsigned int unk008;
    unsigned int unk00C;
    unsigned int unk010;
    unsigned int unk014;
    unsigned int unk018;
    unsigned int unk01C;
    unsigned int unk020;
    unsigned int unk024;
    unsigned int unk028;
    unsigned int unk02C;
    unsigned int unk030;
    unsigned int unk034;
    unsigned int unk038;
    unsigned int unk03C;
    unsigned int unk040;
    unsigned int unk044;
    unsigned int unk048;
    unsigned int unk04C;
    unsigned int unk050;
    unsigned int unk054;
    unsigned int unk058;
    unsigned int unk05C;
    unsigned int unk060;
    unsigned int unk064;
    unsigned int unk068;
    unsigned int unk06C;
    unsigned int unk070;
    unsigned int unk074;
    unsigned int unk078;
    unsigned int unk07C;
    unsigned int unk080;
    unsigned int unk084;
    unsigned int unk088;
    unsigned int unk08C;
    unsigned int unk090;
    unsigned int unk094;
    unsigned int unk098;
    unsigned int unk09C;
    unsigned int unk0A0;
    unsigned int unk0A4;
    unsigned int unk0A8;
    unsigned int unk0AC;
    unsigned int unk0B0;
    unsigned int unk0B4;
    unsigned int unk0B8;
    unsigned int unk0BC;
    unsigned int unk0C0;
    unsigned int unk0C4;
    unsigned int unk0C8;
    unsigned int unk0CC;
    unsigned int unk0D0;
    unsigned int unk0D4;
    unsigned int unk0D8;
    unsigned int unk0DC;
    unsigned int unk0E0;
    unsigned int unk0E4;
    unsigned int unk0E8;
    unsigned int unk0EC;
    unsigned int unk0F0;
    unsigned int unk0F4;
    unsigned int unk0F8;
    unsigned int unk0FC;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10C;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11C;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12C;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13C;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14C;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15C;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16C;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17C;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18C;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19C;
    unsigned int unk1A0;
    unsigned int unk1A4;
    unsigned int unk1A8;
    unsigned int unk1AC;
    unsigned int unk1B0;
    unsigned int unk1B4;
    unsigned int unk1B8;
    unsigned int unk1BC;
    unsigned int unk1C0;
    unsigned int unk1C4;
    unsigned int unk1C8;
    unsigned int unk1CC;
    unsigned int unk1D0;
    unsigned int unk1D4;
    unsigned int unk1D8;
    unsigned int unk1DC;
    unsigned int unk1E0;
    unsigned int unk1E4;
    unsigned int unk1E8;
    unsigned int unk1EC;
    unsigned int unk1F0;
    unsigned int unk1F4;
    unsigned int unk1F8;
    unsigned int unk1FC;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20C;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21C;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22C;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23C;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24C;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25C;
    unsigned int unk260;
    unsigned int unk264;
    unsigned int unk268;
    unsigned int unk26C;
    unsigned int unk270;
    unsigned int unk274;
    unsigned int unk278;
    unsigned int unk27C;
    unsigned int unk280;
    unsigned int unk284;
    unsigned int unk288;
    unsigned int unk28C;
    unsigned int unk290;
    unsigned int unk294;
    unsigned int unk298;
    unsigned int unk29C;
    unsigned int unk2A0;
    unsigned int unk2A4;
    unsigned int unk2A8;
    unsigned int unk2AC;
    unsigned int unk2B0;
    unsigned int context;
};
extern __declspec(thread) AudioTlsState DAT_01272000;
struct MemGuard
{
    unsigned int oldContext;
    MemGuard(unsigned int value)
    {
        oldContext = DAT_01272000.context;
        DAT_01272000.context = value;
    }
    ~MemGuard()
    {
        DAT_01272000.context = oldContext;
    }
};


// Allocates the pass collection and initializes group and alpha entries according to mode; modes 99 and 101 initialize both alpha lists.
}  // namespace fnv_00b9a5b0

// @fnv 0x00b9a5b0
// pdb: BSBatchRenderer::BSBatchRenderer | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: auiPassCount, aeBatchRendererCreationType
// pdb locals: tempMemContext
BSBatchRenderer::BSBatchRenderer(unsigned int auiPassCount, int aeBatchRendererCreationType) : RenderPassMap(37)
{
    fnv_00b9a5b0::MemGuard context(0x26);
    pInstanceRenderer = new BSInstanceRendering;
    pRenderPassA = new fnv_00b9a5b0::RenderPassListCollection[auiPassCount];
    uiRenderPassCount = auiPassCount;
    iGroupingAlphas = 0;
    ClearAllGroups(0);
    switch (aeBatchRendererCreationType)
    {
    case 99:
        pGeometryGroupsA[0] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[1] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[2] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[3] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[4] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[5] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[6] = new fnv_00b9a5b0::FUN_00b9a560((void*)6);
        pGeometryGroupsA[7] = new fnv_00b9a5b0::FUN_00b9a560((void*)1);
        pGeometryGroupsA[8] = new fnv_00b9a5b0::FUN_00b9a560((void*)4);
        pGeometryGroupsA[9] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[10] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[11] = new fnv_00b9a5b0::FUN_00b9a560((void*)6);
        pGeometryGroupsA[12] = new fnv_00b9a5b0::FUN_00b9a560((void*)4);
        pAlphaGroupA[0] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pAlphaGroupA[1] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pAlphaGroupA[0]->m_ucEntryType |= 1;
        pAlphaGroupA[1]->m_ucEntryType |= 1;
        AlphaGroupList[0].FUN_00b71300();
        AlphaGroupList[1].FUN_00b71300();
        break;
    case 100:
        pGeometryGroupsA[0] = 0;
        pGeometryGroupsA[1] = 0;
        pGeometryGroupsA[2] = 0;
        pGeometryGroupsA[3] = 0;
        pGeometryGroupsA[4] = 0;
        pGeometryGroupsA[5] = 0;
        pGeometryGroupsA[6] = 0;
        pGeometryGroupsA[7] = 0;
        pGeometryGroupsA[8] = 0;
        pGeometryGroupsA[9] = 0;
        pGeometryGroupsA[10] = 0;
        pGeometryGroupsA[11] = 0;
        pGeometryGroupsA[12] = 0;
        pAlphaGroupA[0] = 0;
        pAlphaGroupA[1] = 0;
        break;
    case 101:
        pGeometryGroupsA[0] = 0;
        pGeometryGroupsA[1] = 0;
        pGeometryGroupsA[2] = 0;
        pGeometryGroupsA[3] = 0;
        pGeometryGroupsA[4] = 0;
        pGeometryGroupsA[5] = 0;
        pGeometryGroupsA[6] = 0;
        pGeometryGroupsA[7] = 0;
        pGeometryGroupsA[8] = 0;
        pGeometryGroupsA[9] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pGeometryGroupsA[10] = 0;
        pGeometryGroupsA[11] = 0;
        pGeometryGroupsA[12] = 0;
        pAlphaGroupA[0] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pAlphaGroupA[1] = new fnv_00b9a5b0::FUN_00b9a560((void*)0x2f7);
        pAlphaGroupA[0]->m_ucEntryType |= 1;
        pAlphaGroupA[1]->m_ucEntryType |= 1;
        AlphaGroupList[0].FUN_00b71300();
        AlphaGroupList[1].FUN_00b71300();
        break;
    }
}


extern bool DAT_011f94a6;

// @fnv 0x00b99e20
// pdb: BSBatchRenderer::RenderBatches
void BSBatchRenderer::RenderBatches(unsigned int firstPass, unsigned int lastPass, bool alphaPass)
{
    if (!firstPass)
    {
        firstPass = 1;
        lastPass = 0x2f1;
    }
    if (DAT_011f94a6)
        Lighting30Shader::InvalidateShaderConstants();

    auto& map = RenderPassMap;
    auto* groups = static_cast<PassGroup_Layout*>(pRenderPassA);
    for (auto* entry = &kActivePassIndexList; entry; entry = entry->m_pkNext)
    {
        const unsigned int id = entry->m_item;
        if (id < firstPass || id > lastPass)
            continue;
        unsigned int index;
        if (!map.GetAt(id, index))
            continue;

        auto& group = groups[index];
        if (BSShaderAccumulator_IsShadowPass(id))
        {
            const auto* accumulator = BSShaderManager::GetAccumulator();
            if (accumulator->bWaterReflection || accumulator->bWaterRefraction)
            {
                ClearPassGroups(&group, 0, false);
                continue;
            }
        }

        for (int bucket = 0; bucket < 5; ++bucket)
        {
            auto& list = group.kPassLists[bucket];
            if (!list.pHead)
                continue;
            const bool alphaTest = bucket >= 2;
            BSRenderState_SetCullMode(bucket == 1 || bucket == 2 ? 3 : 1);
            BSRenderState_SetRenderState(15, alphaTest, alphaTest);
            if (DAT_011f9421)
                fnv_00b98540::BSRenderState_SetAlphaToCoverageEnable(bucket == 2 || bucket == 3, 1);

            auto* node = static_cast<BatchPassNode*>(list.pHead);
            while (node)
            {
                auto* pass = node->m_element;
                node = node->m_pkNext;
                BSBatchRenderer_RenderPassImmediately(pass, id, alphaTest, alphaPass, false);
            }

            // At 0x00b99ff4 the PC releases the coverage lock, then issues an
            // unconditional second disable before dropping cull and alpha locks.
            if (DAT_011f9421)
            {
                --DAT_011ff9d8[20];
                fnv_00b98540::BSRenderState_SetAlphaToCoverageEnable(false, 0);
            }
            fnv_00b98540::BSRenderState_SetAlphaToCoverageEnable(false, 0);
            if (DAT_011ff9d8[19])
                --DAT_011ff9d8[19];
            if (DAT_011ff9d8[4])
                --DAT_011ff9d8[4];
        }
        ClearPassGroups(&group, 0, false);
    }

    BSRenderState_SetCullMode(1);
    BSRenderState_SetRenderState(15, 0, 0);
    BSBatchRenderer_EndPass();
}

struct BatchPass
{
    int unk00;
    unsigned short unk04;
    unsigned char unk06;
    bool kind;
};
struct BatchLink
{
    BatchLink* next;
    BatchLink* prev;
    BatchPass* pass;
};
struct BatchQueue
{
    int unk00;
    BatchLink* head;
    BatchLink* tail;
    BatchLink* freeHead;
    unsigned count;
    bool IsEmpty() const
    {
        return head == 0;
    }
    BatchPass* const& GetHead() const
    {
        return head->pass;
    }
    void RemoveHead()
    {
        if (head)
        {
            if (head == tail)
                tail = 0;
            BatchLink* next = 0;
            if (head->next)
            {
                next = head->next;
                next->prev = 0;
            }
            if (freeHead)
                freeHead->prev = head;
            head->next = freeHead;
            freeHead = head;
            --count;
            head = next;
        }
    }
};
struct BatchGroup
{
    BatchQueue queues[5];
    unsigned count;
};
extern bool DAT_011f9421;
extern int DAT_011ffa24, DAT_011ff9e8, DAT_011ffa28;
void BSRenderState_SetCullMode(int, int);
void BSRenderState_SetAlphaTestEnable(int, int);
int BSRenderState_SetAlphaToCoverageEnable(int, int);
void BSBatchRenderer_RenderPassImmediately(void*, unsigned int, bool, int, int);
// Processes a batch queue by applying state, rendering passes, and removing them until a kind change or empty queue is reached.
// @fnv 0x00b9a120
// src: COMMUNITY 0x00b9a120
// pdb: BSBatchRenderer::RenderNextRenderPass | BSBatchRenderer.obj | retail, upstream name already matches, high
// pdb params: auiPass, aiBucket, abFirstPass, abAlphaPass
// pdb locals: bret, balphaTest, uiindex, bdone, bsavedfirstpass, prenderpass
bool __fastcall BSBatchRenderer_RenderNextRenderPass(BSBatchRenderer* pThis, int, unsigned& key, int& bucket, bool& kind, int flags)
{
    unsigned index = 0;
    pThis->RenderPassMap.GetAt(key, index);
    bool first = static_cast<BatchGroup*>(pThis->pRenderPassA)[index].queues[bucket].head->pass->kind;
    bool alpha = false;

    if (bucket == 0)
    {
        BSRenderState_SetCullMode(1, 0);
        BSRenderState_SetAlphaTestEnable(0, 1);
        BSRenderState_SetAlphaToCoverageEnable(0, 1);
    }
    if (bucket == 1)
    {
        BSRenderState_SetCullMode(3, 1);
        BSRenderState_SetAlphaTestEnable(0, 1);
        BSRenderState_SetAlphaToCoverageEnable(0, 1);
    }
    if (bucket == 2)
    {
        BSRenderState_SetCullMode(3, 1);
        BSRenderState_SetAlphaTestEnable(1, 1);
        alpha = true;
        if (DAT_011f9421)
            BSRenderState_SetAlphaToCoverageEnable(1, 1);
    }
    if (bucket == 3)
    {
        BSRenderState_SetCullMode(1, 1);
        BSRenderState_SetAlphaTestEnable(1, 1);
        alpha = true;
        if (DAT_011f9421)
            BSRenderState_SetAlphaToCoverageEnable(1, 1);
    }
    if (bucket == 4)
    {
        BSRenderState_SetCullMode(1, 1);
        BSRenderState_SetAlphaTestEnable(1, 1);
        alpha = true;
        if (DAT_011f9421)
            BSRenderState_SetAlphaToCoverageEnable(0, 1);
    }

    BatchPass* pass = static_cast<BatchGroup*>(pThis->pRenderPassA)[index].queues[bucket].GetHead();
    bool found = false;
    while (pass)
    {
        if (pass->kind != first)
        {
            kind = pass->kind;
            found = true;
            break;
        }
        BSBatchRenderer_RenderPassImmediately(pass, key, alpha, flags, 0);
        BatchGroup& group = static_cast<BatchGroup*>(pThis->pRenderPassA)[index];
        group.queues[bucket].RemoveHead();
        --group.count;
        BatchGroup& current = static_cast<BatchGroup*>(pThis->pRenderPassA)[index];
        if (current.queues[bucket].IsEmpty())
            break;
        pass = static_cast<BatchGroup*>(pThis->pRenderPassA)[index].queues[bucket].GetHead();
    }

    if (DAT_011ffa24)
        --DAT_011ffa24;
    if (DAT_011ff9e8)
        --DAT_011ff9e8;
    if (DAT_011f9421)
    {
        --DAT_011ffa28;
        BSRenderState_SetAlphaToCoverageEnable(0, 0);
    }
    BSRenderState_SetAlphaToCoverageEnable(0, 0);
    bool result = true;
    if (!found)
        result = pThis->FindPassBucket(key, bucket, kind);
    return result;
}

#include "bsbatchrenderer_visibility.inl"
