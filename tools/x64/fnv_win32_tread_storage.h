#pragma once
#include "BSBlendTreadTransfInterpolator.h"
#include "fnv_native_allocator.h"
#include "MemoryManager.h"
#include <cstring>
#include <new>

extern MemoryManager g_memoryManager;
struct NodeA35 { unsigned words[3]; };

// Only the storage tail of BSMultiTargetTreadTransfController is used at A35A80.
struct TargetA35
{
    unsigned char controller[0x34];
    BSBlendTreadTransfInterpolator* entries;
    unsigned short count;
    NodeA35** nodes;
    unsigned short nodeCount;
    void BSMultiTargetTreadTransfController_AllocateStorage(unsigned short, unsigned short);
};

static_assert(sizeof(NodeA35) == 12 && sizeof(TargetA35) == 0x44);
static_assert(offsetof(TargetA35, entries) == 0x34 && offsetof(TargetA35, count) == 0x38);
static_assert(offsetof(TargetA35, nodes) == 0x3c && offsetof(TargetA35, nodeCount) == 0x40);

// A35960: Gamebryo array, individual engine records, then raw pointer storage.
inline void ReleaseTreadStorage(BSBlendTreadTransfInterpolator* entries, NodeA35** nodes, unsigned short count)
{
    delete[] entries;
    for (unsigned short i = 0; i < count; ++i)
        g_memoryManager.Deallocate(nodes[i]);
    _NiFree_00aa10f0(nodes);
}
