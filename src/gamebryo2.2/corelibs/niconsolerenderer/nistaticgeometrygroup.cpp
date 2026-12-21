#include "../../../../include/BSShaderStage.h"
#include "../../../../include/MemoryManagerGlobals.h"
#include "../../../../include/NiTPrimitiveArray.h"
#include "../../../../include/NiGeometryBufferData.h"
#include "../../../../include/NiGeometryGroup.h"
#include "../../../../include/NiStaticGeometryGroup.h"
#include "../../../../include/NiScreenTexture.h"
#include "../../../../include/NiSkinPartition.h"
#include "../../../../include/NiTriShapeData.h"
#include "../../../../include/NiTriStripsData.h"
#include "../../../../include/NiTMapBase.h"
#include "../../../../include/NiTPointerMap.h"
#include "../../../../include/NiTMapItem.h"
#include "../../../../include/NiVBBlock.h"

// Keep local VBSetLocal_00e94b00: the shared header lacks the full block-array layout and
// constructor fields, including the trailing fields at offsets 0x2c and 0x30.
#include "../../../../include/NiVBSet.h"
#include <new>

class NiSkinInstance;

template <class T> inline NiTPrimitiveArray<T>::NiTPrimitiveArray(unsigned int a, unsigned int b) : NiTArray<T, NiTMallocInterface<T> >(a,b) {}
typedef NiTPrimitiveArray<NiVBBlock*> S_00e94b00_Arr;
template <> inline NiTArray<NiVBBlock*, NiTMallocInterface<NiVBBlock*> >::NiTArray(unsigned int, unsigned int)
{
        m_usMaxSize = 0;
        m_usGrowBy = 1;
        m_usSize = 0;
        m_usESize = 0;
        m_pBase = 0;
    }
template <> inline void NiTArray<NiVBBlock*, NiTMallocInterface<NiVBBlock*> >::RemoveAll()
{
        for (unsigned short i = 0; i < m_usSize; ++i)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

// local form of NiVBSet: 0x00e94b00 needs the unit array at +0x1c and fields through +0x30; the shared form omits those fields.
class VBSetLocal_00e94b00
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    S_00e94b00_Arr arr;
    int unk2c;
    int unk30;
    VBSetLocal_00e94b00();
    ~VBSetLocal_00e94b00();
};

typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, NiVBSet*> GeometryMapBase;
typedef NiTMapItem<unsigned int, NiVBSet*> GeometryMapItem;

// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

// If p->m_pkBuffData is set, removes it from the group, deletes it, and clears p->m_pkBuffData.
// @fnv 0x00e94740
void NiGeometryGroup::RemoveAndDeleteBuffer(NiGeometryData* p)
{
    NiGeometryBufferData* q = static_cast<NiGeometryBufferData*>(p->m_pkBuffData);
    if (q)
    {
        RemoveObject(q);
        delete q;
        p->m_pkBuffData = 0;
    }
}

// @fnv 0x00e94770
// src: COMMUNITY 0x00e94770
// pdb: NiStaticGeometryGroup::ReleaseChip | NiStaticGeometryGroup.obj | retail, upstream name already matches, high
// pdb params: pkBuffData, uiStream
// pdb locals: pkChip, pkBlock
void NiStaticGeometryGroup::ReleaseChip(NiGeometryBufferData* data, unsigned int stream)
{
    if (stream >= data->m_uiRegisterStreamCount || !data->m_ppkVertexBuffers)
        return;
    NiVBChip* chip = data->m_ppkVertexBuffers[stream];
    if (!chip)
        return;
    if (chip->m_pkVB)
    {
        NiVBBlock* block = chip->m_pkBlock;
        static_cast<NiVBSet*>(block->m_pBuffer)->FreeChip(block->m_uiIndex, chip->m_uiIndex);
    }
    if (stream < data->m_uiRegisterStreamCount)
        data->m_ppkVertexBuffers[stream] = nullptr;
}

