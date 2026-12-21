#include "../../include/BSStringT.h"
// bsshader/tallgrassshaderproperty.cpp: TallGrassShaderProperty, Holder, PointerMap (9 functions)

#include "tallgrassshaderproperty_decls.h"
#include "../../include/MemoryManager.h"
#include "../../include/BSFadeNode.h"
#include "../../include/NiNode.h"
#include "../../include/AutoMemContext.h"
#include "../../include/NiStream.h"
#include "tallgrassgroup.h"
#include <cstring>

// Zero-initialized PC storage shared with the terrain and group code.
unsigned long DAT_011c9f6c;
unsigned int DAT_011f9ef4;
unsigned int DAT_011f9ef8;

// @fnv 0x00b61170
GrassCacheBase* TallGrassShaderProperty::GetCacheDataMap()
{
    static GrassCacheMap cache(37);
    return &cache;
}

// 0xb58570 and 0xb71300. The list borrows its elements; the cache
// destructor destroys the groups before it returns the list's slots.
template<>
void GrassListBase::AddTail(FUN_00bd8f90* const& group)
{
    using Node = NiTListItem<FUN_00bd8f90*>;
    static_assert(sizeof(Node) == 3 * sizeof(void*));
    auto* node = ::new (m_kItemCount.Allocate()) Node{nullptr, m_pkTail, group};
    if (m_pkTail)
        m_pkTail->m_pkNext = node;
    else
        m_pkHead = node;
    m_pkTail = node;
    ++m_kItemCount.m_uiCount;
}

template<>
void GrassListBase::RemoveAll()
{
    using Node = NiTListItem<FUN_00bd8f90*>;
    while (m_pkHead)
    {
        Node* node = m_pkHead;
        m_pkHead = node->m_pkNext;
        node->m_element = nullptr;
        node->~Node();
        m_kItemCount.Deallocate(node);
    }
    m_pkTail = nullptr;
    m_kItemCount.m_uiCount = 0;
}

// @fnv 0x00b617f0
TallGrassShaderProperty::TallGrassCacheData::TallGrassCacheData()
    : groups{}, chunks(101)
{
    params.first = 0;
    params.x = params.y = params.z = params.w = 0.0f;
    params.scale = 1.0f;
}

// @fnv 0x00b61250
TallGrassShaderProperty::TallGrassCacheData::~TallGrassCacheData()
{
    geometry = nullptr;
    chunks.RemoveAll();
    for (auto* node = groups.m_pkHead; node; )
    {
        auto* group = node->m_element;
        node = node->m_pkNext;
        delete group;
    }
    groups.RemoveAll();
    geometry = nullptr;
    chunks.RemoveAll();
}
#pragma optimize("", off)
// @fnv 0x0057ce60
unsigned long TallGrassShaderProperty::GetCacheIdentifier()
{
    return DAT_011c9f6c;
}
#pragma optimize("", on)
// Iterates the grass map, destroys each grass entry, then clears the map and resets two globals.
// @fnv 0x00b62970
// src: XBOX_RETAIL_PDB 0x00b62970
// pdb: TallGrassShaderProperty::RemoveAllGrass | TallGrassShaderProperty.obj | retail, call graph, high
// pdb locals: ikey, kiter, pcgrass
void TallGrassShaderProperty::RemoveAllGrass()
{
    auto* map = GetCacheDataMap();
    if (map->GetCount())
    {
        for (void* pos = map->GetFirstPos(); pos; )
        {
            unsigned long id;
            TallGrassCacheData* grass;
            map->GetNext(pos, id, grass);
            delete grass;
        }
    }
    map->RemoveAll();
    DAT_011f9ef4 = 0;
    DAT_011f9ef8 = 0;
}

// @fnv 0x00b62a20
// pdb: TallGrassShaderProperty::ClearStaticMaps | TallGrassShaderProperty.obj | retail, call graph, high
void TallGrassShaderProperty::ClearCaches()
{
    RemoveAllGrass();
    auto* map = GetGeometryCacheMap();
    if (!map->GetCount())
        return;

    // Retain the current entry through RemoveAll as on PC. Entries marked
    // owned keep their own geometry, data and related references.
    NiPointer<GeometryCacheEntry> entry;
    for (void* pos = map->GetFirstPos(); pos; )
    {
        const char* key;
        map->GetNext(pos, key, entry);
        if (entry.m_pObject && !entry->owned)
        {
            entry->geometry = nullptr;
            MemoryManager::Instance().Deallocate(entry->data);
            entry->data = nullptr;
            entry->field14 = nullptr;
            entry->field1c = nullptr;
            entry->field18 = nullptr;
            entry->field20 = nullptr;
        }
    }
    map->RemoveAll();
}


