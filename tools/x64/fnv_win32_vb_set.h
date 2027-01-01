#pragma once
#include "NiMemObject.h"
#include "NiTPrimitiveArray.h"
#include <stddef.h>

struct IDirect3DDevice9;
struct IDirect3DVertexBuffer9;
class NiVBSet;
class NiVBBlock;
class NiVBDynamicSet;

class NiVBChip : public NiMemObject
{
public:
    unsigned m_uiIndex;
    union { NiVBBlock* m_pkBlock; NiVBDynamicSet* m_pkDynamicSet; };
    IDirect3DVertexBuffer9* m_pkVB;
    unsigned m_uiOffset;
    unsigned m_uiLockFlags;
    unsigned m_uiSize;
    NiVBChip* m_pkNextChip;
    NiVBChip* m_pkPrevChip;
};

class NiVBBlock : public NiMemObject
{
public:
    NiVBSet* m_pkSet;
    unsigned m_uiIndex;
    IDirect3DVertexBuffer9* m_pkVB;
    unsigned m_uiSize;
    unsigned m_uiFVF;
    unsigned m_uiFlags;
    unsigned m_uiUsage;
    unsigned m_uiPool;
    unsigned m_uiEnd;
    unsigned m_uiTail;
    unsigned m_uiFree;
    NiTPrimitiveArray<NiVBChip*> m_apkChips;
    NiVBBlock* m_pkNextBlock;
    NiVBBlock* m_pkPrevBlock;

    void ClearAllData();
    NiVBChip* AllocateChip(unsigned bytes);
    unsigned FreeChip(unsigned index);
};

class NiVBSet : public NiMemObject
{
public:
    unsigned m_uiIndex;
    unsigned m_uiFVF;
    unsigned m_uiFlags;
    unsigned m_uiBlockSize;
    IDirect3DDevice9* m_pkD3DDevice;
    unsigned m_uiUsage;
    unsigned m_uiPool;
    NiTPrimitiveArray<NiVBBlock*> m_kBlockArray;
    NiVBBlock* m_pkFirst;
    unsigned m_uiThreshold;

    NiVBSet();
    ~NiVBSet();
    static NiVBSet* Create(unsigned size, IDirect3DDevice9*, unsigned fvf, unsigned flags, unsigned index);
    void RemoveNode(NiVBBlock*);
    void InsertSortedNode(NiVBBlock*);
    NiVBBlock* RemoveFirstNodeAtLeast(unsigned bytes);
    NiVBBlock* CreateBlock(unsigned bytes);
    NiVBChip* AllocateChip(unsigned bytes, bool forceNewBlock);
    void FreeChip(unsigned block, unsigned chip);
};
void __cdecl NiVBSet_DeleteBlocks();

static_assert(sizeof(NiVBChip) == 0x20 && offsetof(NiVBChip, m_uiSize) == 0x14);
static_assert(offsetof(NiVBChip, m_pkNextChip) == 0x18 && offsetof(NiVBChip, m_pkVB) == 8);
static_assert(sizeof(NiVBBlock) == 0x44 && offsetof(NiVBBlock, m_uiTail) == 0x24);
static_assert(offsetof(NiVBBlock, m_apkChips) == 0x2c && offsetof(NiVBBlock, m_pkNextBlock) == 0x3c);
static_assert(sizeof(NiVBSet) == 0x34 && offsetof(NiVBSet, m_pkD3DDevice) == 0x10);
static_assert(offsetof(NiVBSet, m_kBlockArray) == 0x1c && offsetof(NiVBSet, m_pkFirst) == 0x2c);