void __cdecl _NiFreeAlias(void*);
void __cdecl _delete(void*, unsigned int);
extern int DAT_010f0f94;
extern int DAT_010f0fb4;
extern int DAT_010f0fd4;
// Resets vtables, clears the map at offset 12, frees its buffer, calls cleanup, and optionally deletes the object.
// @fnv 0x00e94890
// pdb: NiVBDynamicSet::Create | NiDynamicGeometryGroup.obj | debug, object-file run extension, low
// pdb params: uiBlockSize, pkD3DDevice, uiFVF, uiIndex
// pdb locals: pkSet
void* NiStaticGeometryGroup::Destroy(unsigned int flag)
{
    *reinterpret_cast<void**>(this) = &DAT_010f0fd4;
    Purge_00e946b0();
    GeometryMapBase* pSets = reinterpret_cast<GeometryMapBase*>(&m_kSets);
    *reinterpret_cast<void**>(pSets) = &DAT_010f0fb4;
    pSets->RemoveAll();
    *reinterpret_cast<void**>(pSets) = &DAT_010f0f94;
    pSets->RemoveAll();
    _NiFreeAlias(pSets->m_ppkHashTable);
    FUN_00e98710();
    if (flag & 1)
        _delete(this, 0x1c);
    return this;
}

void __cdecl _NiFreeAlias(void*);
extern int DAT_010f0f84;
struct S
{
    void* f0;
    void* f4;
    void* FUN_00e94a80(unsigned int);
};
// Sets f0 to DAT_010f0f84, frees f4, and if flag bit 0 is set deallocates this via g_memoryManager, returning this.
// @fnv 0x00e94a80
// pdb: NiStaticGeometryGroup::`scalar deleting destructor' | NiStaticGeometryGroup.obj | retail, object-file run extension, low
// pdb note: debug build links it to NiVBSet::`scalar deleting destructor'
void* S::FUN_00e94a80(unsigned int flag)
{
    void* tmp = f4;
    f0 = &DAT_010f0f84;
    _NiFreeAlias(tmp);
    if (flag & 1)
        g_memoryManager.Deallocate(this);
    return this;
}

// Frees the NiGeometryBufferData stored at offset 0x28 of pkObj, removes it from the group, and clears the pointer.
// @fnv 0x00e94d00
void NiGeometryGroup::vf04(void* pkObj)
{
    NiGeometryBufferData* pkData = *(NiGeometryBufferData**)((char*)pkObj + 0x28);
    if (pkData)
    {
        RemoveObject(pkData);
        delete pkData;
        *(NiGeometryBufferData**)((char*)pkObj + 0x28) = 0;
    }
}

// Frees the NiGeometryBufferData stored at offset 0x1c of pkData via RemoveObject and delete, then clears the pointer.
// @fnv 0x00e94db0
void NiGeometryGroup::vf03(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = *(NiGeometryBufferData**)((char*)pkData + 0x1c);
    if (pkBuffData)
    {
        RemoveObject(pkBuffData);
        delete pkBuffData;
        *(NiGeometryBufferData**)((char*)pkData + 0x1c) = 0;
    }
}

void* __cdecl NiMalloc(unsigned int size);
void* __cdecl _fnv_zlib_memset(void* dest, int value, unsigned int size);

template <>
__declspec(nothrow) inline GeometryMapBase::NiTMapBase(unsigned int uiHashSize)
{
    m_uiHashSize = uiHashSize;
    m_kItemCount.m_uiCount = 0;
    m_ppkHashTable = static_cast<GeometryMapItem**>(NiMalloc(uiHashSize * 4));
    _fnv_zlib_memset(m_ppkHashTable, 0, m_uiHashSize * 4);
}

template <>
__declspec(nothrow) inline NiTPointerMap<unsigned int, NiVBSet*>::NiTPointerMap(unsigned int uiHashSize)
    : GeometryMapBase(uiHashSize)
{}

// Constructs the group and allocates and zeroes its map bucket array.
// @fnv 0x00e94ab0
// pdb: NiStaticGeometryGroup::NiStaticGeometryGroup | NiStaticGeometryGroup.obj | retail, upstream name already matches, high
__declspec(noinline) __declspec(nothrow) NiStaticGeometryGroup::NiStaticGeometryGroup()
{}

namespace fnv_00e94c00 {
// @fnv 0x00e94c00
// src: XBOX_PDB 0x00e94c00
// pdb: NiStaticGeometryGroup::Create | NiStaticGeometryGroup.obj | retail, upstream name already matches, high
// pdb locals: pkGroup
NiStaticGeometryGroup* __cdecl NiStaticGeometryGroup_Create()
{
    return new NiStaticGeometryGroup;
}
}  // namespace fnv_00e94c00