struct Helper
{
    void BSShaderLightingProperty_LoadBinary(NiStream&);
};
void _NiFreeAlias(void*);
struct Holder
{
    char _pad[0x88];
    ::BSStringT<char> mStr;
    void ReadStringFromStream(NiStream&);
};
// Reads a string from the stream, stores it into mStr, then frees the temporary buffer.
// @fnv 0x00b60fc0
void Holder::ReadStringFromStream(NiStream& stream)
{
    ((Helper*)this)->BSShaderLightingProperty_LoadBinary(stream);
    char* pBuffer = 0;
    stream.ReadStreamString(pBuffer);
    mStr.Set(pBuffer, 0);
    _NiFreeAlias(pBuffer);
}

extern __declspec(thread) int g_tlsMemContext;

inline AutoMemContext::AutoMemContext(int aiContext)
{
    iOldMemContext = (MEM_CONTEXT)g_tlsMemContext;
    g_tlsMemContext = aiContext;
}

inline AutoMemContext::~AutoMemContext()
{
    g_tlsMemContext = iOldMemContext;
}

struct IntegerDataBlock
{
    int m_iWordAt00;
    unsigned long m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
};
typedef TallGrassShaderProperty::GeometryCacheEntry GeometryCacheEntry;
struct FUN_00bd8ae0 : FUN_00bd8f90
{
    FUN_00bd8ae0(GeometryCacheEntry* apCachedGeometry, int aiCellX, int aiCellY, int abLowDetail);
};


GeometryCacheEntry* __cdecl TallGrassShaderProperty_GetCachedGeometry(IntegerDataBlock* apGrassParam);

// Looks up a cached grass group for the cell, creating and attaching a new one to the node when none has remaining capacity, and returns its remaining count.
// @fnv 0x00b62bd0
// pdb: TallGrassShaderProperty::GetGrassGroup | TallGrassShaderProperty.obj | retail, object-file run extension, low
// pdb params: apGrassParam, aiCellX, aiCellY, apGrassGroup, apGrassNode
// pdb locals: plist, tempMemContext, piter, pgrass, pcachedGeom, pgrassgroup
unsigned short __cdecl GetOrCreateGrassGroup(IntegerDataBlock* apGrassParam, int aiCellX, int aiCellY,
                                             FUN_00bd8f90** apGrassGroup, NiNode* apGrassNode)
{
    AutoMemContext tempMemContext(0x1c);
    *apGrassGroup = nullptr;
    GeometryCacheEntry* pcachedGeom = TallGrassShaderProperty_GetCachedGeometry(apGrassParam);
    if (!pcachedGeom)
        return 0;

    auto* map = TallGrassShaderProperty::GetCacheDataMap();
    GrassRecord* record = nullptr;
    if (!map->GetAt(apGrassParam->m_iWordAt04, record))
    {
        record = new GrassRecord;
        record->geometry = pcachedGeom;
        static_assert(sizeof(record->params) == sizeof(*apGrassParam));
        std::memcpy(&record->params, apGrassParam, sizeof(record->params));
        map->SetAt(apGrassParam->m_iWordAt04, record);
    }
    for (auto* node = record->groups.m_pkHead; node; node = node->m_pkNext)
    {
        auto* group = node->m_element;
        if (group->count != group->capacity && aiCellX == group->cellX && aiCellY == group->cellY)
        {
            *apGrassGroup = group;
            break;
        }
    }
    if (!*apGrassGroup || !(*apGrassGroup)->GetRemaining())
    {
        delete *apGrassGroup;
        *apGrassGroup = new FUN_00bd8ae0(pcachedGeom, aiCellX, aiCellY, 0);
        ++DAT_011f9ef4;
        (*apGrassGroup)->TallGrassGroup_SetGrassParam(apGrassParam);
        record->groups.AddTail(*apGrassGroup);
        apGrassNode->AttachChildInAvailableSlot((*apGrassGroup)->m_spNode.m_pObject, true);
    }
    return (*apGrassGroup)->GetRemaining();
}

