#pragma once
#include "fnv_win32_route.h"

template<> class AStarNode<ParentSpaceNode, TeleportLink>
{
public:
    float cost, fitness;
    ParentSpaceNode space;
    TeleportLink via;
    AStarNode* parent;
    AStarNode** link;
    AStarNode* next;
    unsigned key;
    AStarNode* bucketNext;
    AStarNode();
    float Score() const { return cost + fitness; }
};

// PC 006F3BD0/006F3C80. This specialization owns a 16-byte scratch
// allocator. Do not substitute the larger generic ScrapHeapBuffer.
template<> class AStarSearch<ParentSpaceNode, TeleportLink>
{
public:
    using Node = AStarNode<ParentSpaceNode, TeleportLink>;
    using Connections = BSSimpleArray<Node*, 1024>;
    AStarSearch();
    virtual ~AStarSearch();
    virtual bool CollectConnections(const Node*, Connections*) = 0;
    virtual bool HasReachedGoal(const Node*) = 0;

    struct Storage
    {
        char* base;
        char* cursor;
        char* limit;
        void* header;
        Storage();
        ~Storage();
        Node* AllocateNode();
        Storage(const Storage&) = delete;
        Storage& operator=(const Storage&) = delete;
    } storage;
    Node* buckets[2039];
    unsigned count;
    float priority;
    Node* queue[20];
    Node* best;
    Node* current;
    Node* first;
    bool yielding;
    void Insert(Node*);
    void Unlink(Node*);
    Node* Pop();
    int InsertOrUpdateNode(void*, float, Node*&);
    Node* AddStartNode(void*, const ParentSpaceNode&, float);
    Node* StepSearch();
    bool CopyNodeListToArrays(Node*, PathSpaces*, PathDoors*);
    bool FindPath(PathSpaces*, PathDoors*, bool);
};

using DoorAStar = AStarSearch<ParentSpaceNode, TeleportLink>;
template<> unsigned DoorAStar::Connections::Add(DoorAStar::Node*&);
static_assert(sizeof(DoorAStar::Node) == 56 && offsetof(DoorAStar::Node, space) == 8);
static_assert(offsetof(DoorAStar::Node, via) == 0x14 && offsetof(DoorAStar::Node, parent) == 0x24);
static_assert(offsetof(DoorAStar::Node, link) == 0x28 && offsetof(DoorAStar::Node, key) == 0x30);
static_assert(sizeof(DoorAStar::Storage) == 16 && offsetof(DoorAStar, storage) == 4);
static_assert(offsetof(DoorAStar, buckets) == 0x14 && offsetof(DoorAStar, count) == 0x1FF0);
static_assert(offsetof(DoorAStar, priority) == 0x1FF4 && offsetof(DoorAStar, queue) == 0x1FF8);
static_assert(offsetof(DoorAStar, best) == 0x2048 && offsetof(DoorAStar, current) == 0x204C);
static_assert(offsetof(DoorAStar, first) == 0x2050 && offsetof(DoorAStar, yielding) == 0x2054);
static_assert(sizeof(DoorAStar) == 0x2058);