// @fnv 0x00e946b0
// src: COMMUNITY 0x00e946b0
void NiStaticGeometryGroup::Purge_00e946b0()
{
    GeometryMapItem* pFirstNode = 0;
    GeometryMapBase* pMap = reinterpret_cast<GeometryMapBase*>(&m_kSets);
    unsigned int i = 0;
    unsigned int count = pMap->m_uiHashSize;

    if (count > 0)
    {
        GeometryMapItem** buckets = pMap->m_ppkHashTable;
        GeometryMapItem** ppBucketCursor = buckets;
        do
        {
            if (*ppBucketCursor != 0)
            {
                goto found_head;
            }
            ppBucketCursor++;
            i++;
        } while (i < count);
    }
    pFirstNode = 0;
    goto have_head;
found_head:
    pFirstNode = pMap->m_ppkHashTable[i];
have_head:
    GeometryMapItem* node = pFirstNode;
    if (node == 0)
    {
        return;
    }
    do
    {
        unsigned int key = node->m_key;
        VBSetLocal_00e94b00* value = reinterpret_cast<VBSetLocal_00e94b00*>(node->m_val);

        if (node->m_pkNext != 0)
        {
            node = node->m_pkNext;
        }
        else
        {
            i = pMap->KeyToHashIndex(key) + 1;
            if (i < pMap->m_uiHashSize)
            {
                GeometryMapItem** p = pMap->m_ppkHashTable + i;
                do
                {
                    node = *p;
                    if (node != 0)
                    {
                        goto scanned;
                    }
                    p++;
                    i++;
                } while (i < pMap->m_uiHashSize);
            }
            node = 0;
        scanned:;
        }

        pMap->RemoveAt(key);
        if (value != 0)
        {
            value->VBSetLocal_00e94b00::~VBSetLocal_00e94b00();
            _delete(value, 0x34);
        }
    } while (node != 0);
}

// @fnv 0x00e948f0
// pdb: NiStaticGeometryGroup::AddObject | NiStaticGeometryGroup.obj | retail, object-file run extension, low
// pdb params: pkData, pkSkinInstance, pkPartition
// pdb locals: pkBuffData, uiT, bNorms, bBinormsTangents, bColors
void __fastcall InitStaticGeometryData(NiStaticGeometryGroup* group, void*, NiGeometryData* pkData,
                                    NiSkinInstance*, NiSkinPartition::Partition* pkPartition)
{
    auto& slot = pkPartition ? pkPartition->m_pkBuffData : pkData->m_pkBuffData;
    if (slot)
        return;

    void* storage = g_memoryManager.Allocate(sizeof(NiGeometryBufferData));
    auto* pkBuffData = storage ? ::new (storage) NiGeometryBufferData : nullptr;

    if (pkPartition)
        pkBuffData->m_eRequestType = pkPartition->m_usStrips ? 5u : 4u;
    else if (pkData->IsKindOfType(&NiTriShapeData::ms_kRTTI))
        pkBuffData->m_eRequestType = 4;
    else if (pkData->IsKindOfType(&NiTriStripsData::ms_kRTTI))
        pkBuffData->m_eRequestType = 5;
    slot = pkBuffData;

    unsigned int textureSets = pkData->m_usDataFlags & NiGeometryData::TEXTURE_SET_MASK;
    if (textureSets > BSStageState::maxBlendStages)
        textureSets = BSStageState::maxBlendStages;
    unsigned int flags = textureSets << 24;
    if (pkData->m_pkColor)
        flags |= 0x400000;
    if (pkData->m_pkNormal)
    {
        flags |= 0x800000;
        if (pkData->m_usDataFlags & NiGeometryData::NBT_METHOD_MASK)
            flags |= 0x200000;
    }

    pkBuffData->m_uiValue1 = flags;
    group->AddObject(pkBuffData);
}

extern int DAT_011c0ce0;
extern int DAT_011c0ce4;

// @fnv 0x00e94b00
// pdb: NiVBSet::NiVBSet | NiStaticGeometryGroup.obj | retail, object-file gap fill, high
VBSetLocal_00e94b00::VBSetLocal_00e94b00()
{
    unk0c = DAT_011c0ce0;
    unk04 = 0;
    unk08 = 0;
    unk00 = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    arr.RemoveAll();
    unk2c = 0;
    unk30 = DAT_011c0ce4;
}

void* __cdecl NiVBSet_Create(unsigned int uiBlockSize, void* pkD3DDevice, unsigned int uiFVF, unsigned int uiFlags, unsigned int uiIndex);