struct TallGrassShaderPropertyInstance
{
    int m_iWordAt00;
    int m_iWordAt04;
    int m_8;
    int m_iThirdValue;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    TallGrassShaderPropertyInstance();
    // This property uses the same allocator as BSFadeNode, but has its own layout.
    static void* operator new(size_t size)
    {
        return BSFadeNode::operator new(size);
    }
    static void operator delete(void* pointer, size_t size)
    {
        BSFadeNode::operator delete(pointer, size);
    }
};
// Allocates and constructs a new tall grass shader property instance.
// @fnv 0x00b60f50
// src: GUESS 0x00b60f50 (confidence: high)
TallGrassShaderPropertyInstance* Tallgrassshaderproperty_CreateTallGrassShaderPropertyInstance()
{
    return new TallGrassShaderPropertyInstance;
}

// @fnv 0x00b61010
// With copied keys (0xb61890), SetAt reuses the stored name on replacement.
// A non-copying map instead adopts the caller's key for an existing slot.
template<>
void GrassGeometryBase::SetAt(const char* key, GrassGeometry value)
{
    auto* map = static_cast<GrassGeometryMap*>(this);
    auto& head = m_ppkHashTable[KeyToHashIndex(key)];
    for (auto* node = head; node; node = node->m_pkNext)
    {
        if (IsKeysEqual(key, node->m_key))
        {
            if (!map->m_bCopy)
                node->m_key = key;
            node->m_val = value;
            return;
        }
    }
    auto* node = NewItem();
    SetValue(node, key, value);
    node->m_pkNext = head;
    head = node;
    ++m_kItemCount.m_uiCount;
}

struct GrassParamF
{
    int m_iWordAt00;
    unsigned long m_iWordAt04;
    int m_8;
    float m_iThirdValue;
    float m_10;
    int m_14;
    int m_18;
    int m_1c;
};


int __cdecl TallGrassShaderProperty_Hash_2DPosition(float* arPos);
void __cdecl FUN_00ecada6(int aiSeed);
int __cdecl FUN_00ecadb8();

inline float FloorF(float f)
{
    float r = (float)(int)f;
    if (f - r >= 0.0)
        return r;
    return r - 1.0;
}

// Adds entries using supplied positions and scales, derives a fourth instance value from parameters and random values, then creates a vertex buffer set.
// @fnv 0x00b62de0
// pdb: TallGrassShaderProperty::AddGrass | TallGrassShaderProperty.obj | retail, object-file run extension, low
// pdb params: alTerrainChunkSeed, aiCellX, aiCellY, apGrassNode, apGrassParam, apPositions, afColors, aiNumPositions
// pdb locals: pcachedgrass, tempMemContext, cnt, pgrassgroup, i, ilen, grassinstance, rseed, rndm
void __cdecl PopulateGrassInstances(void* apKey, int aiCellX, int aiCellY, NiNode* apGrassNode,
                                    GrassParamF* apParam, float (*apPositions)[3], float* apScales,
                                    unsigned short auiCount)
{
    AutoMemContext kContext(0x1c);

    DAT_011f9ef8 += auiCount;

    int iIndex = 0;
    while (auiCount > 0)
    {
        FUN_00bd8f90* pGroup = nullptr;
        unsigned short iCount =
            GetOrCreateGrassGroup((IntegerDataBlock*)apParam, aiCellX, aiCellY, &pGroup, apGrassNode);
        if (!pGroup)
            return;
        for (int j = 0; j < iCount; j++)
        {
            if (auiCount <= 0)
                break;
            FUN_00ecada6(TallGrassShaderProperty_Hash_2DPosition(apPositions[iIndex]));
            float afInstance[4];
            afInstance[0] = apPositions[iIndex][0];
            afInstance[1] = apPositions[iIndex][1];
            afInstance[2] = apPositions[iIndex][2];
            float fRand = FUN_00ecadb8() / 65534.0 - 1.0;
            afInstance[3] = (1.0 - apParam->m_10 + apParam->m_10 * 0.5 * fRand) * apScales[iIndex];
            if (afInstance[3] >= 1.0)
                afInstance[3] = 0.99f;
            else if (afInstance[3] < 0.0)
                afInstance[3] = 0.0;
            float fRand2 = FUN_00ecadb8() / 32767.0 * 2.0 - 1.0;
            float fValue = apParam->m_iThirdValue * fRand2 * 100.0;
            afInstance[3] = FloorF(fValue) + afInstance[3];
            pGroup->PushEntry(afInstance, apKey);
            auiCount--;
            iIndex++;
        }
        pGroup->UpdateGroupBound();
    }

    apGrassNode->UpdateWorldBound();

    GrassRecord* record = nullptr;
    TallGrassShaderProperty::GetCacheDataMap()->GetAt(apParam->m_iWordAt04, record);
    record->chunks.SetAt(apKey, apKey);
}
