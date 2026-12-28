#pragma once
#include <stddef.h>

struct NodeB
{
    NodeB* f0;
    NodeB* f4;
    NodeB* f8;
    unsigned char value[32];
    unsigned char color;
    unsigned char f2d;
};
static_assert(sizeof(NodeB) == 0x30 && offsetof(NodeB, color) == 0x2C);
static_assert(offsetof(NodeB, f2d) == 0x2D && offsetof(NodeB, f8) == 8);

NodeB* __cdecl Object_AllocateElementStorage_00b3b540(unsigned count, void*);
struct FUN_00b3b9d0_shell
{
    NodeB* ProcessState_00b3b9d0(unsigned count);
};

// A four-byte iterator owner, pointing back to the container. The PC
// unwinds this base through B39460 if sentinel allocation throws.
struct lessS;
struct ValT;
template<class T> class TreeAllocator;
struct SplineOwner
{
    const void* container;
};
struct FUN_00b3b9f0
{
    SplineOwner* owner;
    unsigned char state[8];
    FUN_00b3b9f0(lessS compare, TreeAllocator<ValT> allocator);
    ~FUN_00b3b9f0();
};

struct FUN_00b3b810_shell : FUN_00b3b9f0
{
    FUN_00b3b9d0_shell nodes;
    unsigned char allocators[11];
    NodeB* f18;
    int f1c;
    using FUN_00b3b9f0::FUN_00b3b9f0;
    NodeB* AllocateNode();
    void InitNode();
};
static_assert(sizeof(SplineOwner) == 4 && sizeof(FUN_00b3b9f0) == 12);
static_assert(offsetof(FUN_00b3b810_shell, nodes) == 0x0C);
static_assert(offsetof(FUN_00b3b810_shell, f18) == 0x18);
static_assert(offsetof(FUN_00b3b810_shell, f1c) == 0x1C);
static_assert(sizeof(FUN_00b3b810_shell) == 0x20);