// The returned chip's byte offset gives the base vertex in this stream.
// @fnv 0x00e94c20
// pdb: NiStaticGeometryGroup::CreateChip | NiStaticGeometryGroup.obj | retail, object-file run extension, low
// pdb params: pkBuffData, uiStream
// pdb locals: uiFlags, uiNumStreams, pkSet, pkChip, uiStride, uiIndex
NiVBChip* NiStaticGeometryGroup::CreateChip(NiGeometryBufferData* data, unsigned int stream)
{
    if (stream >= data->m_uiRegisterStreamCount || !data->m_puiVertexStrides)
        return nullptr;
    const unsigned int stride = data->m_puiVertexStrides[stream];
    if (!stride || data->m_uiVertexDataSize > ~0u / stride)
        return nullptr;
    unsigned int key = data->m_uiGroupIndex ? data->m_uiGroupIndex : (stride | 0x80000000u);
    unsigned int usage = 0;
    if (data->m_bIsInitialized)
    {
        key |= 0x40000000u;
        usage = 0x80000000u;
    }
    NiVBSet* set = nullptr;
    if (!m_kSets.GetAt(key, set) || !set)
    {
        set = static_cast<NiVBSet*>(NiVBSet_Create(0x10000, m_pkD3DDevice, key, usage, 0));
        if (!set)
            return nullptr;
        m_kSets.SetAt(key, set);
    }
    auto* chip = static_cast<NiVBChip*>(reinterpret_cast<VBSet*>(set)->NiVBSet_AllocateChip(
        data->m_uiVertexDataSize * stride, data->m_uiRegisterStreamCount > 1));
    if (chip)
        data->m_uiBufferSize = chip->m_uiOffset / stride;
    return chip;
}

void* __cdecl Object_DispatchCommandFour(unsigned int n);
void __cdecl NiVBSet_DetermineUsageAndPool(void* object);
struct S00e94b80_Unknown
{
    virtual long __stdcall QueryInterface(void* riid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct S00e94b80_Heap
{
};
static S00e94b80_Heap s00e94b80_heap;
inline void* operator new(size_t n, S00e94b80_Heap) throw()
{
    return Object_DispatchCommandFour(n);
}
// Allocates a FUN_00e94b00, assigns its fields, AddRefs b when nonnull, releases the prior stored pointer otherwise, and calls FUN_00e941a0.
// @fnv 0x00e94b80
// src: COMMUNITY 0x00e94b80
// pdb: NiVBSet::Create | NiStaticGeometryGroup.obj | retail, upstream name already matches, high
// pdb params: uiBlockSize, pkD3DDevice, uiFVF, uiFlags, uiIndex
// pdb locals: pkSet
void* __cdecl NiVBSet_Create(unsigned int uiBlockSize, void* pkD3DDevice, unsigned int uiFVF, unsigned int uiFlags, unsigned int uiIndex)
{
    VBSetLocal_00e94b00* object = new (s00e94b80_heap) VBSetLocal_00e94b00;
    if (object)
    {
        object->unk0c = uiBlockSize;
        S00e94b80_Unknown* pUnknown = (S00e94b80_Unknown*)pkD3DDevice;
        if (pUnknown)
        {
            object->unk10 = (int)pUnknown;
            pUnknown->AddRef();
        }
        else
        {
            S00e94b80_Unknown* pOldUnknown = (S00e94b80_Unknown*)object->unk10;
            if (pOldUnknown)
                pOldUnknown->Release();
            object->unk10 = 0;
        }
        object->unk04 = uiFVF;
        object->unk08 = uiFlags;
        object->unk00 = uiIndex;
        NiVBSet_DetermineUsageAndPool(object);
    }
    return object;
}

// The static PC path checks the texture slot but unlike 0x00e95500 never writes it.
// @fnv 0x00e94a30
void __fastcall InitStaticScreenTexture(NiStaticGeometryGroup* group, void*, NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture->m_pkBuffData)
        return;

    void* storage = g_memoryManager.Allocate(sizeof(NiGeometryBufferData));
    auto* pkBuffData = storage ? ::new (storage) NiGeometryBufferData : nullptr;
    pkBuffData->m_eRequestType = 4;
    pkBuffData->m_uiValue1 = 0x01400000u;
    group->AddObject(pkBuffData);
}
