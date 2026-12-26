#pragma once
#include "hkBool.h"
#include "hkFreeListAllocatorServer.h"
#include <cstddef>

typedef void (__cdecl* hkMemoryWalkCallback)(void*, unsigned int, hkBool, int, void*);

struct FreeListStatistics
{
    int m_iTotal;
    int m_iSpan;
    int unk08;
    int m_iStart;
    int m_iStartCopy;
    int m_iArrayCapacity;
};
namespace memory_walk { class LocalhkBool; }
typedef void(__cdecl* FreeBlockWalkCallback)(void*, int, memory_walk::LocalhkBool, int, void*);

// pdb: class hkFreeList, size 0x34, 13 members
class hkFreeList
{
  public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;
        int m_blockSize;
        char* m_start;
        unsigned int m_numElements;
    };

    Element* m_free;
    unsigned int m_elementSize;
    Block* m_lastIncrementalBlock; // src: XBOX_RETAIL_PDB +0x8 (old: m_incrementalBlock)
    Block* m_blocks;
    Block* m_freeBlocks;
    unsigned int m_blockSize;
    unsigned int m_align; // src: XBOX_RETAIL_PDB +0x18 (old: m_alignment)
    unsigned int m_maxBlockSize;
    char* m_top;
    char* m_blockEnd;
    int m_numFreeElements;
    int m_totalNumElements; // src: XBOX_RETAIL_PDB +0x2c (old: m_numElements)
    hkFreeListAllocatorServer* m_memoryServer; // src: XBOX_RETAIL_PDB +0x30 (old: m_blockServer)

    void resetSlot();
    hkFreeList* configure(int, int, int, hkFreeListAllocatorServer*);
    int getTotalNumBlocks() const {
        int count = 0;
        for (auto* p = m_blocks; p; p = p->m_next) ++count;
        for (auto* p = m_freeBlocks; p; p = p->m_next) ++count;
        return count;
    }
    __declspec(noinline) int _freeBlocks(Block* cur);
    __declspec(noinline) void freeAllMemory();
    void freeAllFreeBlocks();
    void CollectFreeNodes(Block** blocks, int unused);
    __declspec(noinline) void _init(int, int, int, int);
    void init_00dd7510(int, int, int, int);
    bool* ValidateFreeList(bool* result);
    unsigned int _calcNumFreeElements();
    __declspec(noinline) int SumNodeCounts(Block* node);
    int _calcTotalNumElements();
    void freeSmallFreeBlocks(unsigned int minSize);
    void calculateStatistics(FreeListStatistics* stats);
    void ResetFreeList();
    __declspec(noinline) void _walkMemoryBlockList(Block*, FreeBlockWalkCallback, int, void*);
    int findGarbage();
    void walkMemory_00dd78f0(hkMemoryWalkCallback callback, int pool, void* param);
    void* AllocateElement();
    int _calcBlockFree(Block*);
    hkBool incrementalFindGarbage(int, int&) throw();
};
static_assert(sizeof(hkFreeList::Block) == 16 && sizeof(FreeListStatistics) == 24);
static_assert(sizeof(hkFreeList) == 0x34 && offsetof(hkFreeList, m_elementSize) == 4 &&
              offsetof(hkFreeList, m_lastIncrementalBlock) == 8 && offsetof(hkFreeList, m_blocks) == 12 &&
              offsetof(hkFreeList, m_freeBlocks) == 16 && offsetof(hkFreeList, m_top) == 0x20 &&
              offsetof(hkFreeList, m_numFreeElements) == 0x28 && offsetof(hkFreeList, m_memoryServer) == 0x30);

// D60270: embedded at +EC. Only the registered prefix of lists[] is live.
struct FnvHkFreeLists {
    hkFreeList* table[41];
    hkFreeList* lists[41];
    int count;
    hkFreeList* cursor;
    hkFreeList* end;
    hkFreeList storage[41];

    void reset();
    void populate(hkFreeListAllocatorServer*);
    hkFreeList* add(int size, int alignment, int bytes, hkFreeListAllocatorServer*);
    void release(hkFreeList*);
};
static_assert(offsetof(FnvHkFreeLists, lists) == 0x190 - 0xec &&
              offsetof(FnvHkFreeLists, count) == 0x234 - 0xec &&
              offsetof(FnvHkFreeLists, cursor) == 0x238 - 0xec &&
              offsetof(FnvHkFreeLists, end) == 0x23c - 0xec &&
              offsetof(FnvHkFreeLists, storage) == 0x240 - 0xec && sizeof(FnvHkFreeLists) == 0xa94 - 0xec);
